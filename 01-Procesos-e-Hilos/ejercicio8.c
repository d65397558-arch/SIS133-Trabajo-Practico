#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define TAM_BUFFER 5
#define ITEMS_POR_HILO 10

int buffer[TAM_BUFFER];
int entrada = 0; // Indice circular para insertar
int salida = 0;  // Indice circular para extraer

sem_t vacios;          // Cuenta espacios libres en el buffer
sem_t llenos;          // Cuenta datos disponibles para consumir
pthread_mutex_t mutex; // Protege el acceso simultaneo al buffer

void* productor(void* arg) {
    int id = *(int*)arg;
    free(arg);

    for (int i = 0; i < ITEMS_POR_HILO; i++) {
        int dato = rand() % 100 + 1;

        sem_wait(&vacios);          // Espera si el buffer esta lleno
        pthread_mutex_lock(&mutex); // Bloquea la seccion critica

        buffer[entrada] = dato;
        printf("[Productor %d] Inserto %d en pos %d\n", id, dato, entrada);
        entrada = (entrada + 1) % TAM_BUFFER; // Avanza de forma circular

        pthread_mutex_unlock(&mutex); // Libera el buffer
        sem_post(&llenos);            // Avisa que hay un nuevo dato listo

        sleep(1);
    }
    return NULL;
}

void* consumidor(void* arg) {
    int id = *(int*)arg;
    free(arg);

    for (int i = 0; i < ITEMS_POR_HILO; i++) {
        sem_wait(&llenos);          // Espera si el buffer esta vacio
        pthread_mutex_lock(&mutex); // Bloquea la seccion critica

        int dato = buffer[salida];
        printf("\t[Consumidor %d] Extrajo %d de pos %d\n", id, dato, salida);
        salida = (salida + 1) % TAM_BUFFER; // Avanza de forma circular

        pthread_mutex_unlock(&mutex); // Libera el buffer
        sem_post(&vacios);            // Avisa que se libero un espacio

        sleep(2);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t prod[2], cons[2];

    // Semaforo 'vacios' inicia en 5 y 'llenos' en 0 segun el enunciado
    sem_init(&vacios, 0, TAM_BUFFER);
    sem_init(&llenos, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Lanzamos 2 productores y 2 consumidores
    for (int i = 0; i < 2; i++) {
        int* id_p = malloc(sizeof(int));
        int* id_c = malloc(sizeof(int));
        *id_p = i + 1;
        *id_c = i + 1;
        pthread_create(&prod[i], NULL, productor, id_p);
        pthread_create(&cons[i], NULL, consumidor, id_c);
    }

    // Epseramos a que los 4 hilos terminen
    for (int i = 0; i < 2; i++) {
        pthread_join(prod[i], NULL);
        pthread_join(cons[i], NULL);
    }
    sem_destroy(&vacios);
    sem_destroy(&llenos);
    pthread_mutex_destroy(&mutex);

    return 0;
}