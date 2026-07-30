#ifndef FCARGADATOS_H
#define FCARGADATOS_H

#include "comunicacion.h"

// Entradas: ruta de archivo e imagen de salida.
// Salidas: 0 ante éxito; -1 ante formato o I/O inválido.
// Descripción: Carga y valida el formato binario exigido por el laboratorio.
int cargar_archivo_binario(const char *ruta, Imagen *imagen);

#endif
