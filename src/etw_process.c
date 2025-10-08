// ============================================================================
// Proyecto : Agente de Seguridad (Windows/Linux) - etw_process.c
// Descripción:
//   Módulo de monitoreo de procesos. Versión temporal que reemplaza las
//   llamadas a YARA y libcurl por logs para permitir compilación y pruebas
//   sin esas dependencias.
//
//   - En Windows: conserva la estructura ETW (includes) pero omite el
//     escaneo/envío (comentados).
//   - En Linux/otros: ejecuta un monitor simulado en un hilo.
// ============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "etw_process.h"   // Prototipos públicos del módulo
#include "utils.h"         // log_info, log_warn, log_error

#ifdef _WIN32
    // Includes ETW (solo en Windows)
    #include <windows.h>
    #include <evntrace.h>
    #include <tdh.h>
    // NOTA: No incluimos yara_scan.h ni comms.h aquí para evitar referencias
    //       a YARA/libcurl durante las pruebas. Si tienes YARA/CURL, descomenta.
    //
    // #include "yara_scan.h"    // COMENTAR temporalmente si no tienes libyara
    // #include "comms.h"        // COMENTAR temporalmente si no tienes libcurl
#else
    // En Linux/otros: includes para hilos POSIX y sleep
    #include <pthread.h>
    #include <unistd.h>
#endif

// ---------------------------------------------------------------------------
// Variables de control del monitor
// ---------------------------------------------------------------------------
static volatile int monitor_running = 0;

#ifdef _WIN32
static TRACEHANDLE sessionHandle = 0;
static TRACEHANDLE consumerHandle = 0;
static HANDLE processingThread = NULL;
#endif

#ifndef _WIN32
static pthread_t monitor_thread;
#endif

// ---------------------------------------------------------------------------
// Función auxiliar: aquí podemos procesar el evento de proceso detectado.
// Esta versión TEMPORAL **no** llama a YARA ni a comms; en su lugar hace logs.
// ---------------------------------------------------------------------------
void handle_new_process(const char *process_path) {
    // Logueamos el nuevo proceso detectado
    log_info("Nuevo proceso detectado: %s", process_path);

    // --- INICIO CAMBIO TEMPORAL ---
    // En la versión completa aquí se llamaría:
    //   int matched = scan_file_with_yara(process_path_utf16);
    //   if (matched) { send_event_to_server(json); }
    // Pero en pruebas sustituimos por logs para evitar dependencias.
    log_info("[TEMP] Escaneo YARA omitido (modo prueba).");
    log_info("[TEMP] Envío HTTP omitido (modo prueba).");
    // --- FIN CAMBIO TEMPORAL ---
}

#ifdef _WIN32
// ---------------------------------------------------------------------------
// CALLBACK ETW (Windows):
//  Aquí se recibe PEVENT_RECORD y normalmente se decodifican propiedades con TDH
//  para extraer ImageFileName, PID, etc. En esta versión temporal hacemos lo
//  mínimo y luego llamamos a handle_new_process().
// ---------------------------------------------------------------------------
static VOID WINAPI ProcessEventCallback(PEVENT_RECORD EventRecord) {
    // Solo interesan eventos de creación (Opcode 1) — comportamiento típico,
    // dependiendo de la versión del provider/evento esto puede variar.
    if (EventRecord->EventHeader.EventDescriptor.Opcode == 1) {
        // Buffer para el nombre/ruta del ejecutable
        WCHAR imageFileW[MAX_PATH] = L"<desconocido>";
        char imageFileA[MAX_PATH] = "<desconocido>";

        // Intento de extraer "ImageFileName" vía TDH — simplificado y seguro:
        // NOTE: implementación completa requiere TdhGetEventInformation/TdhGetProperty.
        // Para no añadir código TDH complejo ahora, dejamos un placeholder:
        //
        // --- INICIO CAMBIO TEMPORAL ---
        // Aquí deberías usar TdhGetEventInformation + TdhGetProperty para
        // extraer el campo "ImageFileName" y copiarlo a imageFileW.
        // Por ahora lo marcamos como desconocido y simulamos.
        // --- FIN CAMBIO TEMPORAL ---

        // Convertir WCHAR a char para handle_new_process (UTF-8 simplificado)
        // Si no tenemos la ruta real, ponemos una cadena de prueba
        wcstombs(imageFileA, imageFileW, sizeof(imageFileA));

        // Llamar al procesador local (que simula YARA + envío)
        handle_new_process(imageFileA);
    }
}

// ---------------------------------------------------------------------------
// Funciones públicas (Windows): start/stop usando ETW
// ---------------------------------------------------------------------------
int start_etw_process_monitor() {
    log_info("Inicializando monitor ETW (modo temporal)...");
    // --- INICIO CAMBIO TEMPORAL ---
    // En producción aquí iría StartTrace/EnableTraceEx2/OpenTrace etc.
    // Para pruebas simplemente marcamos monitor_running y retornamos éxito.
    monitor_running = 1;
    log_info("[TEMP] Monitor ETW iniciado (sin inicializar TDH/ETW real).");
    // --- FIN CAMBIO TEMPORAL ---
    return 0;
}

void stop_etw_process_monitor() {
    if (!monitor_running) return;
    monitor_running = 0;
    // --- INICIO CAMBIO TEMPORAL ---
    log_info("[TEMP] Monitor ETW detenido (modo prueba).");
    // --- FIN CAMBIO TEMPORAL ---
}
#else
// ---------------------------------------------------------------------------
// Versión no-Windows: monitor simulado (pthread)
//   Emite un "nuevo proceso detectado" cada N segundos para pruebas.
// ---------------------------------------------------------------------------
static void* monitor_thread_func(void* arg) {
    (void)arg;
    int counter = 0;
    while (monitor_running) {
        sleep(3); // esperar 3 segundos
        counter++;
        char simulated_path[256];
        snprintf(simulated_path, sizeof(simulated_path), "/usr/bin/simulated_process_%d", counter);
        log_info("SIMULACION -> detectado proceso: %s", simulated_path);

        // Procesar el evento (simulado)
        handle_new_process(simulated_path);
    }
    return NULL;
}

int start_etw_process_monitor() {
    if (monitor_running) {
        log_warn("Monitor ya estaba corriendo");
        return 0;
    }

    monitor_running = 1;
    if (pthread_create(&monitor_thread, NULL, monitor_thread_func, NULL) != 0) {
        log_error("No se pudo crear hilo de monitor simulado");
        monitor_running = 0;
        return 1;
    }

    log_info("Monitor simulado iniciado");
    return 0;
}

void stop_etw_process_monitor() {
    if (!monitor_running) return;
    monitor_running = 0;
    pthread_join(monitor_thread, NULL);
    log_info("Monitor simulado detenido");
}
#endif

// ============================================================================
// Fin de etw_process.c
// ============================================================================