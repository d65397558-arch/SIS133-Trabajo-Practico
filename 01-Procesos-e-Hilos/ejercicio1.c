#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

int main() {
    pid_t pid;
    int codigos_salida[3] = {10, 20, 30}; // Códigos distintos para cada hijo

    for (int i = 0; i < 3; i++) {
        pid = fork();

        if (pid < 0) {
            perror("Error al crear el proceso hijo");
            exit(1);
        } 
        else if (pid == 0) {
            // Código del proceso hijo
            // Semilla distinta para cada hijo usando su propio PID
            srand(time(NULL) ^ getpid());
            int tiempo = (rand() % 3) + 1; // Aleatorio entre 1 y 3 segundos

            printf("[Hijo %d] Mi PID: %d | PID Padre: %d | Durmiendo %d seg...\n",
                   i + 1, getpid(), getppid(), tiempo);
            
            sleep(tiempo);
            exit(codigos_salida[i]); // Termina devolviendo su código
        }
    }

    // Código del proceso padre: espera a los 3 hijos
    int status;
    pid_t pid_terminado;
    printf("\n--- Orden de finalización ---\n");

    for (int i = 0; i < 3; i++) {
        pid_terminado = wait(&status);
        if (WIFEXITED(status)) {
            printf("%d° en terminar -> PID: %d | Código de salida: %d\n",
                   i + 1, pid_terminado, WEXITSTATUS(status));
        }
    }

    return 0;
}