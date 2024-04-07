# Ejercicio 12 [delayed_busy_wait]

Espera activa con retraso. ¿Se corrige el problema de la espera activa si en lugar de tener un ciclo vacío, se espera un cierto tiempo? Copie su carpeta ejemplos/pthreads/hello_order_busywait a ejercicios/pthreads/delayed_busy_wait. Permita que el usuario pueda invocar su programa dos argumentos de línea de comandos: la cantidad de hilos a crear, y la cantidad de microsegundos a esperar cuando no es el turno del hilo de ejecución.

Espera activa con retraso constante. Si no es el turno de un hilo, éste espera una cantidad constante de microsegundos, algo como:

``` c
// Constant delayed busy waiting: wait until it is my turn
while (next_thread < my_thread_id) {
 usleep(delay);
}
```

Recuerde probar la calidad de su código (sanitizers, linter). Luego ejecute al menos tres veces su solución (sin sanitizers) con la cantidad máxima de hilos de ejecución que su sistema operativo le permite crear y una espera de 50µs. Escriba en el readme.md del ejercicio la mayor de las duraciones que obtuvo de sus corridas. ¿Hubo una mejora de la espera constante respecto a la espera activa pura?

Espera activa con retraso pseudoaleatorio. Altere su solución al ejercicio para que en lugar de esperar exactamente la cantidad de microsegundos indicada por el usuario, espere por una cantidad pseudoaleatoria de microsegundos cuyo límite es el número indicado por el usuario en el segundo argumento de línea de comandos. Sugerencia: puede usar compilación condicional para implementar esta variación. La espera varía en cada iteración del ciclo de espera activa, algo como:

``` c
// Random delayed busy waiting: wait until it is my turn
while (next_thread < my_thread_id) {
 const unsigned my_delay = rand_r(&my_seed) % max_delay;
 usleep(my_delay);
}
```

Ejecute al menos tres veces su solución pseudoaleatoria con la cantidad máxima de hilos y un máximo de espera de 50µs. Tome la mayor de las duraciones. ¿Hubo una mejora de la espera pseudoaleatoria respecto a la espera constante?

Comparación de las esperas. ¿Mejora el tiempo de ejecución de los dos tipos de esperas (constante y pseudoaleatoria) si disminuye o incrementa la espera máxima de los hilos? Haga al menos un par de ejecuciones con al menos los siguientes tiempos de espera:

``` plaintext
    1µs

    5µs

    25µs

    50µs

    75µs

    100µs
```

Sugerencia: si hay varios compañeros(as) trabajando el mismo ejercicio en el laboratorio, escojan tiempos diferentes y compartan los resultados. Pueden crear una gráfica en un documento compartido. Agreguen más tiempos de ejecución si hay más de 6 integrantes.

Cree una gráfica donde el eje-x son las duraciones dadas por argumento al programa. El eje-y son los tiempos de ejecución de los programas. El gráfico tendrá dos series, una para la espera constante y otra para la espera pseudoaleatoria.

Agregue la gráfica al readme.md del ejercicio y una discusión de a lo sumo dos párrafos. Indique cuál fue el mejor tiempo máximo de espera obtenido y los efectos de disminuir o incrementarlo. Conjeture y trate de explicar por qué ocurre este comportamiento. Finalmente indique si la espera activa con retraso es una solución óptima, y en caso negativo, provea una idea que pueda lograr este ideal.

## Resultados

El mejor resultado fue, en promedio, el tiempo de espera de 75µs. Generalmente, entre mayor tiempo de espera, mejor redimiento posee el programa. Nuestros resultados no son concluyentes, ya que nuestras mediciones a 100µs tuvieron un dato posiblemente excepcional el cual altero el promedio. Se puede esperar que con una serie de pruebas mas grande el promedio de tiempo a 100µs disminuya. Este efecto se da gracias a que el while que verifica la finalizacion del proceso deja de repetirse tantas veces, menos entre mas microsegundos espere.

Este metodo de solucionar las paradas activas no puede ser el mas apropiado ya que, igual que la espera activa, este requiere tiempo dentro del procesador, lo cual retrasa la ejecucion de otros hilos. Debe de existir una manera de "patear" al hilo en caso de no ser el apropiado sin tener que estar dentro del procesador, reduciendo el tiempo que los otros hilos tienen que estar en espera.

### Individuales

![1µs](./graphs/1.png)

![5µs](./graphs/5.png)

![25µs](./graphs/25.png)

![50µs](./graphs/50.png)

![75µs](./graphs/75.png)

![100µs](./graphs/100.png)

### Promedio

![promedio](./graphs/promedios.png)

## Creditos

Erick Sibaja Li B36655

Dannyel Obaldia Cordero C05588
