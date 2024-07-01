# Reporte Tarea 03: goldbach_optimized

Este reporte consiste en las optimizaciones y pruebas realizadas en la tarea de Goldbach que se ha estado trabajando en el curso CI-0117 Programación Paralela y Concurrente de la Universidad de Costa Rica, primer ciclo 2024.

Las siguientes optimizaciones estan subdivididas segun el metodo segurido para optimizacion:

    Medir el rendimiento del código antes de realizar las modificaciones.

    Analizar el código para detectar las regiones críticas a optimizar (profiling).

    Hacer las modificaciones que se cree incrementarán el rendimiento en las regiones críticas.

    Asegurarse de que las modificaciones sean correctas (correr el programa o casos de prueba).

    Medir el rendimiento del código después de realizar las modificaciones y comparar para determinar si hubo una ganancia.

    Indiferentemente de si se incrementó o no el rendimiento, documentar las lecciones aprendidas, ya que servirán para otros desarrolladores que intenten optimizar la misma sección de código.

    Si es realmente requerido incrementar aún más el rendimiento, repetir desde el paso 2.

## Indice

1. [Optimización 1: Serial](#optimización-1-serial)
    1. [Paso 1.1](#paso-11)
    2. [Paso 1.2](#paso-12)
    3. [Paso 1.3](#paso-13)
    4. [Paso 1.4](#paso-14)
    5. [Paso 1.5](#paso-15)
2. [Optimización 2: Pthreads](#optimización-2-pthreads)
    1. [Paso 2.1](#paso-21)
    2. [Paso 2.2](#paso-22)
    3. [Paso 2.3](#paso-23)
    4. [Paso 2.4](#paso-24)
    5. [Paso 2.5](#paso-25)
3. [Optimización 3: Mapeo Dinámico](#optimización-3-mapeo-dinámico)
    1. [Paso 3.1](#paso-31)
    2. [Paso 3.2](#paso-32)
    3. [Paso 3.3](#paso-33)
    4. [Paso 3.4](#paso-34)
    5. [Paso 3.5](#paso-35)
4. [Comparación de optimizaciones](#comparación-de-optimizaciones)
5. [Grado de concurrencia](#grado-de-concurrencia)
6. [Creditos](#creditos)

## Optimización 1: Serial

### Paso 1.1

Se hizo la medición del rendimiento del programa goldbach_serial, corriendo la solución  [goldbach_pthread](../../goldbach_pthread/) con un hilo de ejecución. El [caso de prueba](../tests/input030.txt) utilizado para esta y todas las demás pruebas se compone de 64 repeticiones del número 99999 como un caso grande. Los resultados obtenidos arrojaron una duración de 19834,76 segundos.

![dur_serial](./images/dur_serial.png)

### Paso 1.2

Para el profiling en esta optimización se utilizó la herramienta ***callgrind*** junto con el visualizador ***KCachegrind***, que destacó la zona en la que más se concentraban las llamadas del programa.

![kcachegrind](./images/kchachegrind_result.png)

Como se puede ver brevemente en la ventanilla superior derecha, las llamadas más frecuentes se encontraron en la declaración de "*sum_of_primes*", una declaración de vital importancia para las operaciones del cálculo de las sumas de Goldbach. El exceso de tiempo se debe a un bucle sin condición de parada apropiada.

### Paso 1.3

Para solucionar este error, se implementó una técnica de dos punteros ***(two pointer technique)***, que utiliza dos punteros para realizar las búsquedas en el arreglo de primos. Uno empieza desde el índice 0 mientras el otro puntero empieza desde el último índice, y se van recorriendo hacia "adentro" hasta encontrarse y terminar de buscar más resultados. Esto, presumiblemente, soluciona los dos problemas planteados.

### Paso 1.4

Una vez realizada la implementación, se hicieron las pruebas correspondientes con el caso de prueba seleccionado, además de pruebas con sanitizadores (sanitizers) para comprobar que no existieran fugas provocadas por las modificaciones.

### Paso 1.5

La modificación con la técnica de dos punteros ***(two pointer technique)*** logró disminuir el tiempo de ejecución en gran medida, como muestran los siguientes resultados, producto de una prueba midiendo el tiempo de ejecución con el mismo caso anterior:

![dur_opt1](./images/dur_opt1.png)

El *speed up* o aumento de velocidad obtenido con esta optimización fue de aproximadamente 1106,39 veces, y la *efficiency* o eficiencia alcanzó las 138,30 veces, aproximadamente.

Este resultado se obtuvo corriendo de manera serial la solución con un único hilo de ejecución.

### Paso 1.6

Adelantando el resto del reporte, esta es posiblemente la optimización más importante realizada en el programa de Goldbach. La eficiencia que se obtiene de esta implementación es realmente significativa. Es bueno disponer de esta técnica de optimización en caso de que se requiera conseguir dos o más índices de un mismo arreglo a la vez, en vez de anidar  *for loops*.

## Optimización 2: Pthreads

Esta optimización se refiere a la implementación de hilos de ejecución y control de concurrencia para repartir la carga de trabajo entre varios hilos, también llamados "trabajadores". La solución ya fue realizada para la [tarea 02 goldbach_pthreads](../../goldbach_pthread/), por lo que se obvian algunos de los pasos del proceso de optimización recomendado.

### Paso 2.1

El punto de referencia para esta medición es la ya realizada medición de la solución serial sin optimizar.

### Paso 2.2

Este paso es obviado, pero vale la pena anotar que la motivación para realizarlo fue que la ejecución en un solo hilo es relativamente lenta, y la implementación de hilos, aparte de ser tema de estudio del curso al que pertenece este reporte, es una optimización útil, tomando en cuenta la gran cantidad de operaciones que el programa puede realizar.

### Paso 2.3

Implementación de hilos y control de concurrencia y paralelismo con pthreads.

### Paso 2.4

Se confirmó que el programa controla bien la concurrencia y no provoca ninguna fuga de memoria ni errores al ejecutarse normalmente.

### Paso 2.5

Bajo el mismo esquema que la optimización anterior, con la diferencia de que ahora se utilizan 8 hilos para realizar la comparación en la mejora de tiempo de ejecución, se realizaron tres pruebas de ejecución del programa con la nueva optimización y el mismo caso de prueba anteriormente utilizado. Los resultados fueron los siguientes:

![dur_opt2](./images/dur_opt2.png)

El *speed up* obtenido esta vez, respecto a la primer solución, fue de aproximadamente 5447,30 veces, y la *efficiency* de 680,91 veces.

### Paso 2.6

Como se anota en el punto 2.2, la implementación de concurrencia distribuye la carga entre más hilos de ejecución, lo que inherentemente significa un aumento en la velocidad a la que se realizan las cosas, igual que sucedería en la vida real al aumentar la cantidad de personas que pueden estar trabajando en un mismo proyecto. Con la misma analogía, una forma incorrecta de repartir la carga puede no sacar el máximo provecho de la distribución. De todas formas, la mejora, si bien no es tan grande como la anterior, es igual de significativa. Queda pendiente realizar una ejecución sin ya tener la mejora de la ***two pointer technique*** para comparar las diferencias entre ambas optimizaciones.

## Optimización 3: Mapeo dinámico

Para la solución de pthreads se había implementado una especie de mapeo, en ese caso *por bloque*, utilizando una fórmula para encontrar los índices correctos que asignar equitativamente entre todos los hilos de ejecución. El mapeo funciona de forma similar en el sentido de que es una forma de asignar la carga repartida, sin embargo, de esta forma la carga se va asignando conforme los hilos la pueden ir obteniendo, es decir, toman una asignación, y apenas la terminan se forman en una cola para obtener otra asignación, y así hasta que acaben.

### Paso 3.1

Para este paso se toman de referencia los resultados obtenidos en la [seccion 2](#optimización-2-pthreads).

### Paso 3.2

En este caso no se realiza profiling. En este caso es evidente que la implementación se va a realizar en donde se asigna la carga a los hilos de ejecución.

### Paso 3.3

Para la implementación de este mapeo dinámico, se optó por no seguir estrictamente el patrón productor-consumidor. Al tener un arreglo ya implementado con los números que se deben procesar, lo que se hace es crear una variable protegida por un mutex que se encargue de indicar qué índice del arreglo, mencionado anteriormente, va tomando cada hilo. En esta implementación se verifica después de obtener el número si es mayor que la cantidad de elementos del arreglo, lo que indica que puede terminar de ejecutarse. De esta forma, cada hilo va obteniendo su índice con control de concurrencia para evitar condiciones de carrera.

### Paso 3.4

En este caso, una vez más se utilizaron sanitizadores y otras herramientas para comprobar que la implementación no creara ningún problema a la hora de ejecutarse.

### Paso 3.5

Utilizando exactamente las mismas condiciones que las dos optimizaciones anteriores, se obtuvieron los siguientes resultados:

![dur_opt3](./images/dur_opt3.png)

El *speed up* obtenido respecto a la optimización 2 fue de aproximadamente 1,10, y la *efficiency* de apenas 0,13 veces. Aun así, en comparación con la versión serial, las veces obtenidas fueron 6005,15 y 750,64, respectivamente.

### Paso 3.6

De todas las optimizaciones realizadas, esta es posiblemente la que menos incremento en la eficiencia crea respecto a las anteriores. Aunque hay un aumento, la diferencia es pequeña. De todas formas, esto es de esperar, ya que la comparación está frente a otro tipo de mapeo que, en teoría, es un poco menos rápido que el dinámico, pero no excesivamente. En general, vale la pena realizar esta implementación. Es más elegante, práctica y cualquier ganancia de tiempo obtenida es apreciable.

## Comparación de optimizaciones

![duracion y aumento](./images/Duracion%20y%20Aumento%20de%20velocidad%20en%20optimizaciones.svg)

La gráfica anterior muestra, en escala logarítmica, una comparación entre la duración y el aumento de velocidad respecto a la primera solución serial del programa, para todas las optimizaciones realizadas. En azul se representa la duración de cada optimización, mientras que en rojo se muestra el aumento de velocidad o *speed up*.

La optimización que más impacta en el aumento de velocidad es la [optimización 2](#optimización-2-pthreads), que pasa de un aumento de velocidad de aproximadamente 1000 veces a casi 5500 veces. La suma entre la mejora del ***two pointer technique*** y además la implementación de hilos de ejecución hace que la velocidad aumente mucho. Incluso aunque se haya pasado de casi 20000 segundos a 18 segundos con la primera optimización, conseguir un resultado de 3 segundos es destacablemente rápido en comparación.

![eficiencia y aumento](./images/Eficiencia%20vs%20Aumento%20de%20velocidad%20en%20optimizaciones.svg)

En esta otra gráfica se puede observar una comparación entre el aumento de velocidad y la eficiencia obtenida por cada optimización. El primer detalle que salta a la vista es que el gran ganador en eficiencia es la primera optimización. Ambas líneas de la gráfica se intersectan debido a la cantidad de hilos de procesamiento, ya que la fórmula para el cálculo de la eficiencia es la siguiente:

$$
E = \frac{SpeedUp}{Workers} = \frac{T_{serial}}{T_{parallel} * W}
$$

Donde *w* es la cantidad de trabajadores o hilos de ejecución, lo que significa que la proporción de mejora en eficiencia es igual a la mejora en aumento de velocidad, lo que diferencia este resultado de las otras optimizaciones. En esta gráfica se puede apreciar mejor la diferencia tan grande que hay en el aumento de velocidad, pero también se puede apreciar que el aumento de velocidad no tiene por qué ir de la mano del aumento en la eficiencia. En general, la primera optimización es mucho más eficiente frente a la implementación de hilos, incluso con un mapeo más veloz.

El mayor problema de este programa se encontraba en lo poco eficiente que era la forma de calcular las sumas de números primos, y eso mismo se logra apreciar en los resultados de estas gráficas.

## Grado de concurrencia

![eficiencia y velocidad threads](./images/Eficiencia%20y%20Aumento%20de%20velocidad%20en%20cantidad%20de%20threads.svg)

La forma en la que se midió el grado de concurrencia fue utilizando la última solución de ***goldbach_optimized*** con diferentes cantidades de hilos, relativas a la cantidad de *CPUs* del computador utilizado para las pruebas, para analizar qué tanta eficiencia y velocidad se gana entre más hilos de ejecución estén trabajando.

Se puede observar en la gráfica cómo el aumento de velocidad alcanza su máximo utilizando 48 hilos de procesamiento, 4 veces la cantidad de *CPUs* del computador utilizado. Aun así, el aumento entre 12 y 48 hilos no es tan grande como el que hay entre 6 y 12. Además, probando con el máximo de hilos que permitió crear la máquina, 1545945597 hilos en total, el aumento de velocidad cayó en picado. De esto se puede obtener que realmente no hay tanta ventaja en aumento de velocidad entre más hilos de ejecución haya.

La línea de eficiencia muestra un patrón diferente. La mayor diferencia ganada se encuentra con 6 hilos de ejecución, bastantes menos que los que provocan el mayor aumento de velocidad. De 6 en adelante comienza a decaer la gráfica hasta llegar a una eficiencia de 0 entre más hilos se crean. Como se vio en la sección anterior, la eficiencia no va a la par del aumento de velocidad, porque depende de la cantidad de trabajadores.

Con esta gráfica en general queda claro que más hilos no significan mayor eficiencia, sino incluso al contrario. Un balance correcto entre aumento de velocidad y eficiencia se encuentra posiblemente entre los 6 y los 12 hilos de ejecución, por lo que no es necesario exagerar el uso de esta técnica para obtener resultados óptimos.

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Junio, 2024
