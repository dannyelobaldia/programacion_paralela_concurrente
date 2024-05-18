# Ejercicio 32 [relay_race_order_effect]

¿Afecta el orden de creación de los equipos el resultado de la carrera de relevos? Modifique su solución de la Section 3.2.6 para crear los equipos en orden inverso y compare los resultados de las ejecuciones. Sugerencia: no duplique el código, sino que utilice metaprogramación (#ifdef…​) para escoger en tiempo de compilación el orden de creación de los equipos.

## Respuesta

La modificacion se hizo directamente en el ejemplo [relay_race](../../ejemplos/taskc/relay_race/). En general, no hay un patron en el orden en que llegan los equipos cuando se crean normalmente. Al crearlos de forma invertida (los primeros jugadores de cada equipo de forma inversa, lo mismo luego para los ultimos jugadores o parejas) no se nota ninguna diferencia particular: sigue existiendo indeterminismo. Incluso creando primero a los jugadores que esperar la batuta y luego a los primeros jugadores, no hay ningun patron apreciable que sea diferente a los demas en el orden de llegada. Todas las formas son indeterministicas.

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Marzo, 2024
