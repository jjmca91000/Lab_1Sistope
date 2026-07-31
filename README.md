# Laboratorio 2 — Pipeline de detección de círculos

Implementación en C de detección de círculos mediante apertura morfológica, Transformada de Hough y supresión de no máximos. El programa se ejecuta en Linux como un pipeline de procesos comunicados por pipes.

## Compilación

```bash
make
```

El comando genera los ejecutables `lab2`, `cargaDatos`, `preprocesamiento`, `aDeRuido`, `tHough` y `resultados`.

Para eliminar los archivos de compilación:

```bash
make clean
```

## Ejecución

```bash
./lab2 -i entrada.bin -r 60 -t 70 [-v 7] [-o reporte.csv] [-d]
```

| Flag | Descripción |
|---|---|
| `-i ruta` | Archivo binario de entrada. Obligatoria. |
| `-r radio` | Radio entero positivo de los círculos buscados. Obligatoria. |
| `-t umbral` | Umbral entero no negativo de votos. Obligatoria. |
| `-v vecindad` | Tamaño impar y mayor o igual a 1 para NMS. Default: `7`. |
| `-o ruta` | Archivo CSV de salida. Default: `reporte.csv`. |
| `-d` | No recibe argumento. Genera `preprocesada.bin` y `ruido.bin`. |

Los valores numéricos rechazan signos, espacios, decimales, texto extra y desbordamientos. Las rutas pueden contener espacios y otros caracteres válidos del sistema de archivos.

Ejemplo real incluido en el repositorio:

```bash
./lab2 -i ejemplos/circulos_r30.bin -r 30 -t 300 -v 7
```

Esta ejecución genera el `reporte.csv` de la raíz:

```csv
X,Y
146,105
109,142
```

## Pipeline

```text
lab2 → cargaDatos → preprocesamiento → tHough → resultados
                              └────→ aDeRuido  (sólo con -d)
```

Cada nodo crea su sucesor con `fork()` y `execv()`, comunica datos por `pipe()` y redirige la entrada mediante `dup2()`.

- `lab2` valida las flags con `getopt()` y transmite la ruta inicial.
- `cargaDatos` valida y carga el binario.
- `preprocesamiento` aplica erosión y dilatación usando el elemento cruz 3×3.
- `tHough` acumula votos para el radio solicitado.
- `resultados` ejecuta NMS y crea el CSV.
- `aDeRuido`, activado sólo por `-d`, calcula el ruido eliminado y exporta los binarios de debug.

Las lecturas y escrituras de pipes usan funciones que completan transferencias parciales. Los mensajes de error van a `stderr` y los errores de los hijos se propagan mediante `waitpid()`.

## Formatos y decisiones técnicas

El archivo de entrada y los archivos debug usan este formato compatible con las herramientas entregadas:

1. Ancho: entero de 4 bytes.
2. Alto: entero de 4 bytes.
3. Datos: exactamente `ancho × alto` bytes, cada uno con valor `0` o `1`.

El programa valida cabecera, dimensiones positivas, cantidad exacta de píxeles, datos binarios y ausencia de bytes adicionales.

El CSV tiene exactamente la cabecera `X,Y` y una coordenada `x,y` por línea. Una posición se exporta cuando conserva NMS, tiene más de cero votos y satisface `votos >= umbral`; por esto `-t 0` no informa celdas sin votos.

Hough usa 720 direcciones únicas: `k = 0..719`, con `theta = 2πk/720`. El enunciado muestra tanto `0` como `2π`; como representan la misma dirección, no se duplica ese voto. NMS conserva máximos empatados y pone una celda en cero sólo si existe un vecino estrictamente mayor.

## Herramientas y ejemplos

La carpeta `Herramientas_De_Apoyo/` se conserva sin modificaciones:

- `Visualizer.py`: convierte un `.bin` en PNG.
- `GenerarDatos.py`: crea imágenes binarias de prueba.
- `VerificacionVisual.py`: superpone centros del CSV en una imagen.

`ejemplos/README.md` describe dos ejecuciones reales y verificadas, con radios, umbrales y vecindades distintos. Las entradas y los CSV asociados están incluidos en esa carpeta.

## Checklist de entrega

1. En un directorio limpio, ejecutar `make clean` y luego `make`.
2. Ejecutar un ejemplo con y sin `-d`; verificar `reporte.csv`, `preprocesada.bin` y `ruido.bin` con las herramientas oficiales.
3. Confirmar que el ZIP contiene fuentes, headers, Makefile, README, `Herramientas_De_Apoyo/`, `ejemplos/` y el `reporte.csv` de ejemplo.
4. Excluir ejecutables, objetos, dependencias y archivos temporales.
5. Nombrar carpeta y ZIP como `RUTESTUDIANTE1_RUTESTUDIANTE2` y `RUTESTUDIANTE1_RUTESTUDIANTE2.zip`.
6. Descomprimir el ZIP en un directorio limpio, compilar y ejecutar `./lab2` antes de subirlo. Sólo un integrante debe realizar la entrega.
