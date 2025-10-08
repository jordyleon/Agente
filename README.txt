<<<<<<< HEAD
agente/
│── include/
│   ├── etw_process.h   // Monitor de procesos ETW
│   ├── utils.h         // Logs y helpers
│   ├── comms.h         // Comunicación con el servidor
│   ├── yara_scan.h     // Interfaz del motor YARA
│
│── src/
│   ├── main.c          // Punto de entrada del agente
│   ├── etw_process.c   // Lógica de captura ETW
│   ├── utils.c         // Funciones de utilidad
│   ├── comms.c         // Comunicación HTTP/HTTPS
│   ├── yara_scan.c     // Lógica de integración con YARA
│
│── rules/
│   ├── malware_rules.yar   // Archivo de reglas YARA (editable sin recompilar)
│   ├── ransomware.yar
│
│── build/              // Binarios compilados (.exe, logs, etc.)
=======
agente/
│── include/
│   ├── etw_process.h   // Monitor de procesos ETW
│   ├── utils.h         // Logs y helpers
│   ├── comms.h         // Comunicación con el servidor
│   ├── yara_scan.h     // Interfaz del motor YARA
│
│── src/
│   ├── main.c          // Punto de entrada del agente
│   ├── etw_process.c   // Lógica de captura ETW
│   ├── utils.c         // Funciones de utilidad
│   ├── comms.c         // Comunicación HTTP/HTTPS
│   ├── yara_scan.c     // Lógica de integración con YARA
│
│── rules/
│   ├── malware_rules.yar   // Archivo de reglas YARA (editable sin recompilar)
│   ├── ransomware.yar
│
│── build/              // Binarios compilados (.exe, logs, etc.)
>>>>>>> a2328bf0e51caf2eff9d4b3ae9a8719c545b5a27
