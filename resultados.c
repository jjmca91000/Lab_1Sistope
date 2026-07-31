#include "comunicacion.h"
#include "fresultados.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Entradas: texto y mínimo permitido.
// Salidas: entero válido o -1 ante error.
// Descripción: Convierte sólo argumentos numéricos ya internos del pipeline.
static int convertir(const char *texto, int minimo, int *salida) {
    char *fin;
    long valor;
    errno = 0; valor = strtol(texto, &fin, 10);
    // Si queda texto, ocurre desborde o el valor cae fuera de rango, rechaza la conversión.
    if (texto[0] == '\0' || *fin != '\0' || errno == ERANGE || valor < minimo || valor > INT_MAX) return -1;
    *salida = (int)valor; return 0;
}

// Entradas: umbral, vecindad y ruta de salida.
// Salidas: código de salida del nodo final.
// Descripción: Ejecuta NMS y escribe el reporte CSV final.
int main(int argc, char **argv) {
    int umbral, vecindad;
    int32_t ancho, alto, *acumulador, *nms;
    // Si los parámetros o el acumulador no cumplen el protocolo, no produce un CSV parcial.
    if (argc != 4 || convertir(argv[1], 0, &umbral) || convertir(argv[2], 1, &vecindad) || vecindad % 2 == 0 || recibir_acumulador(STDIN_FILENO, &ancho, &alto, &acumulador)) { fprintf(stderr, "Entrada de resultados inválida.\n"); return 1; }
    nms = suprimir_no_maximos(acumulador, ancho, alto, vecindad); free(acumulador);
    // Si NMS falla o no se puede escribir la salida solicitada, libera la memoria e informa error.
    if (nms == NULL || escribir_reporte(argv[3], nms, ancho, alto, umbral)) { fprintf(stderr, "No se pudo generar reporte.\n"); free(nms); return 1; }
    free(nms); return 0;
}
