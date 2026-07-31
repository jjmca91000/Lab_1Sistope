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
    // Si fork devolvió el PID al padre o un error, se lo entrega para que gestione el resultado.
    if (hijo != 0) return hijo;
    // Si este proceso es el hijo, redirige su entrada antes de reemplazarse por el nodo sucesor.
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
    // Si la configuración o la imagen original no llegan correctamente, no puede preprocesar.
    if (argc != 6 || recibir_imagen(STDIN_FILENO, &original)) { fprintf(stderr, "Trama de imagen inválida.\n"); return 1; }
    procesada = apertura_morfologica(&original);
    // Si falla la apertura o la pipe principal, libera imágenes antes de abortar.
    if (procesada.pixeles == NULL || pipe(hough_pipe)) { perror("preprocesamiento"); liberar_imagen(&original); liberar_imagen(&procesada); return 1; }
    debug = argv[5][0] == '1' && argv[5][1] == '\0';
    // Si se solicitó debug y no se crea su pipe, cierra la rama principal y termina de forma segura.
    if (debug && pipe(ruido_pipe)) { perror("pipe ruido"); close(hough_pipe[0]); close(hough_pipe[1]); liberar_imagen(&original); liberar_imagen(&procesada); return 1; }
    /* Estos extremos no deben sobrevivir a execv en hijos que no escriben. */
    // Si no puede marcar los descriptores para cerrarse tras exec, evita herencias de pipes abiertas.
    if (fcntl(hough_pipe[0], F_SETFD, FD_CLOEXEC) < 0 || fcntl(hough_pipe[1], F_SETFD, FD_CLOEXEC) < 0 || (debug && (fcntl(ruido_pipe[0], F_SETFD, FD_CLOEXEC) < 0 || fcntl(ruido_pipe[1], F_SETFD, FD_CLOEXEC) < 0))) { perror("fcntl pipe"); close(hough_pipe[0]); close(hough_pipe[1]); if (debug) { close(ruido_pipe[0]); close(ruido_pipe[1]); } liberar_imagen(&original); liberar_imagen(&procesada); return 1; }
    char *hough_args[] = { "./tHough", argv[1], argv[2], argv[3], argv[4], NULL };
    hough = lanzar_hijo(hough_pipe[0], hough_args);
    // Si no se crea tHough, libera pipes e imágenes para no dejar recursos pendientes.
    if (hough < 0) { perror("fork tHough"); close(hough_pipe[0]); close(hough_pipe[1]); if (debug) { close(ruido_pipe[0]); close(ruido_pipe[1]); } liberar_imagen(&original); liberar_imagen(&procesada); return 1; }
    close(hough_pipe[0]);
    // Si el usuario activó debug, crea el segundo hijo antes de enviar imágenes grandes.
    if (debug) {
        char *ruido_args[] = { "./aDeRuido", NULL };
        ruido = lanzar_hijo(ruido_pipe[0], ruido_args);
        // Si no se crea aDeRuido, cierra los canales y espera a Hough antes de finalizar.
        if (ruido < 0) { perror("fork aDeRuido"); close(ruido_pipe[0]); close(ruido_pipe[1]); close(hough_pipe[1]); waitpid(hough, &estado_hough, 0); liberar_imagen(&original); liberar_imagen(&procesada); return 1; }
        close(ruido_pipe[0]);
    }
    int error = enviar_imagen(hough_pipe[1], &procesada); close(hough_pipe[1]);
    // Si existe la rama debug, transmite ambas imágenes por su pipe independiente.
    if (debug) {
        error |= enviar_imagen(ruido_pipe[1], &original);
        error |= enviar_imagen(ruido_pipe[1], &procesada);
        close(ruido_pipe[1]);
    }
    liberar_imagen(&original); liberar_imagen(&procesada);
    // Si Hough no termina correctamente, marca el resultado de preprocesamiento como fallido.
    if (waitpid(hough, &estado_hough, 0) < 0 || !(WIFEXITED(estado_hough) && WEXITSTATUS(estado_hough) == 0)) error = 1;
    // Si debug estaba activo y su hijo falla, también propaga el error al lanzador.
    if (debug && (waitpid(ruido, &estado_ruido, 0) < 0 || !(WIFEXITED(estado_ruido) && WEXITSTATUS(estado_ruido) == 0))) error = 1;
    // Si alguna transmisión o hijo falló devuelve error; de lo contrario confirma la etapa.
    return error ? 1 : 0;
}
