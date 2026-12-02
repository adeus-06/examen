#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boletos.h"

#define MAX_LINEA 128

static const char *const nombres_destinos[TOTAL_DESTINOS] = {
    "Ambato", "Riobamba", "Cuenca"
};

static const char *const nombres_tipos[TOTAL_TIPOS_BOLETO] = {
    "General", "Estudiante", "Tercera edad", "Adulto con ninos"
};

/* Tarifas expresadas en centavos para mantener exactitud monetaria. */
static const long long precios_centavos[TOTAL_DESTINOS] = {
    450, 600, 1200
};

static RegistroBoleto asientos[TOTAL_ASIENTOS + 1];
static int paquetes_enviados;
static int boletos_emitidos;
static int ninos_en_brazos_activos;
static int cantidad_por_tipo_destino[TOTAL_TIPOS_BOLETO][TOTAL_DESTINOS];
static long long ventas_por_tipo_destino[TOTAL_TIPOS_BOLETO][TOTAL_DESTINOS];
static long long total_ventas_boletos;
static long long total_devoluciones;

static long long leer_entero(const char *mensaje, long long minimo,
                             long long maximo)
{
    char linea[MAX_LINEA];

    for (;;) {
        char *fin;
        long long valor;

        printf("%s", mensaje);
        if (fgets(linea, sizeof(linea), stdin) == NULL) {
            puts("\nEntrada finalizada.");
            exit(EXIT_SUCCESS);
        }
        if (strchr(linea, '\n') == NULL && !feof(stdin)) {
            int caracter;
            while ((caracter = getchar()) != '\n' && caracter != EOF) {
                /* Descarta el exceso de caracteres de la linea. */
            }
            puts("Entrada demasiado larga. Intente nuevamente.");
            continue;
        }

        valor = strtoll(linea, &fin, 10);
        while (*fin == ' ' || *fin == '\t' || *fin == '\r' || *fin == '\n') {
            fin++;
        }
        if (fin == linea || *fin != '\0') {
            puts("Ingrese un numero entero valido.");
            continue;
        }
        if (valor < minimo || valor > maximo) {
            printf("Valor fuera de rango. Ingrese un numero entre %lld y %lld.\n",
                   minimo, maximo);
            continue;
        }
        return valor;
    }
}

static void imprimir_dinero(long long centavos)
{
    printf("$%lld.%02lld", centavos / 100, centavos % 100);
}

static int contar_asientos_vendidos(void)
{
    int asiento;
    int total = 0;

    for (asiento = PRIMER_ASIENTO_VENDIBLE; asiento <= TOTAL_ASIENTOS; asiento++) {
        if (asientos[asiento].estado == ASIENTO_VENDIDO) {
            total++;
        }
    }
    return total;
}

static long long calcular_tarifa(Destino destino, TipoBoleto tipo)
{
    long long precio = precios_centavos[destino];

    switch (tipo) {
    case BOLETO_ESTUDIANTE:
        return precio * 70 / 100;
    case BOLETO_TERCERA_EDAD:
        return precio / 2;
    case BOLETO_GENERAL:
    case BOLETO_ADULTO_CON_NINOS:
    default:
        return precio;
    }
}

static Destino seleccionar_destino(void)
{
    int opcion;
    int destino;

    puts("\nDestino (abordaje unicamente en Quito):");
    for (destino = 0; destino < TOTAL_DESTINOS; destino++) {
        printf("%d. %-8s - ", destino + 1, nombres_destinos[destino]);
        imprimir_dinero(precios_centavos[destino]);
        putchar('\n');
    }
    opcion = (int)leer_entero("Seleccione destino: ", 1, TOTAL_DESTINOS);
    return (Destino)(opcion - 1);
}

void inicializar_sistema(void)
{
    memset(asientos, 0, sizeof(asientos));
    memset(cantidad_por_tipo_destino, 0, sizeof(cantidad_por_tipo_destino));
    memset(ventas_por_tipo_destino, 0, sizeof(ventas_por_tipo_destino));
    paquetes_enviados = 0;
    boletos_emitidos = 0;
    ninos_en_brazos_activos = 0;
    total_ventas_boletos = 0;
    total_devoluciones = 0;
}

void vender_boleto(void)
{
    int asiento;
    int tipo_opcion;
    int nino;
    int cantidad_ninos = 0;
    Destino destino;
    TipoBoleto tipo;
    long long tarifa;

    if (contar_asientos_vendidos() >= MAX_PASAJEROS_CON_ASIENTO) {
        puts("No hay capacidad: los 38 asientos vendibles estan ocupados.");
        return;
    }

    asiento = (int)leer_entero("Numero de asiento (3-40): ",
                               PRIMER_ASIENTO_VENDIBLE, TOTAL_ASIENTOS);
    if (asientos[asiento].estado == ASIENTO_VENDIDO) {
        puts("Ese asiento ya esta ocupado. Seleccione otro asiento.");
        return;
    }

    puts("\nTipo de boleto:");
    puts("1. Boleto general");
    puts("2. Estudiante (paga el 70%)");
    puts("3. Tercera edad (65 anos o mas; paga la mitad)");
    puts("4. Adulto que viaja con nino(s) de hasta 5 anos (ninos gratis)");
    tipo_opcion = (int)leer_entero("Seleccione tipo: ", 1, TOTAL_TIPOS_BOLETO);
    tipo = (TipoBoleto)(tipo_opcion - 1);

    if (tipo == BOLETO_ESTUDIANTE) {
        puts("Tarifa estudiantil seleccionada; el pasajero debe presentar su acreditacion al abordar.");
    } else if (tipo == BOLETO_TERCERA_EDAD) {
        (void)leer_entero("Edad del pasajero (65-120): ", 65, 120);
    } else if (tipo == BOLETO_ADULTO_CON_NINOS) {
        int cupos_disponibles = MAX_NINOS_EN_BRAZOS - ninos_en_brazos_activos;
        if (cupos_disponibles <= 0) {
            puts("Ya se alcanzo el maximo de 20 ninos en brazos.");
            return;
        }
        cantidad_ninos = (int)leer_entero("Cantidad de ninos que viajan con este adulto: ",
                                         1, cupos_disponibles);
        for (nino = 1; nino <= cantidad_ninos; nino++) {
            printf("Nino %d de %d. ", nino, cantidad_ninos);
            (void)leer_entero("Edad (0-5 anos): ", 0, 5);
        }
    }

    destino = seleccionar_destino();
    tarifa = calcular_tarifa(destino, tipo);

    asientos[asiento].estado = ASIENTO_VENDIDO;
    asientos[asiento].destino = destino;
    asientos[asiento].tipo = tipo;
    asientos[asiento].cantidad_ninos = cantidad_ninos;
    asientos[asiento].tarifa_centavos = tarifa;
    ninos_en_brazos_activos += cantidad_ninos;
    boletos_emitidos++;
    cantidad_por_tipo_destino[tipo][destino]++;
    ventas_por_tipo_destino[tipo][destino] += tarifa;
    total_ventas_boletos += tarifa;

    printf("Boleto vendido: asiento %d, destino %s, tipo %s, tarifa ",
           asiento, nombres_destinos[destino], nombres_tipos[tipo]);
    imprimir_dinero(tarifa);
    if (cantidad_ninos > 0) {
        printf("; ninos gratis asociados: %d", cantidad_ninos);
    }
    puts(". Abordaje en Quito.");
}

void registrar_encomienda(void)
{
    if (paquetes_enviados >= MAX_PAQUETES) {
        puts("No hay espacios disponibles: el limite es de 20 paquetes.");
        return;
    }

    paquetes_enviados++;
    printf("Encomienda %d registrada en Quito. Costo: $5.00\n", paquetes_enviados);
}

void devolver_boleto(void)
{
    int asiento = (int)leer_entero("Asiento del boleto a devolver (3-40): ",
                                   PRIMER_ASIENTO_VENDIBLE, TOTAL_ASIENTOS);
    int confirmacion;
    long long reembolso;

    if (asientos[asiento].estado != ASIENTO_VENDIDO) {
        puts("No existe un boleto activo para ese asiento.");
        return;
    }

    confirmacion = (int)leer_entero(
        "Confirme que el pasajero no abordo (1=si, 2=cancelar): ", 1, 2);
    if (confirmacion != 1) {
        puts("Devolucion cancelada.");
        return;
    }

    reembolso = asientos[asiento].tarifa_centavos * 90 / 100;
    total_devoluciones += reembolso;
    ninos_en_brazos_activos -= asientos[asiento].cantidad_ninos;
    asientos[asiento].estado = ASIENTO_DEVUELTO;

    printf("Devolucion del 90%% para el asiento %d: ", asiento);
    imprimir_dinero(reembolso);
    puts(". El asiento queda disponible para nueva venta en Quito.");
}

void imprimir_caja(void)
{
    int asiento;
    int tipo;
    int destino;
    int pasajeros_activos = contar_asientos_vendidos() + ninos_en_brazos_activos;
    int pasajeros_ambato = 0;
    int pasajeros_riobamba = 0;
    int pasajeros_cuenca = 0;
    int pasajeros_a_bordo = pasajeros_activos;
    long long total_encomiendas = (long long)paquetes_enviados * 500;

    for (asiento = PRIMER_ASIENTO_VENDIBLE; asiento <= TOTAL_ASIENTOS; asiento++) {
        if (asientos[asiento].estado == ASIENTO_VENDIDO) {
            int ocupantes = 1 + asientos[asiento].cantidad_ninos;
            switch (asientos[asiento].destino) {
            case DESTINO_AMBATO:
                pasajeros_ambato += ocupantes;
                break;
            case DESTINO_RIOBAMBA:
                pasajeros_riobamba += ocupantes;
                break;
            case DESTINO_CUENCA:
                pasajeros_cuenca += ocupantes;
                break;
            }
        }
    }

    puts("\n========== CAJA Y ESTADO DEL VIAJE ==========");
    printf("Boletos emitidos (incluye boletos devueltos): %d\n", boletos_emitidos);
    printf("Pasajeros activos a bordo desde Quito: %d (asientos: %d; ninos en brazos: %d)\n",
           pasajeros_activos, contar_asientos_vendidos(), ninos_en_brazos_activos);

    printf("\nPersonas que bajan en Ambato: %d\n", pasajeros_ambato);
    pasajeros_a_bordo -= pasajeros_ambato;
    printf("Personas que siguen despues de Ambato: %d\n", pasajeros_a_bordo);
    printf("Personas que bajan en Riobamba: %d\n", pasajeros_riobamba);
    pasajeros_a_bordo -= pasajeros_riobamba;
    printf("Personas que siguen despues de Riobamba: %d\n", pasajeros_a_bordo);
    printf("Personas que bajan en Cuenca: %d\n", pasajeros_cuenca);
    pasajeros_a_bordo -= pasajeros_cuenca;
    printf("Personas que siguen despues de Cuenca: %d\n", pasajeros_a_bordo);

    puts("\nDetalle de asientos (1 y 2 reservados; solo se venden del 3 al 40):");
    puts("Asiento  1 | RESERVADO");
    puts("Asiento  2 | RESERVADO");
    for (asiento = PRIMER_ASIENTO_VENDIBLE; asiento <= TOTAL_ASIENTOS; asiento++) {
        if (asientos[asiento].estado == ASIENTO_VENDIDO ||
            asientos[asiento].estado == ASIENTO_DEVUELTO) {
            printf("Asiento %2d | %-8s | %-19s | ", asiento,
                   nombres_destinos[asientos[asiento].destino],
                   nombres_tipos[asientos[asiento].tipo]);
            imprimir_dinero(asientos[asiento].tarifa_centavos);
            if (asientos[asiento].cantidad_ninos > 0) {
                printf(" | %d nino(s)", asientos[asiento].cantidad_ninos);
            }
            printf(" | %s\n", asientos[asiento].estado == ASIENTO_VENDIDO
                   ? "ACTIVO" : "DEVUELTO / LIBRE");
        } else {
            printf("Asiento %2d | LIBRE\n", asiento);
        }
    }

    puts("\nBoletos vendidos por tipo y destino (valores brutos):");
    for (tipo = 0; tipo < TOTAL_TIPOS_BOLETO; tipo++) {
        for (destino = 0; destino < TOTAL_DESTINOS; destino++) {
            printf("%-19s -> %-8s: %2d boleto(s), ", nombres_tipos[tipo],
                   nombres_destinos[destino],
                   cantidad_por_tipo_destino[tipo][destino]);
            imprimir_dinero(ventas_por_tipo_destino[tipo][destino]);
            putchar('\n');
        }
    }

    printf("\nTotal bruto de boletos vendidos: ");
    imprimir_dinero(total_ventas_boletos);
    printf("\nTotal de devoluciones (90%%): ");
    imprimir_dinero(total_devoluciones);
    printf("\nIngreso neto por boletos: ");
    imprimir_dinero(total_ventas_boletos - total_devoluciones);
    printf("\nEncomiendas enviadas: %d de %d, total ", paquetes_enviados, MAX_PAQUETES);
    imprimir_dinero(total_encomiendas);
    puts("\nNota: boletos y encomiendas se registran unicamente en Quito.");
    puts("==============================================");
}
