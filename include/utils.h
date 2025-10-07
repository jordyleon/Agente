#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <windows.h>

// ============================================================================
//  Cabecera para el módulo de utilidades
// ============================================================================
//
//  Este archivo define funciones auxiliares usadas en todo el proyecto,
//  principalmente para logging de información, advertencias y errores.
//
//  Relación con otros módulos:
//    - Llamado desde etw_process.c, comms.c, yara_scan.c y main.c
//    - Provee funciones centralizadas para mantener consistencia en logs.
// ============================================================================

// ---------------------------------------------------------------------------
// Niveles de log
// ---------------------------------------------------------------------------
typedef enum {
    LOG_INFO,
    LOG_WARNING,
    LOG_ERROR
} LogLevel;

// ---------------------------------------------------------------------------
// Funciones públicas
// ---------------------------------------------------------------------------

// Inicializa el sistema de logging (ej: abrir archivo de log).
// Retorna TRUE si se inicializó correctamente, FALSE si hubo error.
BOOL init_logger(const char* logFilePath);

// Escribe un mensaje de log con el nivel especificado.
// - level: nivel de severidad (info, warning, error).
// - message: mensaje a registrar.
void log_message(LogLevel level, const char* message);

// Cierra el sistema de logging (ej: cerrar archivo).
void close_logger();

#endif // UTILS_H