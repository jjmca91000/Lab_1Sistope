#ifndef FPREPROCESAMIENTO_H
#define FPREPROCESAMIENTO_H

#include "comunicacion.h"

// Entradas: imagen original válida.
// Salidas: imagen abierta o imagen sin píxeles ante error.
// Descripción: Aplica erosión seguida de dilatación con una cruz 3x3.
Imagen apertura_morfologica(const Imagen *original);

#endif
