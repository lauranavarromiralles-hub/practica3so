#ifndef PROCESO_H
#define PROCESO_H

#include "config.h"

typedef enum {
    PENDIENTE,
    EN_ESPERA,
    EN_MEMORIA,
    TERMINADO
} EstadoProceso;

typedef struct {
    char nombre[MAX_NOMBRE];
    int llegada;
    int memoria;
    int duracion;
    int inicio;
    int fin;
    int color;
    EstadoProceso estado;
} Proceso;

int redondear_memoria(int pedida);

int leer_procesos(const char *ruta, Proceso procesos[], int max);

#endif
