// ============================================================================
// Proyecto : Agente de Seguridad (Windows)
// Archivo  : etw_process.c
// Descripcion:
//   Monitor de procesos usando ETW. Este modulo captura en tiempo real los
//   eventos de creacion de procesos en Windows, obtiene el nombre/ruta real
//   del ejecutable y lo pasa al motor YARA para analizarlo contra reglas.
// ============================================================================

#include <windows.h>       // API de Windows
#include <evntrace.h>      // Para sesiones ETW (Event Tracing for Windows)
#include <tdh.h>           // Para decodificar eventos ETW (Trace Data Helper)
#include <stdio.h>         // Funciones estandar de entrada/salida
#include <stdlib.h>        // malloc, free
#include "etw_process.h"   // Header del monitor ETW
#include "utils.h"         // Logs y utilidades
#include "comms.h"         // Comunicacion con servidor
#include "yara_scan.h"     // Motor YARA

// ============================================================================
// Constantes
// ============================================================================
// GUID del proveedor "Microsoft-Windows-Kernel-Process"
// Este GUID identifica al proveedor que emite eventos de creacion de procesos
#define PROCESS_PROVIDER_GUID { 0x22FB2CD6, 0x0E7B, 0x422B, {0xA0, 0xC7, 0x2F, 0xAD, 0x1F, 0xCF, 0x98, 0xAE} }

// ============================================================================
// Variables globales
// ============================================================================
// Handle de la sesion ETW (sesion de captura de eventos)
static TRACEHANDLE sessionHandle = 0;
// Handle del consumidor de eventos (listener)
static TRACEHANDLE consumerHandle = 0;

// ============================================================================
// Funcion auxiliar: GetEventFieldData
//   Obtiene un campo especifico de un evento ETW usando TDH API.
//   Ejemplo: el campo "ImageFileName" devuelve la ruta/nombre del ejecutable.
// ============================================================================
static void GetEventFieldData(PEVENT_RECORD eventRecord, LPCWSTR fieldName, WCHAR *output, size_t outputSize) {
    PTRACE_EVENT_INFO eventInfo = NULL;   // Estructura con metadatos del evento
    ULONG bufferSize = 0;                 // Tamaño del buffer requerido
    DWORD status;

    // 1. Intentamos obtener informacion del evento
    status = TdhGetEventInformation(eventRecord, 0, NULL, eventInfo, &bufferSize);

    // 2. Si el buffer es insuficiente, lo reservamos con malloc
    if (status == ERROR_INSUFFICIENT_BUFFER) {
        eventInfo = (PTRACE_EVENT_INFO)malloc(bufferSize);
        if (!eventInfo) {
            log_error("Fallo al reservar memoria para EventInfo");
            return;
        }
        // 3. Reintentamos con el buffer adecuado
        status = TdhGetEventInformation(eventRecord, 0, NULL, eventInfo, &bufferSize);
    }

    // 4. Si lo logramos, recorremos los campos del evento
    if (status == ERROR_SUCCESS) {
        for (ULONG i = 0; i < eventInfo->TopLevelPropertyCount; i++) {
            PROPERTY_DATA_DESCRIPTOR prop;
            ZeroMemory(&prop, sizeof(prop)); // Inicializar en cero
            // Nombre del campo
            prop.PropertyName = (ULONGLONG)((PBYTE)(eventInfo) + eventInfo->EventPropertyInfoArray[i].NameOffset);
            prop.ArrayIndex = ULONG_MAX;

            // Comparar si el campo coincide con el que buscamos
            if (_wcsicmp((LPCWSTR)prop.PropertyName, fieldName) == 0) {
                WCHAR buffer[512];
                ULONG size = sizeof(buffer);

                // 5. Extraer valor del campo
                status = TdhGetProperty(eventRecord, 0, NULL, 1, &prop, size, (PBYTE)buffer);
                if (status == ERROR_SUCCESS) {
                    // Copiar el valor al buffer de salida
                    wcsncpy_s(output, outputSize, buffer, _TRUNCATE);
                }
                break; // Ya lo encontramos
            }
        }
    }

    // 6. Liberar memoria reservada
    if (eventInfo) {
        free(eventInfo);
    }
}

// ============================================================================
// Callback: ProcessEventCallback
//   Esta funcion se ejecuta automaticamente cada vez que ETW notifica
//   un evento del proveedor "Microsoft-Windows-Kernel-Process".
// ============================================================================
static VOID WINAPI ProcessEventCallback(PEVENT_RECORD eventRecord) {
    WCHAR processPath[512] = L"<desconocido>"; // Buffer donde guardaremos la ruta del proceso

    // Solo nos interesa la creacion de procesos -> Opcode = 1
    if (eventRecord->EventHeader.EventDescriptor.Opcode == 1) {
        // 1. Obtener el campo "ImageFileName" que contiene la ruta del exe
        GetEventFieldData(eventRecord, L"ImageFileName", processPath, 512);

        // 2. Registrar en logs el proceso detectado
        log_info("Nuevo proceso detectado: %S", processPath);

        // 3. Pasar el ejecutable detectado al motor YARA
        if (scan_file_with_yara(processPath) == 1) {
            // Si alguna regla coincide -> alerta
            log_warn("ALERTA: Proceso malicioso detectado por YARA: %S", processPath);

            // 4. Enviar evento al servidor para correlacion
            send_event_to_server("Proceso malicioso detectado", "Ruta del proceso comprometido");
        }
    }
}

// ============================================================================
// start_etw_process_monitor
//   Inicializa la sesion ETW y comienza a escuchar eventos en segundo plano.
// ============================================================================
int start_etw_process_monitor() {
    log_info("Inicializando monitor ETW para procesos...");

    // 1. Reservar memoria para configurar la sesion ETW
    EVENT_TRACE_PROPERTIES *sessionProperties = NULL;
    ULONG bufferSize = sizeof(EVENT_TRACE_PROPERTIES) + sizeof(KERNEL_LOGGER_NAME);
    sessionProperties = (EVENT_TRACE_PROPERTIES*)malloc(bufferSize);
    if (!sessionProperties) {
        log_error("No se pudo reservar memoria para sesion ETW");
        return 1;
    }
    ZeroMemory(sessionProperties, bufferSize);

    // 2. Configurar propiedades de la sesion
    sessionProperties->Wnode.BufferSize = bufferSize;
    sessionProperties->Wnode.Flags = WNODE_FLAG_TRACED_GUID;
    sessionProperties->LogFileMode = EVENT_TRACE_REAL_TIME_MODE;
    sessionProperties->LoggerNameOffset = sizeof(EVENT_TRACE_PROPERTIES);

    // 3. GUID del proveedor Kernel-Process
    GUID providerGuid = PROCESS_PROVIDER_GUID;

    // 4. Iniciar sesion ETW
    ULONG status = StartTrace(&sessionHandle, KERNEL_LOGGER_NAME, sessionProperties);
    if (status != ERROR_SUCCESS) {
        log_error("Error al iniciar sesión ETW: %lu", status);
        free(sessionProperties);
        return 1;
    }

    // 5. Habilitar el proveedor de eventos de procesos
    status = EnableTraceEx2(sessionHandle, &providerGuid, EVENT_CONTROL_CODE_ENABLE_PROVIDER,
                            TRACE_LEVEL_VERBOSE, 0, 0, 0, NULL);
    if (status != ERROR_SUCCESS) {
        log_error("Error al habilitar proveedor de procesos: %lu", status);
        free(sessionProperties);
        return 1;
    }

    // 6. Configurar consumidor de eventos
    EVENT_TRACE_LOGFILE trace;
    ZeroMemory(&trace, sizeof(EVENT_TRACE_LOGFILE));
    trace.LoggerName = KERNEL_LOGGER_NAME;
    trace.ProcessTraceMode = PROCESS_TRACE_MODE_REAL_TIME | PROCESS_TRACE_MODE_EVENT_RECORD;
    trace.EventRecordCallback = (PEVENT_RECORD_CALLBACK)(ProcessEventCallback);

    // 7. Abrir el consumidor
    consumerHandle = OpenTrace(&trace);
    if (consumerHandle == (TRACEHANDLE)INVALID_HANDLE_VALUE) {
        log_error("Error al abrir consumidor ETW");
        free(sessionProperties);
        return 1;
    }

    // 8. Lanzar un hilo separado para procesar los eventos en background
    HANDLE hThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)ProcessTrace, &consumerHandle, 0, NULL);
    if (!hThread) {
        log_error("Error al crear hilo para consumidor ETW");
        free(sessionProperties);
        return 1;
    }

    // 9. Confirmacion final
    log_info("Monitor de procesos ETW iniciado correctamente");
    return 0;
}