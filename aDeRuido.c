#include "comunicacion.h"
#include "faDeRuido.h"

#include <stdio.h>
#include <unistd.h>

// Entradas: ninguna.
// Salidas: código de salida del nodo debug.
// Descripción: Recibe ambas imágenes y genera los dos binarios de depuración.
int main(void) {
    Imagen original = {0}, procesada = {0}, ruido = {0};
    // Si no llegan ambas imágenes completas, no genera archivos debug inconsistentes.
    if (recibir_imagen(STDIN_FILENO, &original) || recibir_imagen(STDIN_FILENO, &procesada)) {
            fprintf(stderr, "Trama debug inválida.\n");
            liberar_imagen(&original);
            liberar_imagen(&procesada);
            return 1; }

    ruido = calcular_ruido(&original, &procesada);
    // Si el cálculo o cualquiera de las dos escrituras falla, libera recursos e informa error.
    if (ruido.pixeles == NULL || escribir_binario("preprocesada.bin", &procesada) || escribir_binario("ruido.bin", &ruido)) {
        fprintf(stderr, "No se pudieron escribir archivos debug.\n");
        liberar_imagen(&original); liberar_imagen(&procesada);
        liberar_imagen(&ruido);
        return 1; }
    liberar_imagen(&original);
    liberar_imagen(&procesada);
    liberar_imagen(&ruido);
    return 0;
}
