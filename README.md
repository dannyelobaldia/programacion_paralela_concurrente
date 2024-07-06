# concurrente24a-dannyel-obaldia

Repositorio personal para el curso de Paralela y Concurrente.

## Tabla de contenidos

1. [Ejemplos](#ejemplos)
2. [Ejecicios](#ejercicios)
3. [Tareas](#tareas)
4. [Glosario](#glosario)
5. [Creditos](#creditos)

## Ejemplos

* Pthreads
  * [1. Hello](./ejemplos/pthreads/hello/)
  * [2. Hello_w](./ejemplos/pthreads/hello_w/)
  * [3. Hello_iw_pri](./ejemplos/pthreads/hello_iw_pri/)
  * [4. Hello_iw_shr](./ejemplos/pthreads/hello_iw_shr/)
  * [5. Hello_order_busywait](./ejemplos/pthreads/hello_order_busywait/)
  * [6. Race_position](./ejemplos/pthreads/race_position/)
  * [7. Hello_order_semaphor](./ejemplos/pthreads/hello_order_semaphor/)
  * [8. Hello_order_cond_safe](./ejemplos/pthreads/hello_order_cond_safe/)
  * [9. Prod_cons_bound](./ejemplos/pthreads/prod_cons_bound/)
  * [10. Prod_cons_unbound](./ejemplos/pthreads/prod_cons_unbound/)
* Taskc
  * [11. Execution_paths](./ejemplos/taskc/execution_paths/)
  * [13. For_count](./ejemplos/taskc/for_count/)
  * [14. Signaling](./ejemplos/taskc/signaling/)
  * [15. Rendezvous](./ejemplos/taskc/rendezvous/)
  * [16. Sem_mutex](./ejemplos/taskc/sem_mutex/)
  * [17. Sem_mutex_sim](./ejemplos/taskc/sem_mutex_sym/)
  * [18. Multiplex](./ejemplos/taskc/multiplex/)
  * [19. Sem_barrier](./ejemplos/taskc/sem_barrier/)
  * [20. Sem_barrier_reusable](./ejemplos/taskc/sem_barrier_reusable/)
  * [21. Relay_race](./ejemplos/taskc/relay_race/)
  * [22. Mist_cond_var](./ejemplos/taskc/mist_cond_var/)
  * [23. Dining_philosophers](./ejemplos/taskc/dining_philosophers/)
  * [24. Readers_writers](./ejemplos/taskc/readers_writers/)
  * [25. Readers_writers_rwlock](./ejemplos/taskc/readers_writers_rwlock/)
  * [26. Reentrant_rand](./ejemplos/taskc/reentrant_rand/)
  * [31. Fence_profiling](./ejemplos/taskc/fence_profiling/)
* OpenMP
  * [34. Hello_w](./ejemplos/openmp/hello_w/)
  * [35. Parallel_for](./ejemplos/openmp/parallel_for/)
  * [36. Several_for](./ejemplos/openmp/several_for/)
  * [37. Schedule](./ejemplos/openmp/schedule/)
  * [38. Runtime_schedule](./ejemplos/openmp/runtime_schedule/)
  * [39. Average_mutex](./ejemplos/openmp/average_mutex/)
  * [40. Average_private](./ejemplos/openmp/average_private/)
  * [41. Average_atomic](./ejemplos/openmp/average_atomic/)
  * [42. Average_reduction](./ejemplos/openmp/average_reduction/)
* MPI
  * [44. Hello](./ejemplos/mpi/hello/)
  * [45. Hello_hybrid](./ejemplos/mpi/hello_hybrid/)
  * [46. Hybrid_distr_arg](./ejemplos/mpi/hybrid_distr_arg/)
  * [47. Send_recv_ord_sem](./ejemplos/mpi/send_recv_ord_sem/)
  * [48. Send_recv_ord_itm](./ejemplos/mpi/send_recv_ord_itm/)
  * [49. Send_recv_urd](./ejemplos/mpi/send_recv_urd/)
  * [50. Stdin_serdrecv](./ejemplos/mpi/stdin_sendrecv/)
  * [51. Relay_race_dist](./ejemplos/mpi/relay_race_dist/)
  * [52. Stdin_bcast](./ejemplos/mpi/stdin_bcast/)
  * [53. Lucky_number_reduce](./ejemplos/mpi/lucky_number_reduce/)
  * [54. Lucky_number_who](./ejemplos/mpi/lucky_number_who/)

## Ejercicios

* [6. Grandma_lottery](./ejercicios/grandma_lottery/)
* [8. Team_shot_put](./ejercicios/team_shot_put/)
* [11. Std_thread_cpp](./ejercicios/std_thread_cpp/)
* [12. Delayed_busy_wait](./ejercicios/delayed_busy_wait/)
* [13. Birthday_pinata](./ejercicios/birthday_pinata/)
* [14. Hello_order_semaphor2](./ejercicios/hello_order_semaphor2/)
* [17. Prod_cons_bound_mod](./ejercicios/prod_cons_bound_mod/)
* [18. Prod_cons_unbound_trace](./ejercicios/prod_cons_unbound_trace/)
* [22. Create_threads_pri](./ejercicios/pr)
* [24. Network_simul_packet_loss](./ejercicios/network_simul_packet_loss/)
* [25. Network_simul_packet_loss2](./ejercicios/network_simul_packet_loss2/)
* [26. Network_simul_producers](./ejercicios/network_simul_producers/)
* [29. Signaling_3](./ejercicios/signaling_3/)
* [30. Signaling_2](./ejercicios/signaling_w/)
* [31. Chess_vous](./ejercicios/chess_vous/)
* [32. Relay_race_order_effect](./ejercicios/relay_race_order_effect/)

## Tareas

* [1. Goldbach Serial](./tareas/goldbach_serial/)
* [2. Goldbach Pthread](./tareas/goldbach_thread)
* [3. Goldbach Optimized](./tareas/goldbach_optimized/)
* [4. Goldbach Omp Mpi](./tareas/goldbach_omp_mpi/)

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

    >Elemento de control de concurrencia que permite la sincronizacion de los hilos
    >haciendo que tengan que esperar en una seccion del codigo hasta que todos los
    >hilos que se estan ejecutando se encuentren alli, para seguir con el resto de
    >la ejecucion. Se puede usar como analogia la aguja que detiene el paso de una
    >via de tren, que detiene a todos y se abre unicamente hasta que todos los carros
    >esperados (aqui flaquea la analogia) estan esperando a que suba la aguja.

* Variable de condicion

    >Es un elemento que permite el control de concurrencia indicando si se puede
    >o no pasar a una seccion de codigo, esto para un hilo. Un hilo pregunta a
    >la variable de condicion si tiene permitido o no pasar a la siguiente
    >seccion de codigo. Sirve para evitar que dos o mas hilos esten en una misma
    >seccion de codigo al mismo tiempo.

* Candado de lectura y escritura

    >Es una estructura de control de concurrencia que permite la lectura de una
    >variable por varios hilos para vez, pero que bloquea el acceso a esta
    >variable cuando un hilo necesita escribir en ella, haciendo que los demas
    >hilos tengan que esperar solo a la escritura, pero que la lectura no genere
    >control de concurrencia innecesario.

* Descomposicion

    >Se refiere al proceso de realizacion de tareas en que, para realizar una
    >tarea grande, esta se descompone en tareas de menos peso que sean mas
    >faciles de resolver y manejar. Descomponer una tarea permite completarla
    >de forma mas sencilla que si se tomara toda la tarea como una sola. Ademas,
    >en el contexto de concurrencia, esto implica que las tareas de menor peso
    >se pueden dividir entre varios hilos, aumentando la velocidad en la que
    >se puede terminar una tarea.

* Mapeo

    >Es la manera en la que se distribuyen diferentes tareas entre diversos hilos.
    >Existen mapeo por bloque, dinamico, entre otros, que distribuyen de forma
    >diferente la carga dependiendo de los requerimientos del programa, algunos
    >siendo mas eficientes que otros a la hora de repartir trabajo con cargas
    >similares.

* Incremento de velocidad

    >Es un valor dado al realizar una operacion de division de un tiempo de
    >ejecucion viejo entre uno nuevo, para ver cuantas "veces" es mas veloz un
    >programa que otro. Se utiliza principalmente a la hora de realizar mejoras
    >en el codigo de programas para comprobar que haya una ganancia en velocidad
    >respecto a la implementacion no optimizada.

* Comunicacion punto a punto entre procesos

    >Forma en la que especificamente dos procesos se pueden comunicar entre ellos
    >de forma directa para compartir informacion. Necesariamente debe ser directo
    >pues se establece una relacion entre los dos procesos.

* Comunicacion colectiva entre procesos

    >Puede involucrar varios procesos e incurre en la comunicacion y distribucion
    >de informacion entre varios procesos, ya sea con un intermediario o entre
    >todos ellos directamente.

* Reduccion

    >Proceso mediante el cual, en concurrencia, se puede realizar una operacion
    >de forma sencilla y rapida en la que se comunican todos los hilos o procesos
    >que trabajan de forma paralela para realizar una operacion sencilla para el
    >computador, reduciendo una comunicacion y operacion posiblemente larga de
    >programar y realizar en pocas lineas de codigo.

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Marzo, 2024
