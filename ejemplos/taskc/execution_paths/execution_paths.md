# execution_paths

[//]: # (Orden es que se ejecutan las lineas del pseudocodigo)

## 8, 9, 13

x := 5
print(5)
x := 7

Imprime 5 y x queda con 7

## 13, 8, 9

x := 7
x := 5
print(5)

Imprime 5 y x queda con 5

[//]: # (Orden es el que se intercalan "condicion de carrera")

## 8, 13, 9

x := 5
x := 7
print(7)

Imprime 7 y x queda con 7
