CC := gcc
CFLAGS := -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wformat=2 -MMD -MP
LDLIBS := -lm
TARGETS := lab2 cargaDatos preprocesamiento aDeRuido tHough resultados
COMMON_OBJ := comunicacion.o

.PHONY: all clean

all: $(TARGETS)

lab2: lab2.o $(COMMON_OBJ)
cargaDatos: cargaDatos.o fcargaDatos.o $(COMMON_OBJ)
preprocesamiento: preprocesamiento.o fpreprocesamiento.o $(COMMON_OBJ)
aDeRuido: aDeRuido.o faDeRuido.o $(COMMON_OBJ)
tHough: tHough.o ftHough.o $(COMMON_OBJ)
resultados: resultados.o fresultados.o $(COMMON_OBJ)

$(TARGETS):
	$(CC) $^ -o $@ $(LDLIBS)

clean:
	rm -f $(TARGETS) *.o *.d

-include *.d
