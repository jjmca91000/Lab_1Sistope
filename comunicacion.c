#include "comunicacion.h"

#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <unistd.h>

// Entradas: fd, buffer y bytes solicitados.
// Salidas: 0 si se leen todos; -1 si falla la lectura.
// Descripción: Completa una lectura aunque el kernel entregue fragmentos.
int read_full(int fd, void *buffer, size_t bytes) {
    unsigned char *actual = buffer;
    while (bytes > 0U) {
        ssize_t leidos = read(fd, actual, bytes);
        if (leidos == 0) return -1;
        if (leidos < 0) { if (errno == EINTR) continue; return -1; }
        actual += (size_t)leidos;
        bytes -= (size_t)leidos;
    }
    return 0;
}

// Entradas: fd, buffer y bytes solicitados.
// Salidas: 0 si se escriben todos; -1 si falla la escritura.
// Descripción: Completa una escritura aunque la pipe acepte fragmentos.
int write_full(int fd, const void *buffer, size_t bytes) {
    const unsigned char *actual = buffer;
    while (bytes > 0U) {
        ssize_t escritos = write(fd, actual, bytes);
        if (escritos == 0) return -1;
        if (escritos < 0) { if (errno == EINTR) continue; return -1; }
        actual += (size_t)escritos;
        bytes -= (size_t)escritos;
    }
    return 0;
}

// Entradas: ancho, alto y salida.
// Salidas: 0 si el producto es válido; -1 en caso contrario.
// Descripción: Evita desbordes al convertir dimensiones a size_t.
int cantidad_pixeles(int32_t ancho, int32_t alto, size_t *cantidad) {
    if (ancho <= 0 || alto <= 0 || cantidad == NULL) return -1;
    size_t w = (size_t)ancho, h = (size_t)alto;
    if (w > SIZE_MAX / h) return -1;
    *cantidad = w * h;
    return 0;
}

// Entradas: fd e imagen.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Serializa cabecera y píxeles en el orden acordado.
int enviar_imagen(int fd, const Imagen *imagen) {
    size_t cantidad;
    if (imagen == NULL || imagen->pixeles == NULL || cantidad_pixeles(imagen->ancho, imagen->alto, &cantidad) != 0 || imagen->cantidad != cantidad) return -1;
    return write_full(fd, &imagen->ancho, sizeof imagen->ancho) || write_full(fd, &imagen->alto, sizeof imagen->alto) || write_full(fd, &imagen->cantidad, sizeof imagen->cantidad) || write_full(fd, imagen->pixeles, cantidad) ? -1 : 0;
}

// Entradas: fd e imagen de salida.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Recibe una imagen y verifica coherencia de su cabecera.
int recibir_imagen(int fd, Imagen *imagen) {
    size_t cantidad;
    if (imagen == NULL) return -1;
    *imagen = (Imagen){0};
    if (read_full(fd, &imagen->ancho, sizeof imagen->ancho) || read_full(fd, &imagen->alto, sizeof imagen->alto) || read_full(fd, &imagen->cantidad, sizeof imagen->cantidad) || cantidad_pixeles(imagen->ancho, imagen->alto, &cantidad) || imagen->cantidad != cantidad) return -1;
    imagen->pixeles = malloc(cantidad);
    if (imagen->pixeles == NULL || read_full(fd, imagen->pixeles, cantidad)) { liberar_imagen(imagen); return -1; }
    return 0;
}

// Entradas: imagen.
// Salidas: ninguna.
// Descripción: Libera los recursos asociados a una trama recibida.
void liberar_imagen(Imagen *imagen) { if (imagen != NULL) { free(imagen->pixeles); *imagen = (Imagen){0}; } }

// Entradas: fd, dimensiones y acumulador.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Envía un acumulador validando el tamaño de sus elementos.
int enviar_acumulador(int fd, int32_t ancho, int32_t alto, const int32_t *acumulador) {
    size_t cantidad;
    uint64_t enviada;
    if (acumulador == NULL || cantidad_pixeles(ancho, alto, &cantidad) || cantidad > SIZE_MAX / sizeof *acumulador) return -1;
    enviada = (uint64_t)cantidad;
    return write_full(fd, &ancho, sizeof ancho) || write_full(fd, &alto, sizeof alto) || write_full(fd, &enviada, sizeof enviada) || write_full(fd, acumulador, cantidad * sizeof *acumulador) ? -1 : 0;
}

// Entradas: fd y salidas de cabecera/acumulador.
// Salidas: 0 ante éxito; -1 ante error.
// Descripción: Recibe un acumulador con protección de desbordes.
int recibir_acumulador(int fd, int32_t *ancho, int32_t *alto, int32_t **acumulador) {
    uint64_t enviada;
    size_t cantidad;
    if (ancho == NULL || alto == NULL || acumulador == NULL) return -1;
    *acumulador = NULL;
    if (read_full(fd, ancho, sizeof *ancho) || read_full(fd, alto, sizeof *alto) || read_full(fd, &enviada, sizeof enviada) || cantidad_pixeles(*ancho, *alto, &cantidad) || enviada != cantidad || cantidad > SIZE_MAX / sizeof **acumulador) return -1;
    *acumulador = malloc(cantidad * sizeof **acumulador);
    if (*acumulador == NULL || read_full(fd, *acumulador, cantidad * sizeof **acumulador)) { free(*acumulador); *acumulador = NULL; return -1; }
    return 0;
}
