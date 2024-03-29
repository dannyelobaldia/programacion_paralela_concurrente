# Golbach Serial

*Implementacion de un programa que calcula las sumas de Goldbach de diferentes numeros.*

## Indice de archivos

1. [Diseño](./design/README.md)
    1. [Diagrama de flujo](./design/flow_diagram.png)
    2. [Diagrama de memoria](./design/memory_diagram.png)
    3. [Pseudocodigo](./design/glodbach_serial.pseudo)
2. [Codigo fuente](./src/)
    1. [array.c](./src/array.c)
    2. [array.h](./src/array.h)
    3. [goldbach_serial.c](./src/goldbach_serial.c)
    4. [goldbach_secial.h](./src/goldbach_serial.h)
3. [Tests](./test/)
    1. [test-small](./test/test-small/)
    2. [test-medium](./test/test-medium/)
    3. [test-personal](./test/test-personal/)

## Indice del README

1. [Indice de archivos](#indice-de-archivos)
2. [Indice del README](#indice-del-readme)
3. [Descripcion](#descripcion)
4. [Manual de uso](#manual-de-uso)
    1. [Ejemplo de entrada y salida](#ejemplo-de-entrada-y-salida)
    2. [Ejecucion del programa](#ejecucion-del-programa)
    3. [Documentacion](#documentacion)
5. [Creditos](#creditos)

## Descripcion

La conjetura de Goldbach dice lo siguiente:

    Para todo numero mayor que 5: 
        
        * Si es par, se puede escribir como la suma de dos numeros primos.

        * Si es impar, se puede escribir como la suma de tres numeros primos.

Este programa extrae los numeros que ingrese el usuario y realiza el analisis de todas las sumas de Goldbach, para luego imprimirlas en la salida.

## Manual de uso

Gracias a la herramienta *Make*, el compilado y ejecucion del programa es bastante sencillo.

### Ejemplo de entrada y salida

A continuacion hay un ejemplo de como se ve la entrada y salida de una ejecucion del programa:

    $ make clean
    rm -rf bin/ build/ doc/
    $ make
    mkdir -p build/
    gcc -c -Wall -Wextra -g -std=c17 -Isrc -MMD src/array.c -o build/array.o
    gcc -c -Wall -Wextra -g -std=c17 -Isrc -MMD src/goldbach_serial.c -o build/goldbach_serial.o
    mkdir -p bin/
    gcc -Wall -Wextra -g -Isrc build/array.o build/goldbach_serial.o -o bin/goldbach_serial 
    $ ./bin/goldbach_serial < ./test/test-personal/input033.txt  
    Total: 10 numbers 44 sums
    -1234: 25 sums: 3 + 1231, 5 + 1229, 11 + 1223, 17 + 1217, 41 + 1193, 47 + 1187, 53 + 1181, 71 + 1163, 83 + 1151, 131 + 1103, 137 + 1097, 173 + 1061, 251 + 983, 257 + 977, 263 + 971, 281 + 953, 293 + 941, 347 + 887, 353 + 881, 461 + 773, 491 + 743, 557 + 677, 587 + 647, 593 + 641, 617 + 617
    1: NA
    2: NA
    5: NA
    7: 1 sums
    9: 2 sums
    11: 2 sums
    17: 4 sums
    21: 5 sums
    -21: 5 sums: 2 + 2 + 17, 3 + 5 + 13, 3 + 7 + 11, 5 + 5 + 11, 7 + 7 + 7

El archivo [input033.txt](./test/test-personal/input033.txt) contiene lo siguiente:

    -1234
    1
    2
    5
    7
    9
    11
    17
    21
    -21

Como puede notar, el programa tiene ciertas caracteristicas en la salida que corresponden a como se ingreso cada numero:

* Cada numero se imprime como entro, y luego la cantidad de sumas de Goldbach encontradas, con un tag NA si no se encontro ninguna.
* Cuando el numero es negativo: Se buscan todas las sumas de Goldbach para el numero positivo y se muestran esas sumas al lado.
  * Cuando el numero es par: se imprimen todas las sumas de Goldbach para numeros pares, o sea, de dos numeros.
  * Cuando el numero es impar: se imprimen todas las sumas de Goldbach para numeros impares, o sea, de tres numeros.

### Ejecucion del programa

Para ejecutar compilar el programa, ejecute los siguientes comandos en la consola de comandos, abierta en la carpeta raiz [goldbach_serial](./):

    $ make clean
    rm -rf bin/ build/ doc/
    $ make
    mkdir -p build/
    gcc -c -Wall -Wextra -g -std=c17 -Isrc -MMD src/array.c -o build/array.o
    gcc -c -Wall -Wextra -g -std=c17 -Isrc -MMD src/goldbach_serial.c -o build/goldbach_serial.o
    mkdir -p bin/
    gcc -Wall -Wextra -g -Isrc build/array.o build/goldbach_serial.o -o bin goldbach_serial 

Por las caracteristicas del programa, la forma de ejecutar el programa es pasando un archivo por entrada. La forma de hacerlo se muestra con el siguient ejemplo:

    $ ./bin/goldbach_serial < ./test/test-small/input001.txt
    Total: 11 numbers 19 sums
    2: NA
    6: 1 sums
    7: 1 sums
    -8: 1 sums: 3 + 5
    -9: 2 sums: 2 + 2 + 5, 3 + 3 + 3
    10: 2 sums
    11: 2 sums
    12: 1 sums
    13: 2 sums
    -14: 2 sums: 3 + 11, 7 + 7
    -21: 5 sums: 2 + 2 + 17, 3 + 5 + 13, 3 + 7 + 11, 5 + 5 + 11, 7 + 7 + 7

En la carpeta [test](./test/) tiene varias carpetas con ejemplos de entradas que puede utilizar para probar el programa. De la misma forma, puede crear su propio input###.txt con la entrada que desee y correr el programa.

### Documentacion

La documentacion del programa se puede ver dentro del propio codigo, pero tambien puede generar una pagina web local en la que visualizar de manera mas grata las funciones y estructuras, gracias a la tecnologia de *Doxygen*.

Para generar la pagina web local, ejecute el siguiente comando en la consola, abierta en la [raiz del programa](./):

    $ doxygen Doxyfile

Al ejectuar este comando se creata una carpeta doc en la raiz del programa, donde puede elegir las visualizacion en latex y html. La recomendacion es que busque y abra en un navegador el documento *index.html* y desde alli podra buscar el resto de la documentacion en la pagina.

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Marzo, 2024
