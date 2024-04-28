# Ejercicio 26 [network_simul_producers]

## Enunciado

Modifique la simulación de red para recibir la cantidad de productores en el segundo argumento de línea de comandos. Cree tantos productores como indica el usuario y todos producen en la misma cola. Utilice mecanismos de control de concurrencia para que los productores se repartan la carga de creación de mensajes de red.

## Compilado y uso

Utilice los comandos de Make en la consola de comandos, abierta dentro de la carpeta [network_simul_producers](./), para ejecutar el programa.

    make clean
    make
    make run

El archivo make tiene una variable ARGS que puede modificar para poner sus argumentos deseados. Por defecto esta como:

    ARGS=1000 3 3 0 0 0

En orden: Cantidad de paquetes, cantidad de productores, cantidad de consumidores, retraso en microsegundos del productor, retraso en microsegundos del dispatcher, retraso en microsegundos del consumidor.

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Abril, 2024
