// ============================================================================
// Proyecto : Agente de Seguridad (Windows)
// Archivo  : yara_scan.c
// Descripción:
//   Implementación del motor YARA para escanear archivos en busca de patrones
//   maliciosos definidos en reglas YARA (*.yar).
// ============================================================================

#include <stdio.h>      // Entrada/salida estándar
#include <stdlib.h>     // malloc, free
#include <string.h>     // strlen, strcpy
#include <yara.h>       // Librería YARA principal
#include "yara_scan.h"  // Header de este módulo
#include "utils.h"      // Logs y utilidades

// ============================================================================
// Variables globales
// ============================================================================
// Compilador de YARA → Se usa para compilar múltiples reglas (*.yar)
static YR_COMPILER* compiler = NULL;
// Colección de reglas ya compiladas → Se usa para escanear archivos
static YR_RULES* rules = NULL;

// ============================================================================
// Función de callback para coincidencias YARA
//   YARA llama esta función cada vez que una regla coincide durante un escaneo.
// ============================================================================
static int yara_callback(int message, void* message_data, void* user_data) {
    // Si el mensaje es de coincidencia de regla:
    if (message == CALLBACK_MSG_RULE_MATCHING) {
        YR_RULE* rule = (YR_RULE*) message_data;
        log_warn("⚠ Coincidencia YARA: %s", rule->identifier);
    }
    return CALLBACK_CONTINUE; // Continuar escaneo
}

// ============================================================================
// init_yara
//   Inicializa la librería YARA en memoria y prepara el compilador.
// ============================================================================
int init_yara(const char* rules_directory) {
    int result;

    log_info("Inicializando motor YARA...");

    // 1. Inicializar la librería YARA
    result = yr_initialize();
    if (result != ERROR_SUCCESS) {
        log_error("Error al inicializar YARA: %d", result);
        return 1;
    }

    // 2. Crear compilador de reglas
    if (yr_compiler_create(&compiler) != ERROR_SUCCESS) {
        log_error("Error al crear compilador de reglas YARA");
        return 1;
    }

    // 3. Cargar reglas desde un directorio
    //    Aquí podrías recorrer todos los .yar dentro de "rules/"
    char rule_file[260];
    snprintf(rule_file, sizeof(rule_file), "%s\\malware_rules.yar", rules_directory);

    FILE* fh = fopen(rule_file, "r");
    if (!fh) {
        log_error("No se pudo abrir archivo de reglas: %s", rule_file);
        return 1;
    }

    // 4. Compilar el archivo de reglas YARA
    if (yr_compiler_add_file(compiler, fh, NULL, rule_file) != 0) {
        log_error("Error al compilar reglas YARA");
        fclose(fh);
        return 1;
    }
    fclose(fh);

    // 5. Obtener el objeto rules ya compilado
    if (yr_compiler_get_rules(compiler, &rules) != ERROR_SUCCESS) {
        log_error("Error al obtener reglas compiladas");
        return 1;
    }

    log_info("Motor YARA inicializado y reglas cargadas correctamente");
    return 0;
}

// ============================================================================
// scan_file_with_yara
//   Escanea un archivo con las reglas cargadas en memoria.
//   Retorna 1 si hubo coincidencias, 0 si no hubo.
// ============================================================================
int scan_file_with_yara(const WCHAR* file_path) {
    if (!rules) {
        log_error("Las reglas YARA no están cargadas");
        return -1;
    }

    // Convertir WCHAR* (UTF-16) a char* (UTF-8) para YARA
    char utf8_path[512];
    wcstombs(utf8_path, file_path, sizeof(utf8_path));

    log_info("Escaneando archivo con YARA: %s", utf8_path);

    int result = yr_rules_scan_file(
        rules,              // Reglas compiladas
        utf8_path,          // Ruta del archivo
        0,                  // Flags (0 = normal)
        yara_callback,      // Función callback en caso de coincidencias
        NULL,               // User data (no usamos aquí)
        0                   // Timeout (0 = sin límite)
    );

    if (result == ERROR_SUCCESS) {
        log_info("Escaneo completado sin errores");
        return 0; // 0 = ok, sin errores
    } else {
        log_error("Error durante escaneo YARA: %d", result);
        return -1;
    }
}

// ============================================================================
// finalize_yara
//   Libera los recursos asociados a YARA.
// ============================================================================
void finalize_yara() {
    if (rules) {
        yr_rules_destroy(rules);
        rules = NULL;
    }
    if (compiler) {
        yr_compiler_destroy(compiler);
        compiler = NULL;
    }
    yr_finalize();
    log_info("Motor YARA finalizado y recursos liberados");
}