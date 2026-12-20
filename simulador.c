#include <stdio.h>
#include "simulador.h"
#include "salida.h"

static int quedan_procesos(const Proceso procesos[], int total)
{
    int i;

    for (i = 0; i < total; i++) {
        if (procesos[i].estado != TERMINADO)
            return 1;
    }
    return 0;
}

static int hay_actividad(const Proceso procesos[], int total, int instante)
{
    int i;

    for (i = 0; i < total; i++) {
        if (procesos[i].estado == PENDIENTE && procesos[i].llegada == instante)
            return 1;
        if (procesos[i].estado == EN_MEMORIA && procesos[i].fin == instante)
            return 1;
    }
    return 0;
}

static int sacar_terminados(Memoria *mem, Proceso procesos[], int total, int instante)
{
    int i, salidos = 0;

    for (i = 0; i < total; i++) {
        if (procesos[i].estado == EN_MEMORIA && procesos[i].fin == instante) {
            liberar_proceso(mem, &procesos[i]);
            procesos[i].estado = TERMINADO;
            printf("  sale %s\n", procesos[i].nombre);
            salidos++;
        }
    }
    return salidos;
}

static void registrar_llegadas(Proceso procesos[], int total, int instante)
{
    int i;

    for (i = 0; i < total; i++) {
        if (procesos[i].estado == PENDIENTE && procesos[i].llegada == instante) {
            procesos[i].estado = EN_ESPERA;
            printf("  llega %s (necesita %d)\n", procesos[i].nombre, procesos[i].memoria);
        }
    }
}

static int cargar_en_espera(Memoria *mem, Proceso procesos[], int total,
                            Algoritmo algoritmo, int instante)
{
    int i, cargados = 0;
    Particion *hueco;

    for (i = 0; i < total; i++) {
        if (procesos[i].estado != EN_ESPERA)
            continue;

        hueco = buscar_hueco(mem, procesos[i].memoria, algoritmo);
        if (hueco == NULL) {
            printf("  %s no cabe, sigue esperando\n", procesos[i].nombre);
            continue;
        }

        printf("  entra %s en la direccion %d\n", procesos[i].nombre, hueco->inicio);
        ocupar_hueco(hueco, &procesos[i]);
        procesos[i].estado = EN_MEMORIA;
        procesos[i].inicio = instante;
        procesos[i].fin = instante + procesos[i].duracion;
        cargados++;
    }
    return cargados;
}

void simular(Proceso procesos[], int total, Algoritmo algoritmo, FILE *salida)
{
    Memoria mem;
    int instante = 0;
    int salidos, cargados;

    iniciar_memoria(&mem);
    printf("\nSimulacion con %s (cada 3 caracteres = %d)\n",
           nombre_algoritmo(algoritmo), UNIDAD_ASIGNACION);

    while (quedan_procesos(procesos, total)) {
        if (hay_actividad(procesos, total, instante)) {
            printf("\nInstante %d\n", instante);
            salidos = sacar_terminados(&mem, procesos, total, instante);
            registrar_llegadas(procesos, total, instante);
            cargados = cargar_en_espera(&mem, procesos, total, algoritmo, instante);

            if (salidos > 0 || cargados > 0) {
                escribir_estado(salida, instante, &mem);
                dibujar_memoria(&mem);
            }
        }
        instante++;
    }

    printf("\nTodos los procesos han terminado en el instante %d\n", instante - 1);
    destruir_memoria(&mem);
}
