#include <stdio.h>
#include <string.h>
#include "proceso.h"

#define TAM_LINEA 128

int redondear_memoria(int pedida)
{
    int unidades = (pedida + UNIDAD_ASIGNACION - 1) / UNIDAD_ASIGNACION;
    return unidades * UNIDAD_ASIGNACION;
}

static void ordenar_por_llegada(Proceso procesos[], int total)
{
    int i, j;
    Proceso actual;

    for (i = 1; i < total; i++) {
        actual = procesos[i];
        j = i - 1;
        while (j >= 0 && procesos[j].llegada > actual.llegada) {
            procesos[j + 1] = procesos[j];
            j--;
        }
        procesos[j + 1] = actual;
    }
}

int leer_procesos(const char *ruta, Proceso procesos[], int max)
{
    FILE *fichero;
    char linea[TAM_LINEA];
    Proceso p;
    int leidos, total = 0, num_linea = 0;

    fichero = fopen(ruta, "r");
    if (fichero == NULL) {
        perror("No se puede abrir el fichero de procesos");
        return -1;
    }

    while (fgets(linea, sizeof(linea), fichero) != NULL && total < max) {
        num_linea++;
        leidos = sscanf(linea, "%15s %d %d %d",
                        p.nombre, &p.llegada, &p.memoria, &p.duracion);
        if (leidos == EOF)
            continue;
        if (leidos != 4 || p.llegada < 0 || p.memoria <= 0 || p.duracion <= 0) {
            printf("Linea %d ignorada: formato incorrecto\n", num_linea);
            continue;
        }

        p.memoria = redondear_memoria(p.memoria);
        if (p.memoria > MEMORIA_TOTAL) {
            printf("Linea %d ignorada: %s necesita mas memoria que la disponible\n",
                   num_linea, p.nombre);
            continue;
        }

        p.inicio = -1;
        p.fin = -1;
        p.color = total;
        p.estado = PENDIENTE;
        procesos[total] = p;
        total++;
    }

    fclose(fichero);
    ordenar_por_llegada(procesos, total);
    return total;
}
