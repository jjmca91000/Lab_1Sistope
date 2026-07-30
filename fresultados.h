#ifndef FRESULTADOS_H
#define FRESULTADOS_H

#include <stdint.h>

// Entradas: acumulador, dimensiones y vecindad impar.
// Salidas: acumulador NMS reservado o NULL ante error.
// Descripción: Conserva sólo máximos sin vecinos estrictamente mayores.
int32_t *suprimir_no_maximos(const int32_t *acumulador, int32_t ancho, int32_t alto, int vecindad);
// Entradas: ruta, acumulador NMS, dimensiones y umbral.
// Salidas: 0 ante éxito; -1 ante error de archivo.
// Descripción: Genera el CSV con cabecera exacta X,Y.
int escribir_reporte(const char *ruta, const int32_t *acumulador, int32_t ancho, int32_t alto, int umbral);

#endif
