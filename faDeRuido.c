#include "faDeRuido.h"

#include <stdio.h>
#include <stdlib.h>

// Entradas: dos imágenes compatibles.
// Salidas: diferencia binaria o imagen vacía.
// Descripción: Obtiene los píxeles eliminados durante la apertura.
Imagen calcular_ruido(const Imagen *original, const Imagen *preprocesada) {
    Imagen ruido = {0};
    if (original == NULL || preprocesada == NULL || original->ancho != preprocesada->ancho || original->alto != preprocesada->alto || original->cantidad != preprocesada->cantidad) return ruido;
    ruido = *original; ruido.pixeles = malloc((size_t)ruido.cantidad);
    if (ruido.pixeles == NULL) return (Imagen){0};
    for (size_t i = 0; i < (size_t)ruido.cantidad; ++i) ruido.pixeles[i] = (unsigned char)(original->pixeles[i] && !preprocesada->pixeles[i]);
    return ruido;
}

// Entradas: ruta e imagen.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Exporta una imagen en el formato compatible con Visualizer.py.
int escribir_binario(const char *ruta, const Imagen *imagen) {
    FILE *archivo;
    if (ruta == NULL || imagen == NULL || imagen->pixeles == NULL) return -1;
    archivo = fopen(ruta, "wb");
    if (archivo == NULL) return -1;
    if (fwrite(&imagen->ancho, sizeof imagen->ancho, 1U, archivo) != 1U || fwrite(&imagen->alto, sizeof imagen->alto, 1U, archivo) != 1U || fwrite(imagen->pixeles, 1U, (size_t)imagen->cantidad, archivo) != (size_t)imagen->cantidad) { fclose(archivo); return -1; }
    return fclose(archivo) == 0 ? 0 : -1;
}
