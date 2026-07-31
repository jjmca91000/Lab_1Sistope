#include "comunicacion.h"

#include <errno.h>
#include <getopt.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

// Entradas: texto numérico, mínimo y salida.
// Salidas: 0 si es un entero decimal válido; -1 en caso contrario.
// Descripción: Rechaza signos, espacios, decimales, texto extra y desbordes.
static int entero_decimal(const char *texto, long minimo, int *salida) {
    char *fin;
    long valor;
    // Si no existe texto o está vacío, no representa un número aceptable.
    if (texto == NULL || *texto == '\0') return -1;
    // Para cada carácter recibido, exige un dígito decimal sin signos ni espacios.
    for (const unsigned char *p = (const unsigned char *)texto; *p != 0U; ++p) if (*p < (unsigned char)'0' || *p > (unsigned char)'9') return -1;
    errno = 0; valor = strtol(texto, &fin, 10);
    // Si la conversión desborda, deja texto restante o cae fuera del rango, rechaza el valor.
    if (errno == ERANGE || *fin != '\0' || valor < minimo || valor > INT_MAX) return -1;
    *salida = (int)valor;
    return 0;
}

// Entradas: estado de waitpid.
// Salidas: 0 si el hijo terminó correctamente; 1 si falló.
// Descripción: Convierte estado de proceso en resultado del nodo padre.
// Si el hijo terminó normalmente con cero, devuelve éxito; en cualquier otro caso propaga fallo.
static int estado_hijo(int estado) { return WIFEXITED(estado) && WEXITSTATUS(estado) == 0 ? 0 : 1; }

// Entradas: argumentos de consola.
// Salidas: código de salida del lanzador.
// Descripción: Valida flags y ejecuta el primer nodo mediante una pipe inicial.
int main(int argc, char **argv) {
    const char *entrada = NULL, *salida = "reporte.csv";
    int radio = 0, umbral = 0, vecindad = 7, debug = 0;
    int tiene_i = 0, tiene_r = 0, tiene_t = 0, tiene_v = 0, tiene_o = 0, tiene_d = 0, opcion, pipefd[2], estado;
    // Mientras getopt entregue una flag, registra su valor y rechaza repeticiones o formatos inválidos.
    while ((opcion = getopt(argc, argv, ":i:r:t:v:o:d")) != -1) {
        switch (opcion) {
            case 'i': if (tiene_i++ || optarg[0] == '\0') goto uso; entrada = optarg; break;
            case 'r': if (tiene_r++ || entero_decimal(optarg, 1, &radio)) goto uso; break;
            case 't': if (tiene_t++ || entero_decimal(optarg, 0, &umbral)) goto uso; break;
            case 'v': if (tiene_v++ || entero_decimal(optarg, 1, &vecindad) || vecindad % 2 == 0) goto uso; break;
            case 'o': if (tiene_o++ || optarg[0] == '\0') goto uso; salida = optarg; break;
            case 'd': if (tiene_d++) goto uso; debug = 1; break;
            default: goto uso;
        }
    }
    // Si falta una flag obligatoria, sobran argumentos o no puede leerse la entrada, detiene la ejecución.
    if (!tiene_i || !tiene_r || !tiene_t || optind != argc || access(entrada, R_OK) != 0) { fprintf(stderr, "Argumentos o archivo de entrada inválidos.\n"); return 2; }
    // Si no se puede crear el primer canal de comunicación, no inicia el pipeline.
    if (pipe(pipefd) != 0) { perror("pipe lab2"); return 1; }
    pid_t hijo = fork();
    // Si la creación del primer hijo falla, cierra ambos extremos y termina con error.
    if (hijo < 0) { perror("fork cargaDatos"); close(pipefd[0]); close(pipefd[1]); return 1; }
    // Si este proceso es el hijo, conecta la lectura de la pipe y reemplaza su programa por cargaDatos.
    if (hijo == 0) {
        char radio_s[32], umbral_s[32], vecindad_s[32], debug_s[2];
        snprintf(radio_s, sizeof radio_s, "%d", radio); snprintf(umbral_s, sizeof umbral_s, "%d", umbral); snprintf(vecindad_s, sizeof vecindad_s, "%d", vecindad); snprintf(debug_s, sizeof debug_s, "%d", debug);
        close(pipefd[1]);
        // Si no puede convertir la pipe en stdin, el sucesor no tendría su configuración inicial.
        if (dup2(pipefd[0], STDIN_FILENO) < 0) { perror("dup2 cargaDatos"); _exit(1); }
        close(pipefd[0]);
        char *args[] = { "./cargaDatos", radio_s, umbral_s, vecindad_s, (char *)salida, debug_s, NULL };
        execv(args[0], args); perror("execv cargaDatos"); _exit(1);
    }
    close(pipefd[0]);
    size_t largo = strlen(entrada);
    uint32_t longitud = (uint32_t)largo;
    int error = largo == 0U || largo > UINT32_MAX || write_full(pipefd[1], &longitud, sizeof longitud) || write_full(pipefd[1], entrada, largo);
    close(pipefd[1]);
    // Si no puede esperar al nodo inicial, no puede confirmar el resultado del pipeline.
    if (waitpid(hijo, &estado, 0) < 0) { perror("waitpid cargaDatos"); return 1; }
    // Si falló la escritura inicial o el hijo, devuelve error; si no, éxito.
    return error || estado_hijo(estado) ? 1 : 0;
uso:
    fprintf(stderr, "Uso: ./lab2 -i archivo -r radio -t umbral [-v impar] [-o salida.csv] [-d]\n");
    return 2;
}
