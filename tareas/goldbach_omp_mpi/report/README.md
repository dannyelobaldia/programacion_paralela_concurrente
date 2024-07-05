# Reporte Tarea 04: goldbach_omp_mpi

Este reporte consiste en las implementaciones de OpenMP y MPI en la tarea de Goldbach que se ha estado trabajando en el curso CI-0117 Programación Paralela y Concurrente de la Universidad de Costa Rica, primer ciclo 2024.

Las optimizaciones se componen de la duracion de las pruebas implementadas y la comparacion de resultados.

## Indice

1. [Version Seria](#version-serial)
2. [Version OpenMP](#version-openmp)
3. [Version MPI](#version-mpi)
4. [Comparacion de optimizaciones](#comparación-de-optimizaciones)
    1. [Comparacion pthread vs OpenMP](#comparacion-pthread-vs-openmp)
5. [Creditos](#creditos)

## Version Serial

Esta es la primer version realizada del programa en forma serial. Esta se realizo con la version de [goldbach_pthread](../../goldbach_pthread/) con un hilo de ejecución. El [caso de prueba](../tests/input030.txt) utilizado para esta y todas las demás pruebas se compone de 64 repeticiones del número 99999 como un caso grande. Los resultados obtenidos arrojaron una duración de 19834,76 segundos.

![dur_serial](./images/dur_serial.png)

## Version OpenMP

Esta version de la tecnologia OpenMP se realiza sobre la anterior implementacion de [goldbach_pthread](../../goldbach_pthread/). Utilizando concurrencia declarativa, en este caso se logro reducir la cantidad de instrucciones realizadas por el programa anterior, disminuyendo considerablemente la longitud del codigo. Los resultados indican una duracion, utilizando los 8 nucleos disponibles en la maquina en la que se realiza la prueba, de 3,29 segundos.

![duracion omp](/tareas/goldbach_omp_mpi/report/images/dur_omp.png)

Respecto a la version serial, el incremento de velocidad o ***speed up*** logrado es de 6509,21 veces.

## Version MPI

La version de MPI para esta entrega se logro implementar con funcionalidad correcta utilizando solo dos procesos, el principal y uno secundario que se encarga de realizar una ejecucion similar a la de OpenMP, utilizando esta misma tecnologia para distribuir la carga dentro del proceso. Mientras que la intencion era poder distribuir la carga entre procesos por bloque, no se logro realizar la implementacion adecuada de esta distribucion, por lo que los resultados se excluyen de este reporte.

## Comparación de optimizaciones

![duracion y aumento](./images/Comparacion%20duracion%20vs%20incremento%20de%20velocidad.png)

La gráfica anterior muestra, en escala logarítmica, una comparación entre la duración y el aumento de velocidad respecto a la primera solución serial del programa, para todas las optimizaciones realizadas, en esta y la anterior entrega. En azul se representa la duración de cada optimización, mientras que en rojo se muestra el aumento de velocidad o *speed up*.

En esta comparacion se encuentra que la implementacion con la menor duracion y mayor incremento de velocidad es la ultima, hecha con OpenMP. La diferencia es muy poca respecto a la version dinamica o a la version pthread, y se puede teorizar que la causa de este incremento de velocidad es debido a la eliminacion de codigo lograda con la version OMP mencionada anteriormente.

### Comparacion pthread vs OpenMP

El incremento de velocidad ganado por OpenMP frente a la version pthread es de 1,11 veces. Este incremento de velocidad es bastante poco, y aunque se tenian expectativas de que la version OpenMP mas bien perdiera velocidad, los resultados muestran que, al contrario, hay una ligera ganancia en velocidad. La version de pthread del codigo contenia mucho mas codigo para realizar la ejecucion paralela que la forma declarativa OpenMP, pudiendo incluso elimiar algunas funciones que se volvieron innecesarias. Posiblemente la version de pthread se encuentra implementada ineficientemente, y por esto mismo existe una diferencia. De todas formas, en la practica ambas versiones se comportan de forma muy similar, variando los tiempos de ejecucion en ejecucion, en los que puede suceder que en algun momento se comporte mejor la version pthread.

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Junio, 2024
