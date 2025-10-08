// src/yara_scan.c
// Implementación temporal / simulada de YARA para pruebas sin libyara.
// Comentarios en español.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "yara_scan.h"

// Helper: convierte wchar_t* a UTF-8 (buffer local).
// Devuelve puntero al buffer estático (no thread-safe, pero suficiente para pruebas).
static const char* wide_to_utf8(const wchar_t* wstr) {
    static char buf[1024];
    if (!wstr) {
        buf[0] = '\0';
        return buf;
    }

    // Intentamos convertir; wcstombs devuelve (size_t)-1 en error de conversión.
    size_t r = wcstombs(buf, wstr, sizeof(buf) - 1);
    if (r == (size_t)-1) {
        snprintf(buf, sizeof(buf), "<conversion_error>");
    } else {
        buf[r] = '\0';
    }
    return buf;
}

int init_yara(const char* rules_dir)
{
    if (rules_dir)
        printf("[SIMULADO] Inicializando YARA con reglas desde: %s\n", rules_dir);
    else
        printf("[SIMULADO] Inicializando YARA (ruta de reglas no proporcionada)\n");

    // Aquí normalmente se cargarían las reglas YARA reales
    return 0; // 0 indica éxito (simulado)
}

int scan_file_with_yara(const wchar_t* file_path)
{
    // Convertimos la ruta wide a UTF-8 para imprimirla de forma portable.
    const char* path_utf8 = wide_to_utf8(file_path);
    printf("[SIMULADO] Escaneando archivo con YARA: %s\n", path_utf8);

    // Simulación simple:
    // - devuelve 1 para simular detección (malicioso)
    // - devuelve 0 para simular limpio
    // Por defecto devolvemos 0 (limpio). Cambia aquí si quieres probar detecciones.
    return 0;
}

void yara_scan_directory(const char *path) {
    if (!path) path = ".";
    printf("[SIMULADO] Iniciando escaneo (simulado) en el directorio: %s\n", path);

    // Ejemplo de simulación: listar algunos "archivos" ficticios y "escanearlos".
    // En entorno real harías opendir/readdir y llamarías scan_file_with_yara() con rutas wide.
    const char *example_files[] = {
        "app.exe",
        "helper.dll",
        "notmal.txt",
        "suspicious.exe"
    };

    for (size_t i = 0; i < sizeof(example_files)/sizeof(example_files[0]); ++i) {
        printf("[SIMULADO] Escaneando: %s\n", example_files[i]);
        // Si quieres simular una detección, puedes forzar retorno != 0 al encontrar "suspicious.exe"
        if (strstr(example_files[i], "suspicious")) {
            printf("[SIMULADO][ALERTA] Coincidencia YARA simulada en: %s\n", example_files[i]);
        }
    }

    printf("[SIMULADO] Escaneo en '%s' completado.\n", path);
}

void finalize_yara()
{
    printf("[SIMULADO] Liberando recursos YARA (simulado)\n");
}