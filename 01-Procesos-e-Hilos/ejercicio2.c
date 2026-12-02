#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int pipe_padre_a_hijo[2]; // Tubería 1: Padre -> Hijo
    int pipe_hijo_a_padre[2]; // Tubería 2: Hijo -> Padre

    if (pipe(pipe_padre_a_hijo) == -1 || pipe(pipe_hijo_a_padre) == -1) {
        perror("Error al crear las tuberías");
        exit(1);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Error en fork");
        exit(1);
    } 
    else if (pid == 0) {
        // --- PROCESO HIJO ---
        close(pipe_padre_a_hijo[1]); // Cierra extremo de escritura de tubería 1
        close(pipe_hijo_a_padre[0]); // Cierra extremo de lectura de tubería 2

        int numeros_recibidos[10];
        read(pipe_padre_a_hijo[0], numeros_recibidos, sizeof(numeros_recibidos));
        close(pipe_padre_a_hijo[0]);

        // Calcular el promedio
        int suma = 0;
        for (int i = 0; i < 10; i++) {
            suma += numeros_recibidos[i];
        }
        float promedio = (float)suma / 10.0;

        // Enviar promedio de vuelta al padre
        write(pipe_hijo_a_padre[1], &promedio, sizeof(promedio));
        close(pipe_hijo_a_padre[1]);

        exit(0);
    } 
    else {
        // --- PROCESO PADRE ---
        close(pipe_padre_a_hijo[0]); // Cierra extremo de lectura de tubería 1
        close(pipe_hijo_a_padre[1]); // Cierra extremo de escritura de tubería 2

        int arreglo[10] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};

        printf("Padre enviando arreglo: ");
        for (int i = 0; i < 10; i++) {
            printf("%d ", arreglo[i]);
        }
        printf("\n");

        // Enviar arreglo al hijo
        write(pipe_padre_a_hijo[1], arreglo, sizeof(arreglo));
        close(pipe_padre_a_hijo[1]);

        // Leer resultado del hijo
        float promedio_recibido;
        read(pipe_hijo_a_padre[0], &promedio_recibido, sizeof(promedio_recibido));
        close(pipe_hijo_a_padre[0]);

        wait(NULL); // Esperar a que termine el hijo
        printf("Padre recibió el promedio: %.2f\n", promedio_recibido);
    }

    return 0;
}