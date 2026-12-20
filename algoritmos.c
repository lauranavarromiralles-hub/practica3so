#include <stddef.h>
#include "algoritmos.h"

Particion *buscar_peor_hueco(const Memoria *mem, int tamano)
{
    Particion *p;
    Particion *elegido = NULL;

    for (p = mem->primera; p != NULL; p = p->siguiente) {
        if (p->proceso == NULL && p->tamano >= tamano) {
            if (elegido == NULL || p->tamano > elegido->tamano)
                elegido = p;
        }
    }
    return elegido;
}

Particion *buscar_mejor_hueco(const Memoria *mem, int tamano)
{
    Particion *p;
    Particion *elegido = NULL;

    for (p = mem->primera; p != NULL; p = p->siguiente) {
        if (p->proceso == NULL && p->tamano >= tamano) {
            if (elegido == NULL || p->tamano < elegido->tamano)
                elegido = p;
        }
    }
    return elegido;
}

Particion *buscar_hueco(const Memoria *mem, int tamano, Algoritmo algoritmo)
{
    if (algoritmo == PEOR_HUECO)
        return buscar_peor_hueco(mem, tamano);
    return buscar_mejor_hueco(mem, tamano);
}

const char *nombre_algoritmo(Algoritmo algoritmo)
{
    if (algoritmo == PEOR_HUECO)
        return "peor hueco";
    return "mejor hueco";
}
