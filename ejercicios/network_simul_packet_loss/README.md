# Ejercicio 24 [network_simul_packet_loss]

## Enunciado

Modifique el código de la simulación de red para introducir pérdida de paquetes. Reciba un parámetro más en línea de comandos que corresponde a la probabilidad de perder paquetes, como un porcentaje en precisión flotante. Implemente un hilo ensamblador que es uno de los destinos del repartidor, como se ve en el siguiente diseño.
network simul packet loss.

![Diagrama de simulacion de red con perdida de paquetes](./images/network_simul_packet_loss.svg)

Por cada paquete que este hilo ensamblador recibe, se genera un número flotante pseudoaleatorio entre 0 y 100. Si este número generado es menor que la probabilidad de pérdida de paquetes, el hilo descarta el paquete, de lo contrario, modifica al azar el destino del paquete, y lo pone de regreso en la cola entre el productor y el repartidor.

## Compilado y uso

Utilice los comandos de Make en la consola de comandos, abierta dentro de la carpeta [network_simul_packet_loss](./), para ejecutar el programa.

    make clean
    make
    make run

El archivo make tiene una variable ARGS que puede modificar para poner sus argumentos deseados. Por defecto esta como:

    ARGS=1000 3 0 0 0 50

En orden: Cantidad de paquetes, numero de consumidores, retraso en microsegundos del productor, retraso en microsegundos del dispatcher, retraso en microsegundos del consumidor, probabilidad de perdida de packets.

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Abril, 2024
