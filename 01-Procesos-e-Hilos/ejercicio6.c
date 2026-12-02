#include <stdio.h>
#include <pthread.h>
#define NUM_HILOS 4
#define ITERACIONES 100000000LL
//Estructura para enviar datos a cada hilo
typedef struct {
    long long inicio;
    long long fin;
    int id;
    double suma;
} DatosHilo;
//Funcion para calcular la serie de Leibniz
void *calcular_pi(void *arg){
    DatosHilo *datos = (DatosHilo *)arg;
    datos->suma = 0.0;
    for (long long i = datos->inicio; i < datos->fin; i++){
        if (i % 2 == 0){
            datos->suma += 1.0 / (2.0 * i + 1.0);
        }
        else{
            datos->suma -= 1.0 / (2.0 * i + 1.0);
        }
    }
    return NULL;
}
//Funcion principal
int main(){
    pthread_t hilos[NUM_HILOS];
    DatosHilo datos[NUM_HILOS];
    long long tam_bloque = ITERACIONES / NUM_HILOS;
    //Crear los cuatro hilos
    for (int i = 0; i < NUM_HILOS; i++){
        datos[i].inicio = i * tam_bloque;
        datos[i].fin = (i == NUM_HILOS - 1)
                       ? ITERACIONES
                       : (i + 1) * tam_bloque;

        datos[i].id = i + 1;
        datos[i].suma = 0.0;

        if (pthread_create(&hilos[i], NULL, calcular_pi, &datos[i]) != 0){
            printf("Error al crear el hilo %d\n", i + 1);
            return 1;
        }
    }
    //Esperar a que terminen los cuatro hilos
    for (int i = 0; i < NUM_HILOS; i++){
        pthread_join(hilos[i], NULL);
    }
    //Sumar los resultados de cada hilo
    double suma_total = 0.0;
    printf("RESULTADOS POR HILO\n");

    for (int i = 0; i < NUM_HILOS; i++){
        printf("Hilo %d: %.12f\n",
               datos[i].id, datos[i].suma);

        suma_total += datos[i].suma;
    }
    //Calcular el valor aproximado de PI
    double pi = 4.0 * suma_total;
    printf("\nValor aproximado de PI: %.12f\n", pi);

    return 0;
}
