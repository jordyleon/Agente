#ifndef PROCESS_MONITOR_H
#define PROCESS_MONITOR_H

#ifdef __cplusplus
extern "C" {
#endif

void handle_new_process(const char *process_name);

#ifdef __cplusplus
}
#endif

#endif // PROCESS_MONITOR_H