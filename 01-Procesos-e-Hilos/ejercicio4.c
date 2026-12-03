#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define TOTAL_AUTOS 8
#define PLAZAS 3

sem_t estacionamiento; //seamforo para controlar el cupo de 3 plazas

void* auto_accion(void* arg) {
    int id = *(int*)arg;
    free(arg);

    // Espera si las 3 plazas estan ocupadas; si hay espacio, resta 1 y entra
    sem_wait(&estacionamiento);

    printf("Auto %d estacionado\n", id);
    sleep(2);
    printf("Auto %d saliendo\n", id);

    // Libera la plaza sumando 1 al semaforo para que entre otro auto
    sem_post(&estacionamiento);

    return NULL;
}

int main() {
    pthread_t hilos[TOTAL_AUTOS];

    // Inicializamos el semaforo en 3 (cantidad de plazas disponibles)
    sem_init(&estacionamiento, 0, PLAZAS);

    // Creamos los 8 hilos (autos) reservando memoria dinamica para cada ID
    for (int i = 0; i < TOTAL_AUTOS; i++) {
        int* id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&hilos[i], NULL, auto_accion, id);
    }

    // Esperamos a que todos los autos terminen de salir
    for (int i = 0; i < TOTAL_AUTOS; i++) {
        pthread_join(hilos[i], NULL);
    }

    sem_destroy(&estacionamiento);
    return 0;
}