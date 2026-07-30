#include "comunicacion.h"
#include "fpreprocesamiento.h"

#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

// Entradas: pipe de lectura, argumentos de tHough.
// Salidas: PID hijo o -1 ante error.
// Descripción: Crea un sucesor con su stdin conectado a la pipe indicada.
static pid_t lanzar_hijo(int lectura, char *const args[]) {
    pid_t hijo = fork();
    if (hijo != 0) return hijo;
    if (dup2(lectura, STDIN_FILENO) < 0) { perror("dup2 hijo"); _exit(1); }
    close(lectura);
    execv(args[0], args); perror("execv hijo"); _exit(1);
}

// Entradas: configuración de execv.
// Salidas: código de salida del nodo.
// Descripción: Abre la imagen y bifurca Hough y debug cuando corresponde.
int main(int argc, char **argv) {
    Imagen original = {0}, procesada = {0};
    int hough_pipe[2] = { -1, -1 }, ruido_pipe[2] = { -1, -1 }, estado_hough, estado_ruido;
    pid_t hough, ruido = -1;
    int debug;
    if (argc != 6 || recibir_imagen(STDIN_FILENO, &original)) { fprintf(stderr, "Trama de imagen inválida.\n"); return 1; }
    procesada = apertura_morfologica(&original);
    if (procesada.pixeles == NULL || pipe(hough_pipe)) { perror("preprocesamiento"); liberar_imagen(&original); liberar_imagen(&procesada); return 1; }
    debug = argv[5][0] == '1' && argv[5][1] == '\0';
    if (debug && pipe(ruido_pipe)) { perror("pipe ruido"); close(hough_pipe[0]); close(hough_pipe[1]); liberar_imagen(&original); liberar_imagen(&procesada); return 1; }
    /* Estos extremos no deben sobrevivir a execv en hijos que no escriben. */
    if (fcntl(hough_pipe[0], F_SETFD, FD_CLOEXEC) < 0 || fcntl(hough_pipe[1], F_SETFD, FD_CLOEXEC) < 0 || (debug && (fcntl(ruido_pipe[0], F_SETFD, FD_CLOEXEC) < 0 || fcntl(ruido_pipe[1], F_SETFD, FD_CLOEXEC) < 0))) { perror("fcntl pipe"); close(hough_pipe[0]); close(hough_pipe[1]); if (debug) { close(ruido_pipe[0]); close(ruido_pipe[1]); } liberar_imagen(&original); liberar_imagen(&procesada); return 1; }
    char *hough_args[] = { "./tHough", argv[1], argv[2], argv[3], argv[4], NULL };
    hough = lanzar_hijo(hough_pipe[0], hough_args);
    if (hough < 0) { perror("fork tHough"); close(hough_pipe[0]); close(hough_pipe[1]); if (debug) { close(ruido_pipe[0]); close(ruido_pipe[1]); } liberar_imagen(&original); liberar_imagen(&procesada); return 1; }
    close(hough_pipe[0]);
    if (debug) {
        char *ruido_args[] = { "./aDeRuido", NULL };
        ruido = lanzar_hijo(ruido_pipe[0], ruido_args);
        if (ruido < 0) { perror("fork aDeRuido"); close(ruido_pipe[0]); close(ruido_pipe[1]); close(hough_pipe[1]); waitpid(hough, &estado_hough, 0); liberar_imagen(&original); liberar_imagen(&procesada); return 1; }
        close(ruido_pipe[0]);
    }
    int error = enviar_imagen(hough_pipe[1], &procesada); close(hough_pipe[1]);
    if (debug) {
        error |= enviar_imagen(ruido_pipe[1], &original);
        error |= enviar_imagen(ruido_pipe[1], &procesada);
        close(ruido_pipe[1]);
    }
    liberar_imagen(&original); liberar_imagen(&procesada);
    if (waitpid(hough, &estado_hough, 0) < 0 || !(WIFEXITED(estado_hough) && WEXITSTATUS(estado_hough) == 0)) error = 1;
    if (debug && (waitpid(ruido, &estado_ruido, 0) < 0 || !(WIFEXITED(estado_ruido) && WEXITSTATUS(estado_ruido) == 0))) error = 1;
    return error ? 1 : 0;
}
