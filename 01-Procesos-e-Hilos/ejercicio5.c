#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {

    pid_t pid;

    // PROCESO 1
    printf("Proceso 1\n");
    fflush(stdout);

    // PROCESO 2: ejecutar ls -l
    pid = fork();

    if (pid == 0) {
        printf("Proceso 2: ejecutando ls -l\n");
        fflush(stdout);

        execlp("ls", "ls", "-l", (char *)NULL);

        perror("Error al ejecutar ls");
        exit(1);
    }

    if (pid < 0) {
        perror("Error en fork");
        return 1;
    }

    waitpid(pid, NULL, 0);

    // PROCESO 3: ejecutar touch texto.txt
    pid = fork();

    if (pid == 0) {
        printf("Proceso 3: creando texto.txt\n");
        fflush(stdout);

        execlp("touch", "touch", "texto.txt", (char *)NULL);

        perror("Error al ejecutar touch");
        exit(1);
    }

    if (pid < 0) {
        perror("Error en fork");
        return 1;
    }

    waitpid(pid, NULL, 0);

    // PROCESO 4: ejecutar cat *.c
    pid = fork();

    if (pid == 0) {
        printf("Proceso 4: mostrando archivos .c\n");
        fflush(stdout);

        execlp("sh", "sh", "-c", "cat *.c", (char *)NULL);

        perror("Error al ejecutar cat");
        exit(1);
    }

    if (pid < 0) {
        perror("Error en fork");
        return 1;
    }

    waitpid(pid, NULL, 0);

    printf("\nTodos los procesos finalizaron.\n");

    return 0;
}
