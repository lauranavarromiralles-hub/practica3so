#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "memoria.h"

typedef enum {
    PEOR_HUECO = 1,
    MEJOR_HUECO = 2
} Algoritmo;

Particion *buscar_peor_hueco(const Memoria *mem, int tamano);

Particion *buscar_mejor_hueco(const Memoria *mem, int tamano);

Particion *buscar_hueco(const Memoria *mem, int tamano, Algoritmo algoritmo);

const char *nombre_algoritmo(Algoritmo algoritmo);

#endif
