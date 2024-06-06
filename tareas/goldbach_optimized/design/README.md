# Goldbach Serial Design

## UML

### Diagrama de distribucion de memoria

>Esta es la version desactualizada del diagrama de distribucion de memoria, para el programa hecho serialmente.

![Diagrama de memoria](./memory_diagram.drawio.png)

El diagrama anterior muestra la forma en la que esta distribuida la memoria del programa y el como estan constituidas las partes principales del programa.

* *goldbach_serial*: Es el programa principal, que se encarga de mantener los recursos y ejecutar las funciones que lleva a cabo el programa. Posee el array de numeros principal y las funciones para leer, calcular las sumas, calcular los primos para cada suma e imprimir en consola.
* *goldbach_array*: Es el programa encargado de gestionar el arreglo de numeros **number_t**. Contiene las funciones para inicializar, agregar y destruir el arreglo, ademas de la funcion privada para incrementar capacidad del arreglo.
  * **array_t**: Estructura que almacena el arreglo. Contiene la cantidad de elementos, la capacidad y el arreglo de numeros.
* *array*: Es el programa encargado de gestionar cada arreglo de sumas.
  * **number_t**: Estructura que almacena un numero y sus sumas respectivas en un arreglo. Contiene el numero, la capacidad y total de sumas en el arreglo de sumas, y el propio arreglo.
  * **sum_t**: Estructura que se compone de tres numeros enteros que representan los digitos de una suma.

### Diagrama de distribucion de memoria (actualizado)

![Diagrama de distrubucion de memoria actualizado](./memory_diagram_pthread.drawio.png)

En esta version se agregaron los nuevos datos y funciones que maneja goldbach_pthread (antes goldbach_serial).

* *start*: Funcion para calcular el indice donde debe iniciar a operar un determinado hilo.
* *finish*: Funcion para calcular el indice donde debe terminar de operar un determinado hilo.
* **shared_data**: Estructura que almacena la informacion compartida del programa. Incluye un mutex para total_sum que lleva el total de sumas encontradas en una ejecucion.
* **private_data**: Estructura que almacena informacion privada para cada hilo, con los indices de inicio y final para cada uno, y una referencia a shared_data.
* *create_threads*: Funcion para crear los hilos y ejecutarlos.
* *call_calculate_sums*: Funcion para llamar calculate_sums para los numeros entre los indices calculados para una distribucion optima de la carga ([mas informacion aqui](#diagrama-de-distribucion-de-hilos-ejemplo)).

### Diagrama de distribucion de hilos (ejemplo)

![Diagrama de distribucion de hilos](./thread_distribution.drawio.png)

Este diagrama representa como se distribuye la carga entre hilos, con un ejemplo en el que se pasa por argumento una cantidad de hilos de 2, y 3 numeros a calcular.

Para cada hilo se determina con las funciones start y finish los indices donde debe trabajar. Con un ciclo for se llama calculate_sum desde call_calculate sum, desde el indice de inicio hasta el final - 1 *(i < finish_i)*. Cada hilo crea los outputs, aunque contrario a lo que se aprecia en el diagrama, de la impresion se encarga otra funcion que extrae todo de un arreglo, es decir, los resultados son guardados en un arreglo por cada hilo (mismo arreglo con seguridad condicional).

## Pseudocodigo (actualizado)

> [Pseudocodigo](./glodbach_pthread.pseudo)

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Marzo, 2024 \
>\
>Web para diagramas: [https://app.diagrams.net/](https://app.diagrams.net/)
