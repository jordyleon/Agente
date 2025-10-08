#ifndef COMMS_H
#define COMMS_H

#include <windows.h>

// ============================================================================
//  Cabecera para el módulo de comunicaciones
// ============================================================================
//
//  Este archivo define las funciones que permiten al agente enviar eventos
//  y resultados de análisis al servidor central mediante HTTP (usando libcurl).
//
//  Relación con otros módulos:
//    - Llamado principalmente desde etw_process.c (cuando hay un evento).
//    - Puede ser usado también en yara_scan.c o main.c si se desea enviar
//      resultados globales.
//    - Utiliza utils.h para registrar logs.
// ============================================================================

// ---------------------------------------------------------------------------
// Funciones públicas
// ---------------------------------------------------------------------------

// Inicializa el módulo de comunicación.
// Retorna TRUE si se inicializó correctamente, FALSE en caso contrario.
BOOL init_comms(const char* serverUrl);

// Envía un evento al servidor en formato JSON.
// - jsonData: cadena con datos serializados en JSON.
// Retorna TRUE si el envío fue exitoso, FALSE si falló.
BOOL send_event_to_server(const char* jsonData);

// Libera recursos del módulo de comunicación.
void close_comms();

#endif // COMMS_H