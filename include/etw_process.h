#ifndef ETW_PROCESS_H
#define ETW_PROCESS_H

#include <windows.h>

// ============================================================================
//  Cabecera para el módulo de monitoreo de procesos con ETW
// ============================================================================
//
//  Este archivo define las funciones y estructuras necesarias para inicializar
//  y manejar la captura de eventos de procesos en Windows mediante ETW.
//
//  Relación con otros módulos:
//    - Llama a yara_scan.h para escanear binarios detectados.
//    - Llama a comms.h para enviar alertas al servidor.
//    - Llama a utils.h para registrar logs.
// ============================================================================

// ---------------------------------------------------------------------------
// Estructura que representa un evento de proceso detectado
// ---------------------------------------------------------------------------
typedef struct {
    DWORD processId;               // ID del proceso
    WCHAR imagePath[MAX_PATH];     // Ruta completa al ejecutable
    WCHAR commandLine[1024];       // Línea de comandos usada
} ProcessEvent;

// ---------------------------------------------------------------------------
// Funciones públicas
// ---------------------------------------------------------------------------

// Inicializa la suscripción a ETW para eventos de procesos.
// Retorna TRUE si se inicializó correctamente, FALSE en caso de error.
BOOL StartProcessMonitoring();

// Detiene el monitoreo de procesos y limpia recursos.
void StopProcessMonitoring();

// Callback interno que será invocado cada vez que ETW capture un evento
// de creación de proceso. (No se llama directamente en main.c, pero
// la definimos aquí para claridad en pruebas).
void ProcessEventCallback(const ProcessEvent* evt);

#endif // ETW_PROCESS_H