#ifndef ARREGLO_H
#define ARREGLO_H

#include <stdint.h>
#include <stdlib.h>

typedef struct sum {
  int64_t num1;
  int64_t num2;
  int64_t num3;
} sum_t;

typedef struct number {
    int64_t number;
    int64_t capacity;
    int64_t total_sums;
    sum_t* sums;
} number_t;

//public definitions
int ini_arreglo(number_t* arreglo);            //equivale constructor
int agregar(number_t* arreglo, int64_t num1, int64_t num2,
 int64_t num3);
int destruir_arreglo(number_t* arreglo);       //equivale destructor

#endif // ARREGLO_H