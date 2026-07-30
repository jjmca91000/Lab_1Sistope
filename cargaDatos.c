#include "comunicacion.h"
#include "fcargaDatos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

// Entradas: estado de hijo.
// Salidas: 0 si terminó correctamente; 1 en otro caso.
// Descripción: Propaga el resultado del sucesor.
static int estado_hijo(int estado) { return WIFEXITED(estado) && WEXITSTATUS(estado) == 0 ? 0 : 1; }

// Entradas: configuración recibida por execv.
// Salidas: código de salida del nodo.
// Descripción: Recibe ruta por pipe, carga el binario y ejecuta preprocesamiento.
int main(int argc, char **argv) {
    uint32_t largo;
    char *ruta;
    Imagen imagen;
    int pipefd[2], estado;
    if (argc != 6 || read_full(STDIN_FILENO, &largo, sizeof largo) || largo == 0U || largo > 1048576U) { fprintf(stderr, "Ruta inicial inválida.\n"); return 1; }
    ruta = malloc((size_t)largo + 1U);
    if (ruta == NULL || read_full(STDIN_FILENO, ruta, largo)) { free(ruta); fprintf(stderr, "No se pudo leer ruta.\n"); return 1; }
    if (memchr(ruta, '\0', largo) != NULL) { free(ruta); fprintf(stderr, "Ruta inicial inválida.\n"); return 1; }
    ruta[largo] = '\0';
    if (cargar_archivo_binario(ruta, &imagen)) { fprintf(stderr, "Archivo binario inválido: %s\n", ruta); free(ruta); return 1; }
    free(ruta);
    if (pipe(pipefd)) { perror("pipe preprocesamiento"); liberar_imagen(&imagen); return 1; }
    pid_t hijo = fork();
    if (hijo < 0) { perror("fork preprocesamiento"); close(pipefd[0]); close(pipefd[1]); liberar_imagen(&imagen); return 1; }
    if (hijo == 0) {
        close(pipefd[1]); if (dup2(pipefd[0], STDIN_FILENO) < 0) { perror("dup2 preprocesamiento"); _exit(1); } close(pipefd[0]);
        char *args[] = { "./preprocesamiento", argv[1], argv[2], argv[3], argv[4], argv[5], NULL };
        execv(args[0], args); perror("execv preprocesamiento"); _exit(1);
    }
    close(pipefd[0]);
    int error = enviar_imagen(pipefd[1], &imagen); close(pipefd[1]); liberar_imagen(&imagen);
    if (waitpid(hijo, &estado, 0) < 0) return 1;
    return error || estado_hijo(estado) ? 1 : 0;
}
