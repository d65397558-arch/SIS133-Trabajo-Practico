
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define CANTIDAD_NUMEROS 10000000
#define NUM_HILOS 4
#define MAX_ALEATORIO 10000

//Arreglo global de numeros aleatorios
int numeros[CANTIDAD_NUMEROS];

//Variable global para almacenar los primos encontrados
long long total_primos = 0;

//Mutex para proteger la variable global
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

//Estructura para enviar datos a cada hilo
typedef struct {
    int inicio;
    int fin;
    int id;
    long long primos_locales;
} DatosHilo;

//Funcion para comprobar si un numero es primo
int es_primo(int numero)
{
    if (numero < 2)
        return 0;

    if (numero == 2)
        return 1;

    if (numero % 2 == 0)
        return 0;

    for (int i = 3; i <= numero / i; i += 2)
    {
        if (numero % i == 0)
            return 0;
    }

    return 1;
}

//Funcion que ejecutara cada hilo
void *contar_primos(void *arg)
{
    DatosHilo *datos = (DatosHilo *)arg;

    long long contador_local = 0;

    //Cada hilo analiza su parte del arreglo
    for (int i = datos->inicio; i < datos->fin; i++)
    {
        if (es_primo(numeros[i]))
        {
            contador_local++;
        }
    }

    //Seccion critica protegida por mutex
    pthread_mutex_lock(&mutex);

    total_primos += contador_local;

    pthread_mutex_unlock(&mutex);

    //Guardar resultado individual del hilo
    datos->primos_locales = contador_local;

    return NULL;
}

// Funcion principal
int main(){
    pthread_t hilos[NUM_HILOS];
    DatosHilo datos[NUM_HILOS];

    int tam_bloque = CANTIDAD_NUMEROS / NUM_HILOS;

    //Inicializar numeros aleatorios
    srand((unsigned int)time(NULL));

    printf("Generando 10 millones de numeros aleatorios...\n");

    for (int i = 0; i < CANTIDAD_NUMEROS; i++)
    {
        numeros[i] = rand() % MAX_ALEATORIO + 1;
    }

    printf("Numeros generados correctamente.\n\n");

    // Crear los cuatro hilos
    for (int i = 0; i < NUM_HILOS; i++)
    {
        datos[i].inicio = i * tam_bloque;

        datos[i].fin = (i == NUM_HILOS - 1)
                       ? CANTIDAD_NUMEROS
                       : (i + 1) * tam_bloque;

        datos[i].id = i + 1;
        datos[i].primos_locales = 0;

        if (pthread_create(&hilos[i], NULL,
                           contar_primos, &datos[i]) != 0)
        {
            printf("Error al crear el hilo %d.\n", i + 1);

            for (int j = 0; j < i; j++)
            {
                pthread_join(hilos[j], NULL);
            }

            pthread_mutex_destroy(&mutex);
            return EXIT_FAILURE;
        }
    }

    //Esperar a que terminen los cuatro hilos
    for (int i = 0; i < NUM_HILOS; i++)
    {
        if (pthread_join(hilos[i], NULL) != 0)
        {
            printf("Error al esperar el hilo %d.\n", i + 1);
            pthread_mutex_destroy(&mutex);
            return EXIT_FAILURE;
        }
    }

    //Mostrar resultados individuales
    printf("RESULTADOS POR HILO\n");

    for (int i = 0; i < NUM_HILOS; i++)
    {
        printf("Hilo %d: %lld numeros primos\n",
               datos[i].id,
               datos[i].primos_locales);
    }

    //Mostrar resultado general
    printf("\nTOTAL DE NUMEROS PRIMOS: %lld\n", total_primos);

    pthread_mutex_destroy(&mutex);

    return 0;
}
