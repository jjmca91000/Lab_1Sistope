# Ejemplos verificados

Los dos conjuntos fueron generados con `Herramientas_De_Apoyo/GenerarDatos.py`, ejecutados con el pipeline compilado y revisados mediante `Visualizer.py` sobre la imagen preprocesada. Los CSV son la salida real de esas ejecuciones.

| Entrada | Comando | Resultado |
|---|---|---|
| `circulos_r30.bin` | `./lab2 -i ejemplos/circulos_r30.bin -r 30 -t 300 -v 7 -o ejemplos/reporte_r30_t300.csv` | Dos centros en `reporte_r30_t300.csv`; sin debug. |
| `circulos_r45.bin` | `./lab2 -i ejemplos/circulos_r45.bin -r 45 -t 400 -v 9 -d -o ejemplos/reporte_r45_t400.csv` | Un centro con esos parámetros; debug generado y preprocesada revisada con Visualizer. |

Los radios usados coinciden con los círculos base generados. No se presentan combinaciones de radio/umbral no verificadas como ejemplos de referencia.
