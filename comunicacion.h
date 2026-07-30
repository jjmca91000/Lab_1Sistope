#ifndef COMUNICACION_H
#define COMUNICACION_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    int32_t ancho;
    int32_t alto;
    uint64_t cantidad;
    unsigned char *pixeles;
} Imagen;

// Entradas: fd, buffer y cantidad de bytes requerida.
// Salidas: 0 si se transfiere todo; -1 ante error o EOF prematuro.
// Descripción: Lee exactamente los bytes solicitados, reintentando interrupciones.
int read_full(int fd, void *buffer, size_t bytes);
// Entradas: fd, buffer y cantidad de bytes requerida.
// Salidas: 0 si se transfiere todo; -1 ante error.
// Descripción: Escribe exactamente los bytes solicitados, reintentando interrupciones.
int write_full(int fd, const void *buffer, size_t bytes);
// Entradas: ancho, alto y puntero de salida.
// Salidas: 0 si el producto es seguro; -1 si las dimensiones son inválidas.
// Descripción: Valida dimensiones positivas y calcula cantidad de píxeles sin desborde.
int cantidad_pixeles(int32_t ancho, int32_t alto, size_t *cantidad);
// Entradas: fd e imagen válida.
// Salidas: 0 ante éxito; -1 ante error de protocolo o I/O.
// Descripción: Envía la trama de imagen por una pipe.
int enviar_imagen(int fd, const Imagen *imagen);
// Entradas: fd e imagen de salida.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Recibe una trama, valida dimensiones y reserva sus píxeles.
int recibir_imagen(int fd, Imagen *imagen);
// Entradas: estructura de imagen.
// Salidas: ninguna.
// Descripción: Libera los píxeles y reinicia la estructura.
void liberar_imagen(Imagen *imagen);
// Entradas: fd, dimensiones y acumulador.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Envía una trama de acumulador de enteros de 32 bits.
int enviar_acumulador(int fd, int32_t ancho, int32_t alto, const int32_t *acumulador);
// Entradas: fd, punteros de dimensiones y acumulador de salida.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Recibe y reserva una trama de acumulador.
int recibir_acumulador(int fd, int32_t *ancho, int32_t *alto, int32_t **acumulador);

#endif
