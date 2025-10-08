#ifndef ETW_PROCESS_H
#define ETW_PROCESS_H

#ifdef __cplusplus
extern "C" {
#endif

// Inicia el monitor de procesos (ETW en Windows, monitor simulado en pruebas).
// Retorna 0 en éxito, distinto de 0 en error.
int start_etw_process_monitor(void);

// Detiene el monitor de procesos.
void stop_etw_process_monitor(void);

#ifdef __cplusplus
}
#endif

#endif // ETW_PROCESS_H