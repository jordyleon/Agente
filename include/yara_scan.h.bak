#ifndef YARA_SCAN_H
#define YARA_SCAN_H

#include <windows.h>

// ============================================================================
//  Cabecera para el módulo de análisis con YARA
// ============================================================================
//
//  Este archivo define las funciones necesarias para inicializar el motor
//  YARA, cargar reglas desde un archivo externo y analizar binarios
//  detectados por el agente.
//
//  Relación con otros módulos:
//    - etw_process.c llama a yara_scan_file() cuando detecta un proceso nuevo.
//    - main.c inicializa el motor con yara_init() al arrancar.
//    - utils.h se usa para loggear resultados y errores.
// ============================================================================

// ---------------------------------------------------------------------------
// Funciones públicas
// ---------------------------------------------------------------------------

// Inicializa el motor de YARA y carga las reglas desde el archivo especificado.
// - rulesPath: ruta al archivo de reglas (.yar / .yara).
// Retorna TRUE si la inicialización fue correcta, FALSE en caso de error.
BOOL yara_init(const char* rulesPath);

// Escanea un archivo binario con las reglas cargadas.
// - filePath: ruta del archivo a analizar.
// Retorna TRUE si el archivo coincide con alguna regla maliciosa, FALSE si no.
BOOL yara_scan_file(const char* filePath);

// Libera recursos asociados al motor de YARA.
void yara_finalize();

#endif // YARA_SCAN_H