
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include "comun.h"

int main() {

    int fd;
    DatosCompartidos *datos;

    fd = shm_open(NOMBRE_SHM, O_CREAT | O_RDWR, 0666);

    if (fd == -1) {
        perror("Error al crear memoria");
        return 1;
    }

    ftruncate(fd, sizeof(DatosCompartidos));

    datos = mmap(NULL, sizeof(DatosCompartidos),
                 PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    if (datos == MAP_FAILED) {
        perror("Error al conectar memoria");
        close(fd);
        shm_unlink(NOMBRE_SHM);
        return 1;
    }

    close(fd);

    datos->estado = 0;

    printf("EMISOR: Escribe un mensaje: ");
    fgets(datos->mensaje, TAM_MSG, stdin);

    datos->mensaje[strcspn(datos->mensaje, "\n")] = '\0';

    datos->estado = 1;

    printf("EMISOR: Mensaje enviado. Esperando respuesta...\n");

    while (datos->estado != 2) {
        usleep(100000);
    }

    printf("EMISOR: Respuesta recibida: %s\n", datos->mensaje);

    munmap(datos, sizeof(DatosCompartidos));
    shm_unlink(NOMBRE_SHM);

    printf("EMISOR: Memoria compartida eliminada.\n");

    return 0;
}
