#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_ASIENTOS 40
#define PRIMER_ASIENTO_VENDIBLE 3
#define MAX_PASAJEROS 38
#define MAX_PAQUETES 20
#define MAX_LINEA 128

typedef enum {
	AMBATO = 0,
	RIOBAMBA,
	CUENCA,
	TOTAL_DESTINOS
} Destino;

typedef enum {
	GENERAL = 0,
	ESTUDIANTE,
	TERCERA_EDAD,
	NINO,
	TOTAL_TIPOS
} TipoPasajero;

typedef enum {
	ASIENTO_LIBRE = 0,
	BOLETO_ACTIVO,
	BOLETO_DEVUELTO
} EstadoBoleto;

typedef struct {
	EstadoBoleto estado;
	Destino destino;
	TipoPasajero tipo;
	long long valor_milesimas;
} Boleto;

static const char *nombres_destinos[TOTAL_DESTINOS] = {
	"Ambato", "Riobamba", "Cuenca"
};

static const char *nombres_tipos[TOTAL_TIPOS] = {
	"General", "Estudiante", "Tercera edad", "Nino (5 anos o menos)"
};

static const long long precios_milesimas[TOTAL_DESTINOS] = {
	4500, 6000, 12000
};

static Boleto boletos[TOTAL_ASIENTOS + 1];
static int paquetes_enviados = 0;
static int boletos_emitidos = 0;
static long long ventas_por_tipo_y_destino[TOTAL_TIPOS][TOTAL_DESTINOS];
static int cantidad_por_tipo_y_destino[TOTAL_TIPOS][TOTAL_DESTINOS];
static long long total_ventas_boletos = 0;
static long long total_devoluciones = 0;

static void terminar_por_entrada_finalizada(void)
{
	puts("\nEntrada finalizada. Programa terminado.");
	exit(EXIT_SUCCESS);
}

static long long leer_entero(const char *mensaje, long long minimo,
							 long long maximo)
{
	char linea[MAX_LINEA];

	for (;;) {
		char *fin;
		long long valor;

		printf("%s", mensaje);
		if (fgets(linea, sizeof(linea), stdin) == NULL) {
			terminar_por_entrada_finalizada();
		}

		if (strchr(linea, '\n') == NULL && !feof(stdin)) {
			int caracter;
			while ((caracter = getchar()) != '\n' && caracter != EOF) {
				/* Descarta el resto de una entrada demasiado larga. */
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

static void imprimir_dinero(long long milesimas)
{
	if (milesimas % 10 == 0) {
		printf("$%lld.%02lld", milesimas / 1000,
			   (milesimas % 1000) / 10);
	} else {
		/* Las tres cifras conservan exacto el 90% de ciertos boletos. */
		printf("$%lld.%03lld", milesimas / 1000, milesimas % 1000);
	}
}

static int contar_pasajeros_activos(void)
{
	int asiento;
	int total = 0;

	for (asiento = PRIMER_ASIENTO_VENDIBLE; asiento <= TOTAL_ASIENTOS; asiento++) {
		if (boletos[asiento].estado == BOLETO_ACTIVO) {
			total++;
		}
	}
	return total;
}

static int contar_pasajeros_por_destino(Destino destino)
{
	int asiento;
	int total = 0;

	for (asiento = PRIMER_ASIENTO_VENDIBLE; asiento <= TOTAL_ASIENTOS; asiento++) {
		if (boletos[asiento].estado == BOLETO_ACTIVO &&
			boletos[asiento].destino == destino) {
			total++;
		}
	}
	return total;
}

static long long calcular_tarifa(Destino destino, TipoPasajero tipo)
{
	long long precio = precios_milesimas[destino];

	switch (tipo) {
	case ESTUDIANTE:
		return precio * 70 / 100;
	case TERCERA_EDAD:
		return precio / 2;
	case NINO:
		return 0;
	case GENERAL:
	default:
		return precio;
	}
}

static Destino seleccionar_destino(void)
{
	int opcion;
	int i;

	puts("\nDestino (todos los pasajeros abordan en Quito):");
	for (i = 0; i < TOTAL_DESTINOS; i++) {
		printf("%d. %-8s - ", i + 1, nombres_destinos[i]);
		imprimir_dinero(precios_milesimas[i]);
		putchar('\n');
	}
	opcion = (int)leer_entero("Seleccione destino: ", 1, TOTAL_DESTINOS);
	return (Destino)(opcion - 1);
}

static TipoPasajero seleccionar_tipo_pasajero(void)
{
	int opcion;

	puts("\nTipo de pasajero:");
	puts("1. General");
	puts("2. Estudiante (paga el 70% de la tarifa)");
	puts("3. Tercera edad (65 anos o mas; paga la mitad)");
	puts("4. Nino (5 anos o menos; no paga)");
	opcion = (int)leer_entero("Seleccione tipo: ", 1, TOTAL_TIPOS);

	if (opcion == 3) {
		(void)leer_entero("Edad del pasajero: ", 65, 120);
	} else if (opcion == 4) {
		(void)leer_entero("Edad del nino: ", 0, 5);
	}
	return (TipoPasajero)(opcion - 1);
}

static void vender_boleto(void)
{
	int asiento;
	int asiento_ocupado;
	int i;
	int pasajeros = contar_pasajeros_activos();
	Destino destino;
	TipoPasajero tipo;
	long long tarifa;

	if (pasajeros >= MAX_PASAJEROS) {
		puts("No hay capacidad: se permite un maximo de 38 pasajeros.");
		return;
	}

	asiento = (int)leer_entero("Numero de asiento (3-40): ",
							   PRIMER_ASIENTO_VENDIBLE, TOTAL_ASIENTOS);
	asiento_ocupado = 0;
	for (i = PRIMER_ASIENTO_VENDIBLE; i <= TOTAL_ASIENTOS; i++) {
		if (i == asiento && boletos[i].estado == BOLETO_ACTIVO) {
			asiento_ocupado = 1;
			break;
		}
	}
	if (asiento_ocupado) {
		puts("Ese asiento ya esta asignado a un pasajero.");
		return;
	}

	tipo = seleccionar_tipo_pasajero();
	destino = seleccionar_destino();
	tarifa = calcular_tarifa(destino, tipo);

	boletos[asiento].estado = BOLETO_ACTIVO;
	boletos[asiento].destino = destino;
	boletos[asiento].tipo = tipo;
	boletos[asiento].valor_milesimas = tarifa;
	boletos_emitidos++;
	cantidad_por_tipo_y_destino[tipo][destino]++;
	ventas_por_tipo_y_destino[tipo][destino] += tarifa;
	total_ventas_boletos += tarifa;

	printf("Boleto vendido: asiento %d, destino %s, tipo %s, tarifa ",
		   asiento, nombres_destinos[destino], nombres_tipos[tipo]);
	imprimir_dinero(tarifa);
	puts(". Abordaje registrado en Quito.");
}

static void registrar_paquete(void)
{
	if (paquetes_enviados >= MAX_PAQUETES) {
		puts("No hay espacios disponibles: el limite es de 20 paquetes.");
		return;
	}

	paquetes_enviados++;
	printf("Paquete %d registrado en Quito. Costo: $5.00\n", paquetes_enviados);
}

static void devolver_boleto(void)
{
	int asiento = (int)leer_entero("Asiento del boleto a devolver (3-40): ",
								   PRIMER_ASIENTO_VENDIBLE, TOTAL_ASIENTOS);
	long long devolucion;

	if (boletos[asiento].estado != BOLETO_ACTIVO) {
		puts("No existe un boleto activo para ese asiento.");
		return;
	}

	devolucion = boletos[asiento].valor_milesimas * 90 / 100;
	boletos[asiento].estado = BOLETO_DEVUELTO;
	total_devoluciones += devolucion;

	printf("Devolucion del 90%% para el asiento %d: ", asiento);
	imprimir_dinero(devolucion);
	puts(". El asiento queda disponible para una nueva venta en Quito.");
}

static void imprimir_caja(void)
{
	int asiento;
	int tipo;
	int destino;
	int activos = contar_pasajeros_activos();
	int bajan_ambato = contar_pasajeros_por_destino(AMBATO);
	int bajan_riobamba = contar_pasajeros_por_destino(RIOBAMBA);
	int bajan_cuenca = contar_pasajeros_por_destino(CUENCA);
	int quedan = activos;
	long long total_paquetes = (long long)paquetes_enviados * 5000;

	puts("\n========== CAJA Y ESTADO DEL VIAJE ==========");
	printf("Boletos emitidos (incluye devoluciones): %d\n", boletos_emitidos);
	printf("Pasajeros activos a bordo desde Quito: %d de %d\n", activos,
		   MAX_PASAJEROS);

	printf("\nPasajeros que bajan en Ambato: %d\n", bajan_ambato);
	quedan -= bajan_ambato;
	printf("Pasajeros que siguen despues de Ambato: %d\n", quedan);
	printf("Pasajeros que bajan en Riobamba: %d\n", bajan_riobamba);
	quedan -= bajan_riobamba;
	printf("Pasajeros que siguen despues de Riobamba: %d\n", quedan);
	printf("Pasajeros que bajan en Cuenca: %d\n", bajan_cuenca);
	quedan -= bajan_cuenca;
	printf("Pasajeros que siguen despues de Cuenca: %d\n", quedan);

	puts("\nDetalle de asientos (3-40; 1 y 2 reservados):");
	for (asiento = PRIMER_ASIENTO_VENDIBLE; asiento <= TOTAL_ASIENTOS; asiento++) {
		if (boletos[asiento].estado == BOLETO_ACTIVO ||
			boletos[asiento].estado == BOLETO_DEVUELTO) {
			printf("Asiento %2d | %-8s | %-22s | ", asiento,
				   nombres_destinos[boletos[asiento].destino],
				   nombres_tipos[boletos[asiento].tipo]);
			imprimir_dinero(boletos[asiento].valor_milesimas);
			printf(" | %s\n", boletos[asiento].estado == BOLETO_ACTIVO
				   ? "ACTIVO" : "DEVUELTO / LIBRE");
		} else {
			printf("Asiento %2d | LIBRE\n", asiento);
		}
	}

	puts("\nVentas de boletos por tipo y destino (valores brutos):");
	for (tipo = 0; tipo < TOTAL_TIPOS; tipo++) {
		for (destino = 0; destino < TOTAL_DESTINOS; destino++) {
			printf("%-22s -> %-8s: %2d boleto(s), ", nombres_tipos[tipo],
				   nombres_destinos[destino],
				   cantidad_por_tipo_y_destino[tipo][destino]);
			imprimir_dinero(ventas_por_tipo_y_destino[tipo][destino]);
			putchar('\n');
		}
	}

	printf("\nTotal bruto de boletos vendidos: ");
	imprimir_dinero(total_ventas_boletos);
	printf("\nTotal de devoluciones (90%%): ");
	imprimir_dinero(total_devoluciones);
	printf("\nIngreso neto por boletos: ");
	imprimir_dinero(total_ventas_boletos - total_devoluciones);
	printf("\nPaqueteria enviada: %d de %d paquete(s), total ",
		   paquetes_enviados, MAX_PAQUETES);
	imprimir_dinero(total_paquetes);
	puts("\nNota: boletos y paquetes se registran unicamente en Quito.");
	puts("==============================================");
}

int main(void)
{
	int opcion;

	do {
		puts("\n=== COOPERATIVA RUTA DEL SOL ===");
		puts("Ruta: Quito (08:00) -> Ambato -> Riobamba -> Cuenca");
		puts("1. Venta de boletos");
		puts("2. Servicio de encomienda");
		puts("3. Devolucion de pasajes");
		puts("4. Caja y reporte del viaje");
		puts("5. Salir");
		opcion = (int)leer_entero("Seleccione una opcion: ", 1, 5);

		switch (opcion) {
		case 1:
			vender_boleto();
			break;
		case 2:
			registrar_paquete();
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
			/* La opcion ya se valida antes de llegar al switch. */
			break;
		}
	} while (opcion != 5);

	return EXIT_SUCCESS;
}
