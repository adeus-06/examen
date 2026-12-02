# Requisitos — Cooperativa Ruta del Sol

## Requerimientos funcionales

- **RF01.** El sistema presenta un menu principal repetitivo con opciones para venta de boletos, encomiendas, devoluciones, caja y salida.
- **RF02.** La ruta comienza en Quito a las 08:00 y recorre Ambato, Riobamba y Cuenca, en ese orden.
- **RF03.** El sistema permite vender boletos con destino Ambato ($4,50), Riobamba ($6,00) o Cuenca ($12,00).
- **RF04.** Los pasajeros estudiantes pagan el 70% de la tarifa regular del destino.
- **RF05.** Los pasajeros de 65 anos o mas pagan el 50% de la tarifa regular; el sistema valida la edad minima.
- **RF06.** Los ninos de hasta 5 anos viajan sin costo, no ocupan asiento y viajan asociados a un adulto con asiento.
- **RF07.** Se permite registrar hasta 20 ninos en brazos en total. El sistema impide exceder ese limite y valida la edad maxima de 5 anos para cada uno.
- **RF08.** Hay 40 asientos fisicos. Los asientos 1 y 2 estan reservados y no se venden; solo se asignan asientos del 3 al 40, para un maximo de 38 boletos con asiento activos.
- **RF09.** No se puede asignar un asiento ya ocupado. Un asiento devuelto queda disponible para venderse nuevamente.
- **RF10.** Todos los pasajeros y ninos asociados abordan unicamente en Quito. La venta no registra abordajes en paradas intermedias.
- **RF11.** Al mostrar el estado del viaje, el sistema calcula cuantas personas bajan en cada destino y resta esas cantidades del total que continua a bordo hacia la siguiente parada.
- **RF12.** El servicio de encomienda registra paquetes en Quito, cobra $5,00 por paquete y acepta un maximo de 20.
- **RF13.** Se puede devolver un boleto activo de un pasajero que no abordo, previa confirmacion del usuario. El sistema reembolsa el 90% de la tarifa cobrada y libera el asiento; no permite devolver boletos ya devueltos ni asientos sin venta.
- **RF14.** La caja informa boletos emitidos, pasajeros activos, devoluciones acumuladas, encomiendas enviadas y el detalle por asiento/destino.
- **RF15.** La caja muestra cantidades vendidas e ingresos brutos por cada combinacion de tipo de boleto y destino, ademas de total bruto, devoluciones e ingreso neto por boletos.
- **RF16.** Los importes se calculan con centavos enteros y se presentan con dos decimales, sin redondeo de valores ya calculados.
- **RF17.** Las entradas numericas se validan para impedir opciones, edades, asientos y cantidades fuera de rango o no numericas.

## Fuera de alcance

- Registro de nombres, identificacion, datos de contacto o documentos que acrediten la condicion de estudiante.
- Asignacion de horarios distintos, rutas de regreso, tarifas dinamicas, impuestos, seguros o cargos adicionales.
- Pago con efectivo/tarjeta, integracion con bancos, facturacion electronica y control de cambio.
- Impresion fisica de boletos, persistencia de datos entre ejecuciones o almacenamiento en una base de datos.
- Registro individual de encomiendas, peso, dimensiones, contenido, remitente, destinatario o destino del paquete.
- Devolucion de encomiendas o reembolsos parciales distintos al 90% de un boleto activo.
- Venta de boletos o abordaje en Ambato, Riobamba o Cuenca. El calculo de pasajeros por parada se basa en el destino de cada boleto vendido en Quito.
- Definir una tarifa para ninos: de acuerdo con el enunciado, viajan gratis asociados a un adulto y no ocupan asiento.
