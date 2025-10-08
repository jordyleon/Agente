#ifndef YARA_SCAN_H
#define YARA_SCAN_H

#ifdef __cplusplus
extern "C" {
#endif

// Inicializa YARA (modo simulado).
// Retorna 0 en éxito (simulado).
int init_yara(const char* rules_dir);

// Escanea un archivo con YARA (modo simulado).
// Recibe la ruta en wchar_t para mantener compatibilidad con Windows.
int scan_file_with_yara(const wchar_t* file_path);

// Finaliza YARA (modo simulado).
void finalize_yara(void);

// Función auxiliar/simultada para escanear un directorio completo.
void yara_scan_directory(const char *path);

#ifdef __cplusplus
}
#endif

#endif // YARA_SCAN_H