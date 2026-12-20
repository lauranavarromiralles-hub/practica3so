#include <stdio.h>
#include "config.h"
#include "proceso.h"
#include "algoritmos.h"
#include "simulador.h"

#define TAM_LINEA 32

static int leer_opcion(void)
{
    char linea[TAM_LINEA];
    int opcion;

    if (fgets(linea, sizeof(linea), stdin) == NULL)
        return 0;
    if (sscanf(linea, "%d", &opcion) != 1)
        return -1;
    return opcion;
}

static void mostrar_menu(void)
{
    printf("\n===== GESTOR DE MEMORIA =====\n");
    printf("1. Peor hueco\n");
    printf("2. Mejor hueco\n");
    printf("0. Salir\n");
    printf("Opcion: ");
}

static void ejecutar(const char *ruta, Algoritmo algoritmo)
{
    Proceso procesos[MAX_PROCESOS];
    FILE *salida;
    int total;

    total = leer_procesos(ruta, procesos, MAX_PROCESOS);
    if (total <= 0) {
        printf("No hay procesos que simular\n");
        return;
    }

    salida = fopen(FICHERO_SALIDA, "w");
    if (salida == NULL) {
        perror("No se puede crear " FICHERO_SALIDA);
        return;
    }

    simular(procesos, total, algoritmo, salida);
    fclose(salida);
    printf("Resultado guardado en %s\n", FICHERO_SALIDA);
}

int main(int argc, char *argv[])
{
    int opcion;

    if (argc != 2) {
        fprintf(stderr, "Uso: %s fichero_procesos\n", argv[0]);
        return 1;
    }

    do {
        mostrar_menu();
        opcion = leer_opcion();

        if (opcion == 1)
            ejecutar(argv[1], PEOR_HUECO);
        else if (opcion == 2)
            ejecutar(argv[1], MEJOR_HUECO);
        else if (opcion != 0)
            printf("Opcion no valida\n");
    } while (opcion != 0);

    return 0;
}
