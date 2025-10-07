// ============================================================================
// Proyecto : Agente de Seguridad (Windows)
// Archivo  : comms.c
// Descripción:
//   Módulo de comunicación del agente con el servidor central.
//   Utiliza libcurl para enviar eventos mediante HTTP/HTTPS.
// ============================================================================

#include <stdio.h>      // printf, snprintf
#include <stdlib.h>     // malloc, free
#include <string.h>     // strlen, strcat
#include <curl/curl.h>  // Librería libcurl
#include "comms.h"      // Header de este módulo
#include "utils.h"      // Logs y utilidades

// ============================================================================
// Configuración de servidor (se podría mover a un archivo de config JSON/YAML)
// ============================================================================
static const char* SERVER_URL = "https://mi-servidor-seguridad.local/api/events";

// ============================================================================
// send_event_to_server
//   Envía un evento JSON al servidor central usando HTTP POST.
//   Retorna 0 si fue exitoso, distinto de 0 si hubo error.
// ============================================================================
int send_event_to_server(const char* event_type, const WCHAR* process_path) {
    CURL* curl;
    CURLcode res;

    // 1. Convertir ruta del proceso (WCHAR -> UTF-8)
    char utf8_path[512];
    wcstombs(utf8_path, process_path, sizeof(utf8_path));

    // 2. Crear JSON del evento
    // Ejemplo:
    // {
    //   "event_type": "Malware detectado",
    //   "process": "C:\\Windows\\System32\\notepad.exe"
    // }
    char json_data[1024];
    snprintf(json_data, sizeof(json_data),
             "{ \"event_type\": \"%s\", \"process\": \"%s\" }",
             event_type, utf8_path);

    // 3. Inicializar CURL
    curl = curl_easy_init();
    if (!curl) {
        log_error("No se pudo inicializar libcurl");
        return 1;
    }

    // 4. Configurar URL del servidor
    curl_easy_setopt(curl, CURLOPT_URL, SERVER_URL);

    // 5. Configurar encabezados HTTP (decimos que enviamos JSON)
    struct curl_slist* headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    // 6. Definir el cuerpo de la petición (JSON)
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json_data);

    // 7. Ejecutar la petición HTTP POST
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        log_error("Error al enviar evento al servidor: %s", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return 1;
    }

    // 8. Liberar recursos
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);

    log_info("Evento enviado al servidor: %s", json_data);
    return 0;
}