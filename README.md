# concurrente24a-dannyel-obaldia

Repositorio personal para el curso de Paralela y Concurrente.

## Tabla de contenidos

1. [Ejemplos](#ejemplos)
2. [Ejecicios](#ejercicios)
3. [Tareas](#tareas)
4. [Glosario](#glosario)
5. [Creditos](#creditos)

## Ejemplos

1. [Hello](./ejemplos/pthreads/hello/)
2. [Hello_w](./ejemplos/pthreads/hello_w/)
3. [Hello_iw_pri](./ejemplos/pthreads/hello_iw_pri/)
4. [Hello_iw_shr](./ejemplos/pthreads/hello_iw_shr/)
5. [Hello_order_busywait](./ejemplos/pthreads/hello_order_busywait/)
6. [Race_position](./ejemplos/pthreads/race_position/)
7. [Hello_order_semaphor](./ejemplos/pthreads/hello_order_semaphor/)
8. [Hello_order_cond_safe](./ejemplos/pthreads/hello_order_cond_safe/)
9. [Prod_cons_bound](./ejemplos/pthreads/prod_cons_bound/)
10. [Prod_cons_unbound](./ejemplos/pthreads/prod_cons_unbound/)

## Ejercicios

1. [Grandma_lottery](./ejercicios/grandma_lottery/)
2. [Team_shot_put](./ejercicios/team_shot_put/)
3. [Std_thread_cpp](./ejercicios/std_thread_cpp/)
4. [Delayed_busy_wait](./ejercicios/delayed_busy_wait/)
5. [Birthday_pinata](./ejercicios/birthday_pinata/)
6. [Hello_order_semaphor2](./ejercicios/hello_order_semaphor2/)
7. [Prod_cons_bound_mod](./ejercicios/prod_cons_bound_mod/)
8. [Prod_cons_unbound_trace](./ejercicios/prod_cons_unbound_trace/)

## Tareas

1. [Goldbach Serial](./tareas/goldbach_serial/)

## Glosario

* Programacion serial:

    >Programacion realizada con tareas en serie o secuencia ordenada.

* Programacion concurrente:

    >Programacion en la que tareas se pueden completar por partes intercaladas y
    >subdivididas.

* Programacion paralela:

    >Programacion con tareas que se realizan varias a la vez, en "paralelo".

* Concurrencia de tareas

    >Tareas que ocurren en un mismo periodo de tiempo. Trata la separacion de
    >asuntos a diferentes ejecutantes.

* Paralelismo de datos

    >Una tarea se puede dividir en subtareas que se pueden ejecutar en paralelo.
    >Sirve para la mejora de rendimiento.

* Hilo de ejecucion

    >Arreglo de valores que el sistema operativo carga en la CPU y permiten
    >ejecutar codigo en ella. El hilo u orden de una tarea por si misma.

* Indeterminismo

    >Es lo que sucede cuando se ejecutan instrucciones concurrentes y
    >no se puede prececir el orden en que se ejecutaran.

* Memoria privada y compartida

    >Memoria privada es la que puede acceder unicamente un hilo o proceso, la
    >compartida puede ser accesada por varios hilos/procesos.

* Espera activa

    >Espera de un hilo con el procesador activo a otro que no ha terminado de
    >ejecutarse, en vez de esperar "dormido" a que suceda un evento".

* Condicion de carrera

    >Cuando dos hilos intentan acceder un mismo lugar en la memoria y "chocan".
    >Formalmente: Modificacion concurrente de memoria compartida.

* Control de concurrencia

    >Ordenamiento de ejecucion de un proceso por dos hilos en el mismo espacio
    >en memoria a la vez, evitando que se intercalen entre >ellos. "El primero
    >que llega se ejecuta hasta el final y luego da paso al siguiente".

* Seguridad condicional

    >Evitar el control de la concurrencia utilizando memoria. El acceso a los
    >datos compartidos se protege de condiciones de carrera.

* Exclusion mutua

    >Solo un hilo ejecutara un codigo dado a la vez, lo que se muestra como una
    >especie de cuello de botella en la que "pasa" un hilo a la vez. Esto no
    >asegura orden en la ejecucion, solo "exclusividad".

* Semaforo

    >Es una estructura que permite, despues de su creacion, unicamente incrementarlo
    >o decrementarlo, *signal* y *wait* respectivamente. El valor del semaforo,
    >si es positivo, indica la cantidad de hilos que se pueden decrementar sin
    >bloquear el semaforo, si es negativo indica cuantos hilos estan a la espera
    >del semaforo, y si esta en cero es que no hay ningun hilo esperando por el semaforo.

* Barrera

* Variable de condicion

* Candado de lectura y escritura

* Descomposicion

* Mapeo

* Incremento de velocidad

* Comunicacion punto a punto entre procesos

* Comunicacion colectiva entre procesos

* Reduccion

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Marzo, 2024
