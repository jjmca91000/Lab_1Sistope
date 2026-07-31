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
    // Si el acumulador, la vecindad o el tamaño de salida son inválidos, no aplica NMS.
    if (acumulador == NULL || vecindad < 1 || (vecindad % 2) == 0 || cantidad_pixeles(ancho, alto, &cantidad) || cantidad > SIZE_MAX / sizeof *salida) return NULL;
    salida = malloc(cantidad * sizeof *salida);
    // Si la copia para la supresión no pudo reservarse, informa falta de memoria.
    if (salida == NULL) return NULL;
    mitad = vecindad / 2;
    // Para cada celda, compara su voto con todos los vecinos de la ventana solicitada.
    for (int32_t y = 0; y < alto; ++y) for (int32_t x = 0; x < ancho; ++x) {
        int32_t valor = acumulador[(size_t)y * (size_t)ancho + (size_t)x];
        int mayor = 0;
        // Si el límite vertical cruza el borde, usa el borde más cercano; si no, conserva la ventana completa.
        int32_t y0 = y - mitad < 0 ? 0 : y - mitad, y1 = y + mitad >= alto ? alto - 1 : y + mitad;
        // Si el límite horizontal cruza el borde, usa el borde más cercano; si no, conserva la ventana completa.
        int32_t x0 = x - mitad < 0 ? 0 : x - mitad, x1 = x + mitad >= ancho ? ancho - 1 : x + mitad;
        // Para cada vecino de la ventana, detiene la búsqueda cuando aparece un voto estrictamente mayor.
        for (int32_t yy = y0; yy <= y1 && !mayor; ++yy) for (int32_t xx = x0; xx <= x1; ++xx) if (acumulador[(size_t)yy * (size_t)ancho + (size_t)xx] > valor) { mayor = 1; break; }
        // Si existe un vecino mayor anula la celda; si no, conserva su voto y posibles empates.
        salida[(size_t)y * (size_t)ancho + (size_t)x] = mayor ? 0 : valor;
    }
    return salida;
}

// Entradas: ruta, acumulador NMS, dimensiones y umbral.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Escribe sólo máximos con votos reales que cumplen el umbral.
int escribir_reporte(const char *ruta, const int32_t *acumulador, int32_t ancho, int32_t alto, int umbral) {
    FILE *archivo;
    // Si falta la ruta o el acumulador, no puede construirse el reporte.
    if (ruta == NULL || acumulador == NULL) return -1;
    archivo = fopen(ruta, "w");
    // Si el archivo de salida no puede abrirse, informa el error al nodo padre.
    if (archivo == NULL) return -1;
    // Si no se puede escribir la cabecera exacta requerida, abandona el reporte.
    if (fprintf(archivo, "X,Y\n") < 0) goto error;
    // Para cada coordenada del acumulador NMS, evalúa si representa un centro exportable.
    for (int32_t y = 0; y < alto; ++y) for (int32_t x = 0; x < ancho; ++x) {
        int32_t votos = acumulador[(size_t)y * (size_t)ancho + (size_t)x];
        // Si hay votos reales que alcanzan el umbral, escribe una línea de coordenadas o maneja el fallo.
        if (votos > 0 && votos >= umbral && fprintf(archivo, "%d,%d\n", x, y) < 0) goto error;
    }
    // Si el cierre fue correcto confirma éxito; si detecta error pendiente, informa fallo.
    return fclose(archivo) == 0 ? 0 : -1;
error:
    fclose(archivo);
    return -1;
}
