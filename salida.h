#ifndef SALIDA_H
#define SALIDA_H

#include <stdio.h>
#include "memoria.h"

void escribir_estado(FILE *fichero, int instante, const Memoria *mem);

void dibujar_memoria(const Memoria *mem);

#endif
