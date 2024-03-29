# Goldbach Serial Design

## UML

### Diagrama de distribucion de memoria

![Diagrama de distribucion de memoria](./memory_diagram.png)

* Cuando hay una entrada invalida (caracter) se detecta en una subrutina de lectura y se lanza un mensaje de error antes de terminar la ejecucion.
* Para cada entrada de numeros validos se crea una estructura **number_t** que contiene el numero, la capacidad inicial del arreglo que contrendra las sumas de Goldbach posibles, el total de sumas de Goldbach y un arreglo con estructuras **sum_t** que contiene las sumas de Goldbach del numero correspondiente.
* Cada una de las estructuras **number_t** creadas se guarda en un array **number_t***, que contiene todos los numeros leidos.
* Dentro de cada arreglo de sumas **sum_t***, que pertenecen a cada numero correspondiente, se encuentran todas las sumas de Goldbach que se van encontrando.
* Cada elemento de una suma singular se guarda en una estructura **sum_t** que contiene tres numeros enteros. Como identificador, si un numero es par, el tercer numero de cada una de sus sumas es un 0 porque no se utiliza.

### Diagrama de flujo

![Diagrama de flujo](./flow_diagram.png)

* De nuevo, para cada elemento que no sea un numero entero, el programa lanza un error y termina la ejecucion.
* Para cualquier numero que se ingrese al programa, se sigue la estructua en el diagrama.
  * read_numbers: Subrutina encargada de leer los numeros, crear una estructura **number_t** para ese numero y guardarla en el array de todos los numeros.
  * calculate_sums: Subrutina que calcula las sumas para un numero dado. Guarda todas las sumas encontradas dentro de la estructura **sum_t** dentro del **number_t** de cada numero.
    * calculate_primes: Subrutina privada que llama calculate_sums para contar todos los numeros primos desde 2 hasta el numero en cuestion.
  * print_all: Subrutina encarga de la impresion de los numeros. Se encarga de gestionar el tipo de impresion de acuerdo a los parametros implicitos: numero positivo o negativo y si es par o impar. La salida de cada numero tiene una de las tres formas mostradas segun lo mostrado.

## Pseudocodigo

> [Pseudocodigo](./glodbach_serial.pseudo)

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Marzo, 2024 \
>\
>Web para diagramas: [https://app.diagrams.net/](https://app.diagrams.net/)
