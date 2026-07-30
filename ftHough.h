#ifndef FTHOUGH_H
#define FTHOUGH_H

#include "comunicacion.h"

// Entradas: imagen preprocesada y radio positivo.
// Salidas: acumulador reservado o NULL ante error.
// Descripción: Vota 720 direcciones únicas para posibles centros circulares.
int32_t *transformada_hough(const Imagen *imagen, int radio);

#endif
