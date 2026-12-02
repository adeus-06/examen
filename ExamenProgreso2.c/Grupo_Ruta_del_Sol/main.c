#include <stdio.h>
#include <stdlib.h>
#include "boletos.h"

static int leer_opcion(void)
{
    char linea[64];
    char *fin;
    long valor;

    for (;;) {
        printf("Seleccione una opcion: ");
        if (fgets(linea, sizeof(linea), stdin) == NULL) {
            puts("\nEntrada finalizada.");
            return 5;
        }
        valor = strtol(linea, &fin, 10);
        while (*fin == ' ' || *fin == '\t' || *fin == '\r' || *fin == '\n') {
            fin++;
        }
        if (fin == linea || *fin != '\0' || valor < 1 || valor > 5) {
            puts("Opcion invalida. Ingrese un numero del 1 al 5.");
            continue;
        }
        return (int)valor;
    }
}

int main(void)
{
    int opcion;

    inicializar_sistema();
    do {
        puts("\n=== COOPERATIVA RUTA DEL SOL ===");
        puts("Ruta: Quito (08:00) -> Ambato -> Riobamba -> Cuenca");
        puts("1. Venta de boletos");
        puts("2. Servicio de encomienda");
        puts("3. Devolucion de pasajes");
        puts("4. Caja y reporte del viaje");
        puts("5. Salir");
        opcion = leer_opcion();

        switch (opcion) {
        case 1:
            vender_boleto();
            break;
        case 2:
            registrar_encomienda();
            break;
        case 3:
            devolver_boleto();
            break;
        case 4:
            imprimir_caja();
            break;
        case 5:
            puts("Programa finalizado.");
            break;
        default:
            /* leer_opcion() no permite llegar a este caso. */
            break;
        }
    } while (opcion != 5);

    return 0;
}
