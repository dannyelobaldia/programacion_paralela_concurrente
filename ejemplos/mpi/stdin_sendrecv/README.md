# 5.5. Lectura distribuida

Ejemplo 50. Lectura distribuida de la entrada estándar [stdin_sendrecv]

Modifique la solución de la Ejemplo 49 (send_recv_urd) para que:

    1. Los procesos lean un arreglo de números en la entrada estándar con los cuales trabajar. Luego cada proceso imprime los números que leyó en la salida estándar.

    2. Haga las correcciones para que todos los procesos tengan y puedan efectivamente imprimir el arreglo.

    3. Los procesos reporten en la salida estándar la cantidad de segundos en que tarda su ejecución.

Extraido literalmente de: <http://jeisson.work/concurrente/2022b/material/>
