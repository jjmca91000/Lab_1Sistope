#include "comunicacion.h"
#include "ftHough.h"

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

// Entradas: argumentos de radio, umbral, vecindad y salida.
// Salidas: código de salida del nodo.
// Descripción: Calcula Hough, ejecuta resultados y le transmite el acumulador.
int main(int argc, char **argv) {
    Imagen imagen;
    int32_t *acumulador;
    int pipefd[2], estado;
    int radio;
    if (argc != 5 || sscanf(argv[1], "%d", &radio) != 1 || radio <= 0 || recibir_imagen(STDIN_FILENO, &imagen)) { fprintf(stderr, "Entrada Hough inválida.\n"); return 1; }
    int32_t ancho = imagen.ancho, alto = imagen.alto;
    acumulador = transformada_hough(&imagen, radio); liberar_imagen(&imagen);
    if (acumulador == NULL || pipe(pipefd)) { perror("tHough"); free(acumulador); return 1; }
    pid_t hijo = fork();
    if (hijo < 0) { perror("fork resultados"); close(pipefd[0]); close(pipefd[1]); free(acumulador); return 1; }
    if (hijo == 0) {
        close(pipefd[1]); if (dup2(pipefd[0], STDIN_FILENO) < 0) { perror("dup2 resultados"); _exit(1); } close(pipefd[0]);
        char *args[] = { "./resultados", argv[2], argv[3], argv[4], NULL };
        execv(args[0], args); perror("execv resultados"); _exit(1);
    }
    close(pipefd[0]);
    int error = enviar_acumulador(pipefd[1], ancho, alto, acumulador); close(pipefd[1]); free(acumulador);
    if (waitpid(hijo, &estado, 0) < 0 || !(WIFEXITED(estado) && WEXITSTATUS(estado) == 0)) error = 1;
    return error ? 1 : 0;
}
