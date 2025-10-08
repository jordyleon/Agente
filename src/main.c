// ============================================================================
// Proyecto : Agente de Seguridad (Windows) - main.c (modo pruebas sin YARA/libcurl)
// Descripción:
//   Versión temporal del main donde se comentan las llamadas a YARA y libcurl
//   para permitir compilación y pruebas sin depender de esas librerías.
//   Todas las modificaciones están marcadas claramente para poder revertir.
// ============================================================================

#define _CRT_SECURE_NO_WARNINGS

#include <windows.h>    // Sleep, SetConsoleCtrlHandler, etc.
#include <stdio.h>
#include <stdlib.h>

// Headers del proyecto
#include "utils.h"          // log_info, log_warn, log_error
#include "etw_process.h"    // start_etw_process_monitor, stop_etw_process_monitor
#include "yara_scan.h"   // COMENTADO temporalmente (dependencia YARA)
// #include "comms.h"       // COMENTADO temporalmente (dependencia libcurl)

// ---------------------------------------------------------------------------
// Variable global que controla el ciclo principal.
// Volatile porque será modificada por el handler de consola en otro hilo.
// ---------------------------------------------------------------------------
static volatile BOOL g_running = TRUE;

// ---------------------------------------------------------------------------
// Handler para Ctrl+C / cierre de consola.
// ---------------------------------------------------------------------------
BOOL WINAPI ConsoleCtrlHandler(DWORD ctrlType) {
    switch (ctrlType) {
        case CTRL_C_EVENT:
        case CTRL_CLOSE_EVENT:
        case CTRL_SHUTDOWN_EVENT:
        case CTRL_LOGOFF_EVENT:
            log_warn("Señal de terminación recibida, iniciando apagado ordenado...");
            g_running = FALSE;
            return TRUE;
        default:
            return FALSE;
    }
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------
int main(int argc, char **argv) {
    // Si se pasó la opción --scan, ejecutamos el escaneo y salimos.
    if (argc > 1 && strcmp(argv[1], "--scan") == 0) {
        printf("[INFO] Ejecutando escaneo completo (modo --scan)...\n");
        yara_scan_directory("./");
        // finalizar ejecución después del escaneo
        return 0;
    }

    // Si no se pasó --scan, seguimos con el arranque normal del agente.
    // Registrar handler de consola (Ctrl+C)
    if (!SetConsoleCtrlHandler(ConsoleCtrlHandler, TRUE)) {
        log_error("No se pudo registrar el manejador de Ctrl+C");
        // No abortamos por esto; solo hacemos log.
    }

    log_info("=== Arrancando agente de seguridad (modo PRUEBAS: YARA/CURL deshabilitados) ===");

    // -----------------------------------------------------------------------
    // CONFIG: lectura de variables de entorno (opcional)
    // -----------------------------------------------------------------------
    const char *rules_dir = getenv("AGENT_RULES_DIR");
    if (!rules_dir) rules_dir = "rules"; // valor por defecto local
    const char *endpoint = getenv("AGENT_ENDPOINT");

    // -----------------------------------------------------------------------
    // INICIALIZACIÓN (temporalmente omitidas YARA y CURL)
    // -----------------------------------------------------------------------
    // --- INICIO CAMBIO TEMPORAL ---
    log_info("[TEMP] Inicialización de YARA OMITIDA en esta ejecución de prueba.");
    log_info("[TEMP] Inicialización de comunicaciones (libcurl) OMITIDA en esta ejecución de prueba.");
    // Si deseas ver el valor usado para reglas/endpoint:
    log_info("[TEMP] Rutas: rules_dir='%s' endpoint='%s'", rules_dir, endpoint ? endpoint : "(no definido)");
    // --- FIN CAMBIO TEMPORAL ---

    // -----------------------------------------------------------------------
    // Iniciar monitor ETW de procesos
    // -----------------------------------------------------------------------
    log_info("Iniciando monitor ETW para procesos...");
    if (start_etw_process_monitor() != 0) {
        log_error("Fallo al iniciar monitor ETW. Abortando.");
        return 1;
    }
    log_info("Monitor ETW iniciado correctamente");

    // -----------------------------------------------------------------------
    // Bucle principal: mantener agente vivo hasta recibir señal
    // -----------------------------------------------------------------------
    log_info("Agente en ejecución. Presiona Ctrl+C para detener.");
    while (g_running) {
        Sleep(1000); // dormir 1 segundo para no consumir CPU
    }

    // -----------------------------------------------------------------------
    // Apagado ordenado
    // -----------------------------------------------------------------------
    log_info("Iniciando limpieza y apagado ordenado...");

    // 1) Detener monitor ETW
    log_info("Deteniendo monitor ETW...");
    stop_etw_process_monitor();

    // 2) Restaurar / limpiar subsistemas comentados (temporalmente omitidos)
    // --- INICIO CAMBIO TEMPORAL ---
    log_info("[TEMP] Limpieza de YARA OMITIDA (no se inicializó).");
    log_info("[TEMP] Limpieza de comunicaciones OMITIDA (no se inicializó).");
    // --- FIN CAMBIO TEMPORAL ---

    log_info("Agente detenido correctamente. Bye.");
    return 0;
}