# Bitacora de uso de Copilot

A continuacion se documentan cuatro prompts de apoyo usados para elaborar la solucion y las correcciones aplicadas al revisar las respuestas.

1. **Prompt:** «Diseña en C un programa de venta de boletos para la ruta Quito-Ambato-Riobamba-Cuenca con tarifas $4,50, $6 y $12, descuentos para estudiantes y tercera edad, y ninos de hasta cinco anos gratis.»
   - **Correccion aplicada:** Se separo la tarifa regular de las reglas de descuento y se representa el dinero en centavos enteros para evitar errores de punto flotante.

2. **Prompt:** «Separa el programa en main.c, boletos.c y boletos.h; declara en el encabezado constantes, estructuras y prototipos y deja el menu do-while/switch en main.c.»
   - **Correccion aplicada:** Se mantuvo un unico encabezado compartido y las operaciones de negocio se encapsularon en boletos.c, dejando el ciclo y el switch en main.c.

3. **Prompt:** «Valida asientos del 3 al 40, reserva 1 y 2, permite como maximo 38 pasajeros con asiento, 20 ninos en brazos y 20 paquetes; la venta y el embarque solo ocurren en Quito.»
   - **Correccion aplicada:** Se aclaró que cada nino en brazos debe asociarse a un adulto con asiento, y que devolver un boleto libera ese asiento y sus cupos de ninos asociados.

4. **Prompt:** «Genera un reporte de caja por tipo de pasajero, destino, asiento, devoluciones y encomiendas; calcula cuantas personas siguen a bordo despues de cada parada.»
   - **Correccion aplicada:** El reporte resta acumulativamente los pasajeros asignados a Ambato y luego Riobamba, y presenta aparte boletos brutos, devoluciones e ingreso neto. La devolucion se calcula como 90% del importe efectivamente cobrado y exige confirmar que el pasajero no abordo.
