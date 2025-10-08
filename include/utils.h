#ifndef UTILS_H
#define UTILS_H

#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif

// Logging simple (INFO / WARN / ERROR) — implementado en src/utils.c
void log_info(const char* format, ...);
void log_warn(const char* format, ...);
void log_error(const char* format, ...);

#ifdef __cplusplus
}
#endif

#endif // UTILS_H