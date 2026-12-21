
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include "comun.h"

int main() {

    int fd;
    DatosCompartidos *datos;
    int i, j;
    char temp;

    fd = shm_open(NOMBRE_SHM, O_RDWR, 0666);

    if (fd == -1) {
        perror("Error al abrir memoria");
        return 1;
    }

    datos = mmap(NULL, sizeof(DatosCompartidos),
                 PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    if (datos == MAP_FAILED) {
        perror("Error al conectar memoria");
        close(fd);
        return 1;
    }

    close(fd);

    printf("RECEPTOR: Esperando mensaje...\n");

    while (datos->estado != 1) {
        usleep(100000);
    }

    printf("RECEPTOR: Mensaje recibido: %s\n", datos->mensaje);

    /* Invertir el mensaje */
    i = 0;
    j = strlen(datos->mensaje) - 1;

    while (i < j) {
        temp = datos->mensaje[i];
        datos->mensaje[i] = datos->mensaje[j];
        datos->mensaje[j] = temp;

        i++;
        j--;
    }

    datos->estado = 2;

    printf("RECEPTOR: Respuesta enviada: %s\n", datos->mensaje);

    munmap(datos, sizeof(DatosCompartidos));

    return 0;
}
