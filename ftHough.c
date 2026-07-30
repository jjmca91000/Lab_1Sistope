#include "ftHough.h"

#include <limits.h>
#include <math.h>
#include <stdlib.h>

// Entradas: imagen y radio.
// Salidas: acumulador o NULL ante fallo.
// Descripción: Aplica la fórmula de Hough para k=0..719 sin duplicar 2π.
int32_t *transformada_hough(const Imagen *imagen, int radio) {
    size_t cantidad;
    int32_t *acumulador;
    const double pi = 3.14159265358979323846;
    if (imagen == NULL || imagen->pixeles == NULL || radio <= 0 || cantidad_pixeles(imagen->ancho, imagen->alto, &cantidad) || cantidad > SIZE_MAX / sizeof *acumulador) return NULL;
    acumulador = calloc(cantidad, sizeof *acumulador);
    if (acumulador == NULL) return NULL;
    for (int32_t y = 0; y < imagen->alto; ++y) for (int32_t x = 0; x < imagen->ancho; ++x) {
        if (imagen->pixeles[(size_t)y * (size_t)imagen->ancho + (size_t)x] == 0U) continue;
        for (int k = 0; k < 720; ++k) {
            double theta = (2.0 * pi * (double)k) / 720.0;
            int32_t a = (int32_t)lround((double)x - (double)radio * cos(theta));
            int32_t b = (int32_t)lround((double)y - (double)radio * sin(theta));
            if (a >= 0 && a < imagen->ancho && b >= 0 && b < imagen->alto) {
                int32_t *voto = &acumulador[(size_t)b * (size_t)imagen->ancho + (size_t)a];
                if (*voto == INT32_MAX) { free(acumulador); return NULL; }
                ++*voto;
            }
        }
    }
    return acumulador;
}
