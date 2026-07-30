#include "fpreprocesamiento.h"

#include <stdlib.h>

// Entradas: imagen y coordenadas.
// Salidas: valor del píxel o cero fuera de límites.
// Descripción: Trata el borde de la imagen como fondo negro.
static unsigned char pixel(const Imagen *imagen, int32_t x, int32_t y) {
    if (x < 0 || y < 0 || x >= imagen->ancho || y >= imagen->alto) return 0U;
    return imagen->pixeles[(size_t)y * (size_t)imagen->ancho + (size_t)x];
}

// Entradas: imagen original.
// Salidas: imagen abierta o vacía ante falta de memoria.
// Descripción: Implementa apertura mediante erosión y dilatación en cruz.
Imagen apertura_morfologica(const Imagen *original) {
    Imagen salida = {0};
    unsigned char *erosion;
    size_t cantidad;
    if (original == NULL || original->pixeles == NULL || cantidad_pixeles(original->ancho, original->alto, &cantidad)) return salida;
    erosion = calloc(cantidad, 1U);
    salida.pixeles = calloc(cantidad, 1U);
    if (erosion == NULL || salida.pixeles == NULL) { free(erosion); liberar_imagen(&salida); return (Imagen){0}; }
    salida.ancho = original->ancho; salida.alto = original->alto; salida.cantidad = (uint64_t)cantidad;
    for (int32_t y = 0; y < original->alto; ++y) for (int32_t x = 0; x < original->ancho; ++x) {
        size_t i = (size_t)y * (size_t)original->ancho + (size_t)x;
        erosion[i] = (unsigned char)(pixel(original, x, y) && pixel(original, x - 1, y) && pixel(original, x + 1, y) && pixel(original, x, y - 1) && pixel(original, x, y + 1));
    }
    Imagen temporal = *original; temporal.pixeles = erosion;
    for (int32_t y = 0; y < original->alto; ++y) for (int32_t x = 0; x < original->ancho; ++x) {
        size_t i = (size_t)y * (size_t)original->ancho + (size_t)x;
        salida.pixeles[i] = (unsigned char)(pixel(&temporal, x, y) || pixel(&temporal, x - 1, y) || pixel(&temporal, x + 1, y) || pixel(&temporal, x, y - 1) || pixel(&temporal, x, y + 1));
    }
    free(erosion);
    return salida;
}
