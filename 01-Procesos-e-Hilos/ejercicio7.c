#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>
#include <time.h>

#define TAM 10000000

int *numeros;
int numero_buscar;

typedef struct {
    int inicio;
    int fin;
} DatosBusqueda;

// Obtener fecha y hora actual
void obtener_fecha(char *fecha) {

    time_t ahora = time(NULL);
    struct tm tiempo;

    localtime_r(&ahora, &tiempo);

    strftime(fecha, 100, "%d/%m/%Y %H:%M:%S", &tiempo);
}

// HILO 1: mostrar fecha en consola
void *mostrar_fecha(void *arg) {

    char fecha[100];

    for (int i = 0; i < 12; i++) {

        obtener_fecha(fecha);

        printf("Fecha por consola: %s\n", fecha);
        fflush(stdout);

        if (i < 11)
            sleep(2);
    }

    return NULL;
}

// HILO 2: escribir fecha en archivo
void *guardar_fecha(void *arg) {

    FILE *archivo = fopen("fechas.txt", "a");

    if (archivo == NULL) {
        perror("Error al abrir fechas.txt");
        return NULL;
    }

    char fecha[100];

    for (int i = 0; i < 8; i++) {

        obtener_fecha(fecha);

        fprintf(archivo, "Fecha guardada: %s\n", fecha);
        fflush(archivo);

        if (i < 7)
            sleep(3);
    }

    fclose(archivo);

    return NULL;
}

// HILOS 3 Y 4: buscar número
void *buscar_numero(void *arg) {

    DatosBusqueda *datos = (DatosBusqueda *)arg;

    int encontrado = 0;

    for (int i = datos->inicio; i < datos->fin; i++) {

        if (numeros[i] == numero_buscar) {

            printf("Numero encontrado en posicion: %d\n", i);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("Numero no encontrado en el rango %d - %d\n",
               datos->inicio, datos->fin - 1);
    }

    return NULL;
}

// Primer proceso hijo: crear hilos de fecha
void proceso_fechas() {

    pthread_t hilo1, hilo2;

    pthread_create(&hilo1, NULL, mostrar_fecha, NULL);
    pthread_create(&hilo2, NULL, guardar_fecha, NULL);

    pthread_join(hilo1, NULL);
    pthread_join(hilo2, NULL);

    printf("Proceso de fechas finalizado.\n");
}

// Segundo proceso hijo: crear hilos de búsqueda
void proceso_busqueda() {

    pthread_t hilo3, hilo4;

    numeros = malloc(TAM * sizeof(int));

    if (numeros == NULL) {
        perror("Error al reservar memoria");
        exit(1);
    }

    srand(time(NULL));

    printf("Generando 10 millones de numeros...\n");

    for (int i = 0; i < TAM; i++) {
        numeros[i] = rand() % 1000000;
    }

    DatosBusqueda datos1 = {0, TAM / 2};
    DatosBusqueda datos2 = {TAM / 2, TAM};

    pthread_create(&hilo3, NULL, buscar_numero, &datos1);
    pthread_create(&hilo4, NULL, buscar_numero, &datos2);

    pthread_join(hilo3, NULL);
    pthread_join(hilo4, NULL);

    free(numeros);

    printf("Proceso de busqueda finalizado.\n");
}

int main() {

    int pid1, pid2;
    int estado;

    printf("Ingrese el numero que desea buscar: ");
    scanf("%d", &numero_buscar);

    // CREAR PRIMER PROCESO HIJO
    pid1 = fork();

    if (pid1 == 0) {

        printf("\nProceso hijo 1: fechas\n");
        proceso_fechas();

        exit(0);
    }

    if (pid1 < 0) {
        perror("Error al crear primer proceso");
        return 1;
    }

    // CREAR SEGUNDO PROCESO HIJO
    pid2 = fork();

    if (pid2 == 0) {

        printf("\nProceso hijo 2: busqueda\n");
        proceso_busqueda();

        exit(0);
    }

    if (pid2 < 0) {
        perror("Error al crear segundo proceso");
        waitpid(pid1, NULL, 0);
        return 1;
    }

    // EL PADRE ESPERA A LOS DOS HIJOS
    waitpid(pid1, &estado, 0);
    waitpid(pid2, &estado, 0);

    printf("\nLos dos procesos finalizaron.\n");

    return 0;
}
