# Ejercicio 25 [network_simul_packet_loss2]

## Enunciado

Modifique su solución al Ejercicio 24 [network_simul_packet_loss] para que el hilo que pierde paquetes esté ubicado entre el productor y el repartidor, de tal forma, que el porcentaje de pérdida de paquetes afecte a todos los paquetes y no una fracción de los mensajes de red.

¿Cuántas líneas de código debió modificar para reflejar este cambio? ¿Cuántas de esas líneas fueron en la implementación de su (a) productor, (b) repartidor, (c) consumidor, (d) ensamblador, y (e) controlador de la simulación?

## Compilado y uso

Utilice los comandos de Make en la consola de comandos, abierta dentro de la carpeta [network_simul_packet_loss2](./), para ejecutar el programa.

    make clean
    make
    make run

El archivo make tiene una variable ARGS que puede modificar para poner sus argumentos deseados. Por defecto esta como:

    ARGS=1000 3 0 0 0 50

En orden: Cantidad de paquetes, numero de consumidores, retraso en microsegundos del productor, retraso en microsegundos del dispatcher, retraso en microsegundos del consumidor, probabilidad de perdida de packets.

## Respuestas

El total de lineas de codigo modificadas fueron 16. 5 lineas fueron en el ensamblador, 5 en el repartidor y 6 en el controlador de la simulacion. En su mayoria los cambios fueron eliminacion de codigo.

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Abril, 2024
