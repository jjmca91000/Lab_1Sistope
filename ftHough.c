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
    // Si la imagen, radio o tamaño del acumulador no son válidos, no inicia la votación.
    if (imagen == NULL || imagen->pixeles == NULL || radio <= 0 || cantidad_pixeles(imagen->ancho, imagen->alto, &cantidad) || cantidad > SIZE_MAX / sizeof *acumulador) return NULL;
    acumulador = calloc(cantidad, sizeof *acumulador);
    // Si no existe memoria para los votos, devuelve un fallo controlado.
    if (acumulador == NULL) return NULL;
    // Para cada píxel de la imagen, revisa si puede aportar votos a posibles centros.
    for (int32_t y = 0; y < imagen->alto; ++y) for (int32_t x = 0; x < imagen->ancho; ++x) {
        // Si el píxel corresponde al fondo, no participa en la Transformada de Hough.
        if (imagen->pixeles[(size_t)y * (size_t)imagen->ancho + (size_t)x] == 0U) continue;
        // Para cada una de las 720 direcciones únicas, calcula el centro que recibe un voto.
        for (int k = 0; k < 720; ++k) {
            double theta = (2.0 * pi * (double)k) / 720.0;
            int32_t a = (int32_t)lround((double)x - (double)radio * cos(theta));
            int32_t b = (int32_t)lround((double)y - (double)radio * sin(theta));
            // Si el centro calculado queda dentro de la imagen, incrementa su celda acumuladora.
            if (a >= 0 && a < imagen->ancho && b >= 0 && b < imagen->alto) {
                int32_t *voto = &acumulador[(size_t)b * (size_t)imagen->ancho + (size_t)a];
                // Si el contador alcanzó el límite del tipo, evita un desborde de votos.
                if (*voto == INT32_MAX) { free(acumulador); return NULL; }
                ++*voto;
            }
        }
    }
    return acumulador;
}
