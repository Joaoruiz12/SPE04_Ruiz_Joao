# SPE04_Ruiz_Joao
Practica de comunicacion entre procesos mediante memoria compartida POSIX

# Practica de Sistemas Operativos

## Comunicacion entre procesos mediante memoria compartida POSIX

### Nombre:
- Joao Ruiz

### Archivos del proyecto
- comun.h: contiene la estructura de datos compartidos.
- emisor.c: crea la memoria compartida y envia un mensaje.
- receptor.c: recibe el mensaje y lo convierte a mayusculas.

### Compilacion

gcc -Wall -Wextra emisor.c -o emisor -lrt

gcc -Wall -Wextra receptor.c -o receptor -lrt

### Ejecucion

Primero ejecutar:

./emisor

En otra terminal ejecutar:

./receptor

### Funcionamiento
El emisor envia un mensaje mediante memoria compartida POSIX.
El receptor recibe el mensaje, lo convierte a mayusculas
y devuelve la respuesta al emisor.
