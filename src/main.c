// ============================================================================
// Proyecto : Agente de Seguridad (Windows)
// Archivo  : main.c
// Descripción:
//   Punto de entrada del agente. Inicializa los subsistemas (YARA, comunicaciones,
//   monitor ETW) y mantiene el proceso en ejecución hasta recibir una señal
//   de terminación (Ctrl+C). Al terminar realiza cleanup ordenado.
// ============================================================================

#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>    // Sleep, SetConsoleCtrlHandler, etc.
#include <stdio.h>
#include <stdlib.h>

// Headers de los módulos (asegúrate de que existen en include/)
#include "utils.h"          // log_info, log_warn, log_error
#include "yara_scan.h"      // init_yara, scan_file_with_yara, finalize_yara
#include "comms.h"          // init_comms, send_event_to_server, cleanup_comms
#include "etw_process.h"    // start_etw_process_monitor, stop_etw_process_monitor

// ---------------------------------------------------------------------------
// Variable global que controla el ciclo principal.
// Volatile porque será modificada por el handler de consola en otro hilo.
// ---------------------------------------------------------------------------
static volatile BOOL g_running = TRUE;

// ---------------------------------------------------------------------------
// Handler para Ctrl+C / cierre de consola.
// Cuando el usuario presiona Ctrl+C (o la consola pide terminar), esta función
// es llamada por Windows. Debe devolver TRUE si manejó la señal.
// ---------------------------------------------------------------------------
BOOL WINAPI ConsoleCtrlHandler(DWORD ctrlType) {
    switch (ctrlType) {
        case CTRL_C_EVENT:           // Ctrl+C
        case CTRL_CLOSE_EVENT:       // Cerrar ventana
        case CTRL_SHUTDOWN_EVENT:    // Apagado del sistema
        case CTRL_LOGOFF_EVENT:      // Cerrar sesión
            log_warn("Señal de terminación recibida, iniciando apagado ordenado...");
            g_running = FALSE;       // Señalamos al main loop que debemos parar
            return TRUE;             // Indicamos que manejamos la señal
        default:
            return FALSE;
    }
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------
int main(int argc, char **argv) {
    // -------------------------------------------------------
    // 1) Registrar handler de consola (Ctrl+C)
    // -------------------------------------------------------
    if (!SetConsoleCtrlHandler(ConsoleCtrlHandler, TRUE)) {
        // Si no se puede registrar, no es fatal, pero lo mostramos
        log_error("No se pudo registrar el manejador de Ctrl+C");
    }

    log_info("=== Arrancando agente de seguridad ===");

    // -------------------------------------------------------
    // 2) Leer configuración desde variables de entorno (si existen)
    //    - AGENT_RULES_DIR  : directorio donde están las reglas YARA (por defecto "rules")
    //    - AGENT_ENDPOINT   : endpoint del servidor (si no existe, usar el valor por defecto en comms.c)
    // -------------------------------------------------------
    const char *rules_dir = getenv("AGENT_RULES_DIR");
    if (!rules_dir) rules_dir = "rules"; // valor por defecto local

    const char *endpoint = getenv("AGENT_ENDPOINT");
    if (endpoint) {
        // Si el módulo comms permite pasar endpoint en init, lo hacemos
        log_info("Se usará endpoint desde AGENT_ENDPOINT: %s", endpoint);
    } else {
        log_info("No se encontró AGENT_ENDPOINT (se usará valor por defecto en comms)");
    }

    // -------------------------------------------------------
    // 3) Inicializar motor YARA y cargar reglas
    // -------------------------------------------------------
    log_info("Inicializando motor YARA (reglas en '%s')...", rules_dir);
    if (init_yara(rules_dir) != 0) {
        log_error("Fallo al inicializar YARA. Abortando arranque.");
        // No hacemos cleanup extensivo porque no se inicializó nada todavía
        return 1;
    }
    log_info("YARA inicializado correctamente");

    // -------------------------------------------------------
    // 4) Inicializar comunicaciones (libcurl o similar)
    //    Pasamos endpoint si está definido en entorno; si no, init_comms
    //    usará su valor por defecto.
    // -------------------------------------------------------
    if (endpoint) {
        if (init_comms(endpoint) != 0) {
            log_error("Fallo al inicializar comunicaciones con el servidor. Abortando.");
            finalize_yara();
            return 1;
        }
    } else {
        if (init_comms(NULL) != 0) { // permite que init_comms use su valor por defecto
            log_error("Fallo al inicializar comunicaciones con el servidor. Abortando.");
            finalize_yara();
            return 1;
        }
    }
    log_info("Módulo de comunicaciones inicializado");

    // -------------------------------------------------------
    // 5) Iniciar monitor ETW de procesos (subproceso/hilo interno)
    // -------------------------------------------------------
    log_info("Iniciando monitor ETW para procesos...");
    if (start_etw_process_monitor() != 0) {
        log_error("Fallo al iniciar monitor ETW. Abortando.");
        cleanup_comms();     // intentar limpiar comms si existe
        finalize_yara();
        return 1;
    }
    log_info("Monitor ETW iniciado correctamente");

    // -------------------------------------------------------
    // 6) Bucle principal: mantener agente vivo hasta recibir señal
    //    El trabajo ocurre en callbacks del ETW; aquí solo mantenemos
    //    un hilo principal para coordinar y permitir shutdown ordenado.
    // -------------------------------------------------------
    log_info("Agente en ejecución. Presiona Ctrl+C para detener.");
    while (g_running) {
        Sleep(1000); // dormir 1 segundo para no consumir CPU
    }

    // -------------------------------------------------------
    // 7) Secuencia de apagado ordenado
    // -------------------------------------------------------
    log_info("Iniciando limpieza y apagado ordenado...");

    // 7.1 Detener/limpiar monitor ETW (debes implementar stop_etw_process_monitor)
    log_info("Deteniendo monitor ETW...");
    stop_etw_process_monitor();

    // 7.2 Limpiar comunicaciones
    log_info("Limpiando subsistema de comunicaciones...");
    cleanup_comms(); // si no tienes esta función, implementa o comenta

    // 7.3 Finalizar motor YARA y liberar recursos
    log_info("Finalizando motor YARA...");
    finalize_yara();

    // 7.4 Mensaje final y salida limpia
    log_info("Agente detenido correctamente. Bye.");
    return 0;
}