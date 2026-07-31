#include "faDeRuido.h"

#include <stdio.h>
#include <stdlib.h>

// Entradas: dos imágenes compatibles.
// Salidas: diferencia binaria o imagen vacía.
// Descripción: Obtiene los píxeles eliminados durante la apertura.
Imagen calcular_ruido(const Imagen *original, const Imagen *preprocesada) {
    Imagen ruido = {0};
    // Si las imágenes no existen o no representan la misma geometría, no calcula la diferencia.
    if (original == NULL || preprocesada == NULL || original->ancho != preprocesada->ancho || original->alto != preprocesada->alto || original->cantidad != preprocesada->cantidad) return ruido;
    ruido = *original; ruido.pixeles = malloc((size_t)ruido.cantidad);
    // Si no se puede reservar la imagen de ruido, devuelve una estructura vacía.
    if (ruido.pixeles == NULL) return (Imagen){0};
    // Para cada píxel, marca ruido únicamente cuando desapareció tras el preprocesamiento.
    for (size_t i = 0; i < (size_t)ruido.cantidad; ++i) ruido.pixeles[i] = (unsigned char)(original->pixeles[i] && !preprocesada->pixeles[i]);
    return ruido;
}

// Entradas: ruta e imagen.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Exporta una imagen en el formato compatible con Visualizer.py.
int escribir_binario(const char *ruta, const Imagen *imagen) {
    FILE *archivo;
    // Si falta la ruta o la imagen no contiene píxeles, no intenta escribir el binario.
    if (ruta == NULL || imagen == NULL || imagen->pixeles == NULL) return -1;
    archivo = fopen(ruta, "wb");
    // Si no puede crear el archivo de depuración, propaga el fallo al pipeline.
    if (archivo == NULL) return -1;
    // Si falla cualquier escritura de cabecera o píxeles, cierra el archivo e informa error.
    if (fwrite(&imagen->ancho, sizeof imagen->ancho, 1U, archivo) != 1U || fwrite(&imagen->alto, sizeof imagen->alto, 1U, archivo) != 1U || fwrite(imagen->pixeles, 1U, (size_t)imagen->cantidad, archivo) != (size_t)imagen->cantidad) {
        fclose(archivo); return -1; }
    // Si el cierre falla, informa error; de lo contrario confirma una escritura completa.
    return fclose(archivo) == 0 ? 0 : -1;
}
