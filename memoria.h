#ifndef MEMORIA_H
#define MEMORIA_H

#include "proceso.h"

typedef struct Particion {
    int inicio;
    int tamano;
    Proceso *proceso;
    struct Particion *siguiente;
} Particion;

typedef struct {
    Particion *primera;
} Memoria;

void iniciar_memoria(Memoria *mem);

void destruir_memoria(Memoria *mem);

void ocupar_hueco(Particion *hueco, Proceso *proceso);

void liberar_proceso(Memoria *mem, Proceso *proceso);

#endif
