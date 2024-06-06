# Golbach Serial

*Implementacion de un programa que calcula las sumas de Goldbach de diferentes numeros.*

## [REPORTE](./report/README.md)

## Indice de archivos

---

1. [Diseño](./design/README.md)
    1. [Diagrama de memoria (serial)](./design/memory_diagram.drawio.png)
    2. [Pseudocodigo](./design/goldbach_pthread.pseudo)
2. [Codigo fuente](./src/)
    1. [array.c](./src/array.c)
    2. [array.h](./src/array.h)
    3. [goldbach_array.c](./src/goldbach_array.c)
    4. [goldbach_array.h](./src/goldbach_array.h)
    5. [goldbach_pthread.c](./src/goldbach_pthread.c)
    6. [goldbach_pthread.h](./src/goldbach_pthread.h)
    7. [main.c](./src/main.c)
3. [Tests](./tests/)

## Indice del README

---

1. [Indice de archivos](#indice-de-archivos)
2. [Indice del README](#indice-del-readme)
3. [Descripcion](#descripcion)
4. [Manual de uso](#manual-de-uso)
    1. [Ejemplo de entrada y salida](#ejemplo-de-entrada-y-salida)
    2. [Ejecucion del programa](#ejecucion-del-programa)
    3. [Documentacion](#documentacion)
5. [Concurrencia](#concurrencia)
6. [Creditos](#creditos)

## Descripcion

---

La conjetura de Goldbach dice lo siguiente:

```plaintext
Para todo numero mayor que 5: 
    
    * Si es par, se puede escribir como la suma de dos numeros primos.

    * Si es impar, se puede escribir como la suma de tres numeros primos.
```

Este programa extrae los numeros que ingrese el usuario y realiza el analisis de todas las sumas de Goldbach, para luego imprimirlas en la salida.

Esta version del programa recurre a una implementacion concurrente en vez de serial, como la version anterior, para mejorar los tiempos de ejecucion en general.

## Manual de uso

---

Gracias a la herramienta *Make*, el compilado y ejecucion del programa es bastante sencillo.

### Ejemplo de entrada y salida

---

A continuacion hay un ejemplo de como se ve la entrada y salida de una ejecucion del programa:

```bash
$ make clean
rm -rf bin/ build/ doc/
$ make
mkdir -p build/
gcc -c -Wall -Wextra -g -std=c17 -Isrc -MMD src/array.c -o build/array.o
gcc -c -Wall -Wextra -g -std=c17 -Isrc -MMD src/goldbach_pthread.c -o build/goldbach_pthread.o
mkdir -p bin/
gcc -Wall -Wextra -g -Isrc build/array.o build/goldbach_pthread.o -o bin/goldbach_pthread 
$ ./bin/goldbach_pthread < ./test/test-personal/input033.txt  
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
```

El archivo [input033.txt](./tests/input033.txt) contiene lo siguiente:

```plaintext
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
```

Como puede notar, el programa tiene ciertas caracteristicas en la salida que corresponden a como se ingreso cada numero:

* Cada numero se imprime como entro, y luego la cantidad de sumas de Goldbach encontradas, con un tag NA si no se encontro ninguna.
* Cuando el numero es negativo: Se buscan todas las sumas de Goldbach para el numero positivo y se muestran esas sumas al lado.
  * Cuando el numero es par: se imprimen todas las sumas de Goldbach para numeros pares, o sea, de dos numeros.
  * Cuando el numero es impar: se imprimen todas las sumas de Goldbach para numeros impares, o sea, de tres numeros.

### Ejecucion del programa

---

Para compilar el programa, ejecute los siguientes comandos en la consola de comandos, abierta en la carpeta raiz [goldbach_serial](./):

```bash
$ make clean
rm -rf bin/ build/ doc/
$ make
mkdir -p build/
gcc -c -Wall -Wextra -g -std=c17 -Isrc -MMD src/array.c -o build/array.o
gcc -c -Wall -Wextra -g -std=c17 -Isrc -MMD src/goldbach_pthread.c -o build/goldbach_pthread.o
mkdir -p bin/
gcc -Wall -Wextra -g -Isrc build/array.o build/goldbach_pthread.o -o bin goldbach_pthread
```

Por las caracteristicas del programa, la forma de ejecutar el programa es pasando un archivo por entrada. La forma de hacerlo se muestra con el siguiente ejemplo:

```bash
$ ./bin/goldbach_pthread < ./tests/input001.txt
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
```

Esta version del programa permite pasar por argumento la cantidad de hilos a crear para distrubuir la carga de tareas. Si el argumento no se provee, usa la cantidad de nucleos del computador para ejecutarse. La forma de pasar el argumento es la siguiente (ejemplo con 50 hilos):

```bash
$ ./bin/goldbach_pthread 50 < ./tests/input001.txt
...
```

Con el comando Make tambien es posible pasar archivos como argumento:

```bash
$ make run <./tests/input001.txt
...
```

Para correr los casos de prueba y comparar los resultados, generando una salida dada por el programa icdiff, puede correr el siguiente comando:

```bash
$ make test
...
```

### Documentacion

---

La documentacion del programa se puede ver dentro del propio codigo, pero tambien puede generar una pagina web local en la que visualizar de manera mas grata las funciones y estructuras, gracias a la tecnologia de *Doxygen*.

Para generar la pagina web local, ejecute el siguiente comando en la consola, abierta en la [raiz del programa](./):

```bash
$ doxygen Doxyfile
...
```

Al ejectuar este comando se creata una carpeta doc en la raiz del programa, donde puede elegir las visualizacion en latex y html. La recomendacion es que busque y abra en un navegador el documento *index.html* y desde alli podra buscar el resto de la documentacion en la pagina.

## Concurrencia

---

Este programa toma la anterior implementacion serial del problema de Goldbach y la modifica para que sea concurrente, utilizando hilos para mejorar la eficiencia y eficacia del programa.

Para esta implementacion se realizaron cambios significativos en la funcionalidad del programa: Se utiliza una formula para determinar como repartir la carga de calculo de numeros entre la cantidad de hilos recibida o determinada y llama una funcion que cumple con el proposito de llamar la cantidad de veces requerida con los indices dados a la funcion que calcula las sumas de Goldbach.

La formula esta dada por:

```C
int64_t start(int64_t i, int64_t D, int64_t w) {
    return i * floor(D / w) + MIN(i, D % w);
}

int64_t finish(int64_t i, int64_t D, int64_t w) {
    return start(i+1, D, w);
}
```

Donde *i* es el numero indice del hilo, *D* es la cantidad total de carga (numeros por calcular) y *w* es la cantidad de hilos por crear.

Por ejemplo, con la version serial, el input *input020.txt* tarda en ejecutarse alrededor de 40 minutos (obtenido de una unica ejecucion por el tiempo que requiere, medido con la herramienta time que para tiempo real dio como duracion 39 minutos con 25,516 segundos). En cambio, al paralelizar el programa se obtiene un aumento de rendimiento de mas del 50% (dos ejecuciones del mismo input, medidos con la herramienta time, dieron tiempos reales de 14m32,037s y 12m33,489s). Para comprobar que la distribucion se realiza bien, se puede ver como se afectan los nucleos de la computadora con la herramienta de Ubuntu *System monitor*. En la version serial se utiliza un solo nucleo (hilo), mientras que con la version concurrente en ejecucion de todos los nucleos, se ve como todos se encuentran ejecutando codigo.

Este programa recurre a la seguridad condicional (*conditionally safe*) para evitar condiciones de carrera sobre la memoria. Cada espacio de memoria sirve a su propia ejecucion (calculo de numero) y no se sobreescriben entre ellos. La unica variable que utiliza control de concurrencia para evitar condiciones de carrera con un *mutex* es la variable sum_total, que todos los calculos sobreescriben para llevar el total de sumas encontradas.

## Creditos

---

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Abril, 2024
