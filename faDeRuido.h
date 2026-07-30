#ifndef FADERUIDO_H
#define FADERUIDO_H

#include "comunicacion.h"

// Entradas: original y preprocesada compatibles.
// Salidas: imagen de ruido o vacía ante error.
// Descripción: Calcula original menos preprocesada por píxel.
Imagen calcular_ruido(const Imagen *original, const Imagen *preprocesada);
// Entradas: ruta e imagen válida.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Escribe el binario con cabecera de dos enteros de 4 bytes.
int escribir_binario(const char *ruta, const Imagen *imagen);

#endif
