#include <stdio.h>

// Función simulada para manejar nuevos procesos detectados
void handle_new_process(const char *process_name) {
    printf("[SIMULADO] Proceso detectado: %s\n", process_name);

    // Aquí podrías agregar más lógica, por ejemplo:
    // llamar a yara_scan_directory("./") para analizarlo
}