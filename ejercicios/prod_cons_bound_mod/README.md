# Ejercicio #17 [prod_cons_bound_mod]

## Enunciado

Modularice su solución de Ejemplo 9. Sugerencia: puede implementar archivos para:

    La función principal (main.c)

    La simulación (simulation.h, simulation.c)

    El productor (producer.h, producer.c)

    El consumidor (consumer.h, consumer.c)

## Compilado y uso

Utilice los comandos de Make en la consola de comandos, abierta dentro de la carpeta [prod_cons_bound_mod](./), para ejecutar el programa.

    make clean
    make
    make run

El archivo make tiene una variable ARGS que puede modificar para poner sus argumentos deseados. Por defecto esta como:

    ARGS= 5 7 0 0 0 0

En orden: Espacio de buffer, numero de rondas, min. microsegundos productor, max. microsegundos productor, min. microsegundos consumidor, max. microsegundos consumidor

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Abril, 2024
