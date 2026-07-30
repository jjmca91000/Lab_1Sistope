#include "fresultados.h"
#include "comunicacion.h"

#include <stdio.h>
#include <stdlib.h>

// Entradas: acumulador, dimensiones y vecindad.
// Salidas: copia suprimida o NULL ante fallo.
// Descripción: Compara siempre contra la entrada inmutable para NMS correcto.
int32_t *suprimir_no_maximos(const int32_t *acumulador, int32_t ancho, int32_t alto, int vecindad) {
    size_t cantidad;
    int32_t *salida;
    int mitad;
    if (acumulador == NULL || vecindad < 1 || (vecindad % 2) == 0 || cantidad_pixeles(ancho, alto, &cantidad) || cantidad > SIZE_MAX / sizeof *salida) return NULL;
    salida = malloc(cantidad * sizeof *salida);
    if (salida == NULL) return NULL;
    mitad = vecindad / 2;
    for (int32_t y = 0; y < alto; ++y) for (int32_t x = 0; x < ancho; ++x) {
        int32_t valor = acumulador[(size_t)y * (size_t)ancho + (size_t)x];
        int mayor = 0;
        int32_t y0 = y - mitad < 0 ? 0 : y - mitad, y1 = y + mitad >= alto ? alto - 1 : y + mitad;
        int32_t x0 = x - mitad < 0 ? 0 : x - mitad, x1 = x + mitad >= ancho ? ancho - 1 : x + mitad;
        for (int32_t yy = y0; yy <= y1 && !mayor; ++yy) for (int32_t xx = x0; xx <= x1; ++xx) if (acumulador[(size_t)yy * (size_t)ancho + (size_t)xx] > valor) { mayor = 1; break; }
        salida[(size_t)y * (size_t)ancho + (size_t)x] = mayor ? 0 : valor;
    }
    return salida;
}

// Entradas: ruta, acumulador NMS, dimensiones y umbral.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Escribe sólo máximos con votos reales que cumplen el umbral.
int escribir_reporte(const char *ruta, const int32_t *acumulador, int32_t ancho, int32_t alto, int umbral) {
    FILE *archivo;
    if (ruta == NULL || acumulador == NULL) return -1;
    archivo = fopen(ruta, "w");
    if (archivo == NULL) return -1;
    if (fprintf(archivo, "X,Y\n") < 0) goto error;
    for (int32_t y = 0; y < alto; ++y) for (int32_t x = 0; x < ancho; ++x) {
        int32_t votos = acumulador[(size_t)y * (size_t)ancho + (size_t)x];
        if (votos > 0 && votos >= umbral && fprintf(archivo, "%d,%d\n", x, y) < 0) goto error;
    }
    return fclose(archivo) == 0 ? 0 : -1;
error:
    fclose(archivo);
    return -1;
}
