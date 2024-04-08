# Ejercicio 14 [hello_order_semaphor2]

## Enunciado

Modifique su solución de Ejemplo 7 para inicializar todos los semáforos en 0. Luego haga que el hilo principal incremente el semáforo del hilo 0. ¿Produce el mismo resultado que su solución anterior?

¿Qué pasa si el hilo principal incrementa el semáforo del hilo 0 después de hacer su saludo Hello from main thread?

## Compilado y uso

Utilice los comandos de Make en la consola de comandos, abierta dentro de la carpeta [hello_order_semaphor2](./), para ejecutar el programa.

    make clean
    make
    make run

Por defecto, el programa corre con los hilos que permite su computadora. Si desea su propia cantidad de hilos, debe ingresar lo siguiente en la consola:

    ./bin/hello_order_semaphor2 a 

**a** siendo el numero de hilos que desea crear.

El resultado imprimira un saludo por hilo, en orden, y el saludo del hilo principal.

## Respuestas

>Modifique su solución de Ejemplo 7 para inicializar todos los semáforos en 0. Luego haga que el hilo principal incremente el semáforo del hilo 0. ¿Produce el mismo resultado que su solución anterior?

El resultado es exactamente el mismo. Es mas, se puede decir incluso que es mas intuitivo hacerlo de esta forma.

>¿Qué pasa si el hilo principal incrementa el semáforo del hilo 0 después de hacer su saludo Hello from main thread?

Si mantenemos la condicion de que todos los semaforos se inicialicen en cero, de esta forma siempre se imprimiria el saludo del hilo principal antes que los demas. La explicacion es sencilla: Estan los demas hilos en constante espera hasta que se le de luz verde a uno; como esto se hace despues del saludo del hilo principal, la salida va a quedar siempre ordenada.

Los cambios hechos para este ejercicio fueron los siguientes

Linea 59:
~~error = sem_init(&shared_data->can_greet [thread_number], 0, !thread_number);~~

    error = sem_init(&shared_data->can_greet [thread_number], 0, 0);

Linea 102 o 120 para parte 1 o 2 respectivamente

    sem_post(&shared_data->can_greet[0]);

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Marzo, 2024
