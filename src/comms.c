// ============================================================================
// Proyecto : Agente de Seguridad (Windows/Linux) - comms.c (modo pruebas)
// Descripción:
//   Implementación temporal y simulada del módulo de comunicaciones.
//   Sustituye las llamadas a libcurl por logs para permitir compilación
//   y pruebas sin la dependencia de libcurl.
// ============================================================================

#include <stdio.h>
#include <string.h>

#include "comms.h"
#include "utils.h"

// ---------------------------------------------------------------------------
// Nota sobre portabilidad:
// - En los headers originales usamos BOOL (Windows). Para evitar problemas
//   al compilar en Linux sin windows.h, definimos BOOL si no existe.
// ---------------------------------------------------------------------------
#ifndef BOOL
typedef int BOOL;
#define TRUE 1
#define FALSE 0
#endif

// ---------------------------------------------------------------------------
// Variables internas (simples) para el modo simulado.
// ---------------------------------------------------------------------------
static char stored_server_url[512] = {0};
static int comms_initialized = 0;

// ---------------------------------------------------------------------------
// init_comms
//   Inicializa (simulado) el subsistema de comunicaciones.
//   En la versión real esto inicializaría libcurl y configuraría SSL, timeouts, etc.
// ---------------------------------------------------------------------------
BOOL init_comms(const char* serverUrl) {
    // --- INICIO CAMBIO TEMPORAL ---
    // En esta versión temporal no usamos libcurl; simplemente guardamos la URL
    // y devolvemos éxito para que el resto del agente funcione.
    if (serverUrl && serverUrl[0] != '\0') {
        strncpy(stored_server_url, serverUrl, sizeof(stored_server_url) - 1);
        stored_server_url[sizeof(stored_server_url) - 1] = '\0';
        log_info("[COMMS-TEMP] Inicializado (simulado) con endpoint: %s", stored_server_url);
    } else {
        // Valor por defecto (informativo)
        strncpy(stored_server_url, "(no definido)", sizeof(stored_server_url) - 1);
        log_info("[COMMS-TEMP] Inicializado (simulado) sin endpoint (usar valor por defecto)");
    }
    comms_initialized = 1;
    return TRUE;
    // --- FIN CAMBIO TEMPORAL ---

    // Código real con libcurl quedaría aquí (comentado mientras probamos).
}

// ---------------------------------------------------------------------------
// send_event_to_server
//   Envía (simulado) un JSON al servidor. En la versión real se haría con libcurl.
//   Se espera que jsonData sea una cadena JSON con la información del evento.
// ---------------------------------------------------------------------------
BOOL send_event_to_server(const char* jsonData) {
    // --- INICIO CAMBIO TEMPORAL ---
    if (!comms_initialized) {
        log_warn("[COMMS-TEMP] Intento de enviar evento pero comms no inicializadas. Inicializando en modo simulado.");
        init_comms(NULL);
    }

    // Mostrar el payload en logs en vez de enviarlo por HTTP.
    log_info("[COMMS-TEMP] (SIMULADO) Enviando evento al servidor '%s'", stored_server_url);
    if (jsonData && jsonData[0] != '\0') {
        log_info("[COMMS-TEMP] Payload: %s", jsonData);
    } else {
        log_info("[COMMS-TEMP] Payload vacío (NULL o cadena vacía)");
    }

    // Simulamos éxito siempre (si quieres simular fallo retorna FALSE).
    return TRUE;
    // --- FIN CAMBIO TEMPORAL ---

    // El bloque real con libcurl (curl_easy_init(), curl_easy_setopt(), etc.)
    // debería ir aquí cuando vuelvas a activar libcurl.
}

// ---------------------------------------------------------------------------
// close_comms
//   Limpia recursos del subsistema de comunicaciones (simulado).
// ---------------------------------------------------------------------------
void close_comms() {
    // --- INICIO CAMBIO TEMPORAL ---
    if (comms_initialized) {
        log_info("[COMMS-TEMP] Cerrando subsistema de comunicaciones (simulado).");
        comms_initialized = 0;
        stored_server_url[0] = '\0';
    } else {
        log_info("[COMMS-TEMP] close_comms llamado, pero comms no estaba inicializado.");
    }
    // --- FIN CAMBIO TEMPORAL ---

    // En la versión real liberaríamos handles, curl_global_cleanup(), etc.
}