# Goldbach Serial Design

## UML

### Diagrama de distribucion de memoria

![Diagrama de memoria](./memory_diagram.drawio.png)

El diagrama anterior muestra la forma en la que esta distribuida la memoria del programa y el como estan constituidas las partes principales del programa.

* *goldbach_serial*: Es el programa principal, que se encarga de mantener los recursos y ejecutar las funciones que lleva a cabo el programa. Posee el array de numeros principal y las funciones para leer, calcular las sumas, calcular los primos para cada suma e imprimir en consola.
* *goldbach_array*: Es el programa encargado de gestionar el arreglo de numeros **number_t**. Contiene las funciones para inicializar, agregar y destruir el arreglo, ademas de la funcion privada para incrementar capacidad del arreglo.
  * **array_t**: Estructura que almacena el arreglo. Contiene la cantidad de elementos, la capacidad y el arreglo de numeros.
* *array*: Es el programa encargado de gestionar cada arreglo de sumas.
  * **number_t**: Estructura que almacena un numero y sus sumas respectivas en un arreglo. Contiene el numero, la capacidad y total de sumas en el arreglo de sumas, y el propio arreglo.
  * **sum_t**: Estructura que se compone de tres numeros enteros que representan los digitos de una suma.

## Pseudocodigo

> [Pseudocodigo](./glodbach_serial.pseudo)

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Marzo, 2024 \
>\
>Web para diagramas: [https://app.diagrams.net/](https://app.diagrams.net/)
