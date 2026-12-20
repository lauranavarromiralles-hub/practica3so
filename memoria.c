#include <stdio.h>
#include <stdlib.h>
#include "memoria.h"

static Particion *crear_particion(int inicio, int tamano, Proceso *proceso)
{
    Particion *nueva = malloc(sizeof(Particion));

    if (nueva == NULL) {
        perror("malloc");
        exit(1);
    }
    nueva->inicio = inicio;
    nueva->tamano = tamano;
    nueva->proceso = proceso;
    nueva->siguiente = NULL;
    return nueva;
}

void iniciar_memoria(Memoria *mem)
{
    mem->primera = crear_particion(0, MEMORIA_TOTAL, NULL);
}

void destruir_memoria(Memoria *mem)
{
    Particion *actual = mem->primera;
    Particion *siguiente;

    while (actual != NULL) {
        siguiente = actual->siguiente;
        free(actual);
        actual = siguiente;
    }
    mem->primera = NULL;
}

void ocupar_hueco(Particion *hueco, Proceso *proceso)
{
    Particion *resto;

    if (hueco->tamano > proceso->memoria) {
        resto = crear_particion(hueco->inicio + proceso->memoria,
                                hueco->tamano - proceso->memoria, NULL);
        resto->siguiente = hueco->siguiente;
        hueco->siguiente = resto;
        hueco->tamano = proceso->memoria;
    }
    hueco->proceso = proceso;
}

void liberar_proceso(Memoria *mem, Proceso *proceso)
{
    Particion *anterior = NULL;
    Particion *actual = mem->primera;
    Particion *siguiente;

    while (actual != NULL && actual->proceso != proceso) {
        anterior = actual;
        actual = actual->siguiente;
    }
    if (actual == NULL)
        return;

    actual->proceso = NULL;

    siguiente = actual->siguiente;
    if (siguiente != NULL && siguiente->proceso == NULL) {
        actual->tamano += siguiente->tamano;
        actual->siguiente = siguiente->siguiente;
        free(siguiente);
    }

    if (anterior != NULL && anterior->proceso == NULL) {
        anterior->tamano += actual->tamano;
        anterior->siguiente = actual->siguiente;
        free(actual);
    }
}
