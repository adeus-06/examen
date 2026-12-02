#ifndef BOLETOS_H
#define BOLETOS_H

#define TOTAL_ASIENTOS 40
#define PRIMER_ASIENTO_VENDIBLE 3
#define MAX_PASAJEROS_CON_ASIENTO 38
#define MAX_NINOS_EN_BRAZOS 20
#define MAX_PAQUETES 20
#define TOTAL_DESTINOS 3
#define TOTAL_TIPOS_BOLETO 4

typedef enum {
    DESTINO_AMBATO = 0,
    DESTINO_RIOBAMBA,
    DESTINO_CUENCA
} Destino;

typedef enum {
    BOLETO_GENERAL = 0,
    BOLETO_ESTUDIANTE,
    BOLETO_TERCERA_EDAD,
    BOLETO_ADULTO_CON_NINOS
} TipoBoleto;

typedef enum {
    ASIENTO_LIBRE = 0,
    ASIENTO_VENDIDO,
    ASIENTO_DEVUELTO
} EstadoAsiento;

typedef struct {
    EstadoAsiento estado;
    Destino destino;
    TipoBoleto tipo;
    int cantidad_ninos;
    long long tarifa_centavos;
} RegistroBoleto;

/* Inicializa los registros de asientos, ventas, devoluciones y encomiendas. */
void inicializar_sistema(void);

/* Operaciones invocadas por el menu principal. */
void vender_boleto(void);
void registrar_encomienda(void);
void devolver_boleto(void);
void imprimir_caja(void);

#endif
