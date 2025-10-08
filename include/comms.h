#ifndef COMMS_H
#define COMMS_H

#ifdef __cplusplus
extern "C" {
#endif

// Definición portable de BOOL si no existe (útil en Linux)
#ifndef BOOL
typedef int BOOL;
#define TRUE 1
#define FALSE 0
#endif

// Inicializa el subsistema de comunicaciones.
// - serverUrl puede ser NULL para usar el valor por defecto.
// Retorna TRUE si inicializó correctamente (modo simulado devuelve TRUE).
BOOL init_comms(const char* serverUrl);

// Envía un evento JSON al servidor (modo simulado).
// - jsonData: cadena JSON (null-terminated).
// Retorna TRUE si el envío se consideró exitoso (simulado).
BOOL send_event_to_server(const char* jsonData);

// Limpia recursos del subsistema de comunicaciones.
void close_comms(void);

#ifdef __cplusplus
}
#endif

#endif // COMMS_H