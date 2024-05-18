# Ejercicio 29 [signaling_3]

## Enunciado

Modifique los códigos de los hilos para que la instrucción a1 se ejecute siempre antes que la instrucción b1 y ésta siempre se ejecute antes que la instrucción c1. Este orden de ejecución puede abreviarse como a1 < b1 < c1.

```C
procedure main:
  create_thread(thread_a)
  create_thread(thread_b)
  create_thread(thread_c)
end procedure

procedure thread_a:
  statement a1
end procedure

procedure thread_b:
  statement b1
end procedure

procedure thread_c:
  statement c1
end procedure
```

Actualice la red de Petri para que el aviso se dé entre los tres hilos.

## Compilado y uso

Utilice los comandos de Make en la consola de comandos, abierta dentro de la carpeta [signaling_3](./), para ejecutar el programa.

```bash
    make clean
    make
    make run
```

## Creditos

>Estudiante: Dannyel Amir Obaldia Cordero \
>Carne estudiantil: C05588 \
>Correo: <dannyel.obaldia@ucr.ac.cr> \
>Abril, 2024
