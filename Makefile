.PHONY: all clean

all: lab2 cargaDatos preprocesamiento aDeRuido tHough resultados

lab2: lab2.o comunicacion.o
	gcc $^ -o $@ -lm

cargaDatos: cargaDatos.o fcargaDatos.o comunicacion.o
	gcc $^ -o $@ -lm

preprocesamiento: preprocesamiento.o fpreprocesamiento.o comunicacion.o
	gcc $^ -o $@ -lm

aDeRuido: aDeRuido.o faDeRuido.o comunicacion.o
	gcc $^ -o $@ -lm

tHough: tHough.o ftHough.o comunicacion.o
	gcc $^ -o $@ -lm

resultados: resultados.o fresultados.o comunicacion.o
	gcc $^ -o $@ -lm

%.o: %.c
	gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wformat=2 -MMD -MP -c $< -o $@

clean:
	rm -f lab2 cargaDatos preprocesamiento aDeRuido tHough resultados *.o *.d

-include *.d
