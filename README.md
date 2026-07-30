# Laboratorio 2 — Pipeline de detección de círculos

Este repositorio conserva `lab1.c` y `funciones.c/.h` como referencia de la solución del Laboratorio 1. La implementación activa es el Laboratorio 2: un pipeline de procesos independientes compilado por el `Makefile`.

## Compilación y ejecución

```bash
make
./lab2 -i entrada.bin -r 60 -t 70 -v 7 -o reporte.csv
```

Flags: `-i` (entrada), `-r` (radio positivo) y `-t` (umbral no negativo) son obligatorias. `-v` es impar y mayor o igual a 1 (default `7`); `-o` tiene default `reporte.csv`; `-d` no recibe argumento y activa el nodo `aDeRuido`, que crea `preprocesada.bin` y `ruido.bin`.

Las restricciones de formato numérico aplican sólo a `-r`, `-t` y `-v`; las rutas pueden incluir espacios o signos válidos. Se exporta un centro sólo si conserva NMS, tiene votos mayores que cero y cumple `votos >= umbral`; así `-t 0` no exporta celdas vacías.

## Pipeline

`lab2 → cargaDatos → preprocesamiento → tHough → resultados`; con `-d`, `preprocesamiento` además crea `aDeRuido`. Cada enlace usa `pipe`, `fork`, `dup2` y `execv`. La primera pipe transmite `uint32_t` de longitud de ruta seguido por sus bytes; las demás transmiten dimensiones, cantidad y datos binarios con I/O completo.

La Transformada de Hough usa 720 direcciones únicas, `k=0..719` y `theta=2πk/720`. El enunciado muestra tanto 0 como 2π, que son la misma dirección; se evita por ello duplicar un voto. NMS conserva empates y anula una celda sólo cuando existe un vecino estrictamente mayor.

## Formatos y verificación

Los `.bin` contienen ancho y alto de 4 bytes, seguidos por `ancho × alto` bytes 0/1. El CSV contiene exactamente `X,Y` y luego coordenadas `x,y`.

No se modificaron los scripts de `Herramientas_De_Apoyo/`. Use `Visualizer.py` para convertir binarios a PNG y `VerificacionVisual.py` para superponer el CSV sobre una imagen. La carpeta `ejemplos/` contiene ejecuciones reales verificadas con radios y umbrales distintos; su README documenta los comandos, resultados y revisión realizada.

Para entrega, compile desde un directorio limpio, verifique los ejecutables y empaquete la carpeta como `RUTESTUDIANTE1_RUTESTUDIANTE2.zip`, excluyendo objetos y binarios generados.
