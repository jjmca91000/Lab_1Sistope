#include "fcargaDatos.h"

#include <stdio.h>
#include <stdlib.h>

// Entradas: ruta e imagen de salida.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Lee cabecera, píxeles binarios y exige EOF inmediato posterior.
int cargar_archivo_binario(const char *ruta, Imagen *imagen) {
    FILE *archivo;
    size_t cantidad;
    int extra;
    // Si falta la ruta o la estructura de destino, no puede iniciarse la carga.
    if (ruta == NULL || imagen == NULL) return -1;
    *imagen = (Imagen){0};
    archivo = fopen(ruta, "rb");
    // Si el archivo no puede abrirse para lectura binaria, informa el fallo.
    if (archivo == NULL) return -1;
    // Si la cabecera no está completa o sus dimensiones son inválidas, pasa a limpiar recursos.
    if (fread(&imagen->ancho, sizeof imagen->ancho, 1U, archivo) != 1U || fread(&imagen->alto, sizeof imagen->alto, 1U, archivo) != 1U || cantidad_pixeles(imagen->ancho, imagen->alto, &cantidad)) goto error;
    imagen->cantidad = (uint64_t)cantidad;
    imagen->pixeles = malloc(cantidad);
    // Si no hay memoria o faltan píxeles, rechaza la imagen como truncada.
    if (imagen->pixeles == NULL || fread(imagen->pixeles, 1U, cantidad, archivo) != cantidad) goto error;
    extra = fgetc(archivo);
    // Si quedan bytes después de los píxeles esperados, el formato no es exacto.
    if (extra != EOF) goto error;
    // Para cada píxel cargado, comprueba que represente sólo fondo o borde binario.
    for (size_t i = 0; i < cantidad; ++i) if (imagen->pixeles[i] != 0U && imagen->pixeles[i] != 1U) goto error;
    // Si el cierre detecta un error de lectura pendiente, libera la imagen inválida.
    if (fclose(archivo) != 0) { liberar_imagen(imagen); return -1; }
    return 0;
error:
    fclose(archivo);
    liberar_imagen(imagen);
    return -1;
}
