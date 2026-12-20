#include <stdio.h>
#include "salida.h"

#define ANCHO_UNIDAD 3
#define NUM_COLORES  6

void escribir_estado(FILE *fichero, int instante, const Memoria *mem)
{
    const Particion *p;

    fprintf(fichero, "%d", instante);
    for (p = mem->primera; p != NULL; p = p->siguiente) {
        if (p->proceso == NULL)
            fprintf(fichero, " [%d hueco %d]", p->inicio, p->tamano);
        else
            fprintf(fichero, " [%d %s %d]", p->inicio, p->proceso->nombre, p->tamano);
    }
    fprintf(fichero, "\n");
}

static void dibujar_proceso(const Proceso *proceso, int ancho)
{
    int color = 41 + proceso->color % NUM_COLORES;

    printf("\033[%d;30m%-*.*s\033[0m", color, ancho, ancho, proceso->nombre);
}

static void dibujar_hueco(int ancho)
{
    int i;

    for (i = 0; i < ancho; i++)
        putchar('.');
}

void dibujar_memoria(const Memoria *mem)
{
    const Particion *p;
    int ancho;

    printf("|");
    for (p = mem->primera; p != NULL; p = p->siguiente) {
        ancho = p->tamano / UNIDAD_ASIGNACION * ANCHO_UNIDAD;
        if (p->proceso == NULL)
            dibujar_hueco(ancho);
        else
            dibujar_proceso(p->proceso, ancho);
        printf("|");
    }
    printf("\n");
}
