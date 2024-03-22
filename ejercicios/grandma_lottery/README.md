# Ejercicio #6: grandma_lottery

## Enunciado

Una adorable abuelita juega todos los domingos lotería. Como es peligroso que ella salga de casa, envía a sus dos nietos a comprar un par de pedacitos a vendedores diferentes para incrementar la suerte. Ella siempre juega a "gallo tapado", es decir, sin saber el número que le venden. Sin embargo, cuando sus nietos llegan a la casa, por su cansado estado de la vista ella les tiene que preguntar el número que los vendedores le dieron a cada uno.

Modele la situación anterior, con la abuela como el hilo principal, y los dos nietos como dos hilos secundarios. Los nietos generan un número pseudoaleatorio para representar la compra de la fracción de lotería. La espera de la abuela del regreso a casa de los dos nietos es representado por su join. Los nietos comunican a la abuela los números obtenidos a través del valor de retorno de la rutina secundaria. Indague en la documentación de Pthreads cómo este valor es recuperado por pthread_join(). Implemente dos variantes en que los nietos comunican este valor a la abuela:

    Retornan la dirección de memoria de la variable que tiene el número comprado.

    Retornan el número comprado como una falsa dirección de memoria.

Utilice las herramientas de análisis dinámico de código para determinar cuál de las dos variantes anteriores produce el resultado correcto.

Recuerde revisar que su solución no haga mal uso de la memoria ni la concurrencia, y de apegarse a la covención de estilos. Si usa rand(), el linter advertirá de que este procedimiento no es reentrante. Puede usar el procedimiento rand_r() cuya documentación puede obtener en la línea de comandos con man rand_r.

## Compilado y uso

Utilice los comandos de Make en la consola de comandos, abierta dentro de la carpeta [grandma_lottery](./), para ejecutar el programa.

    make clean
    make
    make run

El resultado 1 corresponde al resultado real de la loteria elegida, y el resultado 2 corresponde al enviado como falsa direccion de memoria.

El resultado falso corresponde al siguiente segmento de codigo:

    void* generate_rand() {
        int64_t value_is = random_between(1, 99);  // random value

        int64_t *value;  // declare value pointer
        value =(int64_t*) malloc(sizeof(int64_t));  // allocate memory for int
        *value = value_is;  // save result in dynamic memory
        pthread_exit(value);  // return value to thread
    }  // end generate_rand

Un ejemplo de ejecucion es el siguiente:

    $ make clean
    rm -rf bin/ build/ doc/
    $ make
    mkdir -p build/
    gcc -c -Wall -Wextra -g -std=c17 -Isrc -MMD src/grandma_lottery.c -o build/grandma_lottery.o
    mkdir -p bin/
    gcc -Wall -Wextra -g -Isrc build/grandma_lottery.o -o bin/grandma_lottery
    $ make run
    bin/grandma_lottery
    La loteria del nieto 1 es 16.
    La loteria del nieto 2 es 89.

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Marzo, 2024
