// ============================================================================
// Proyecto : Agente de Seguridad (Windows)
// Archivo  : utils.c
// Descripción:
//   Funciones de utilidad generales para el agente.
//   Incluye sistema de logging con diferentes niveles de severidad.
// ============================================================================

#include <stdio.h>      // printf
#include <stdarg.h>     // va_list, va_start, va_end
#include <time.h>       // time, localtime
#include "utils.h"      // Header correspondiente

// ============================================================================
// log_time
//   Obtiene la hora actual formateada (HH:MM:SS) para incluir en los logs.
// ============================================================================
static void log_time(char* buffer, size_t size) {
    time_t now = time(NULL);               // Obtener hora actual (epoch)
    struct tm* t = localtime(&now);        // Convertir a hora local
    strftime(buffer, size, "%H:%M:%S", t); // Guardar en formato HH:MM:SS
}

// ============================================================================
// log_info
//   Muestra un mensaje informativo (nivel INFO).
// ============================================================================
void log_info(const char* format, ...) {
    char time_str[16];
    log_time(time_str, sizeof(time_str));

    va_list args;
    va_start(args, format);

    printf("[%s] [INFO] ", time_str);
    vprintf(format, args);
    printf("\n");

    va_end(args);
}

// ============================================================================
// log_warn
//   Muestra un mensaje de advertencia (nivel WARNING).
// ============================================================================
void log_warn(const char* format, ...) {
    char time_str[16];
    log_time(time_str, sizeof(time_str));

    va_list args;
    va_start(args, format);

    printf("[%s] [WARN] ⚠ ", time_str);
    vprintf(format, args);
    printf("\n");

    va_end(args);
}

// ============================================================================
// log_error
//   Muestra un mensaje de error (nivel ERROR).
// ============================================================================
void log_error(const char* format, ...) {
    char time_str[16];
    log_time(time_str, sizeof(time_str));

    va_list args;
    va_start(args, format);

    printf("[%s] [ERROR] ❌ ", time_str);
    vprintf(format, args);
    printf("\n");

    va_end(args);
}