#include "arreglo.h"

//private definitions
int incrementar_capacidad(number_t* arreglo);

int ini_arreglo(number_t* arreglo) {
    arreglo->capacity = 0;
    arreglo->total_sums = 0;
    arreglo->sums = NULL;

    return EXIT_SUCCESS; 
}

int agregar(number_t* arreglo, int64_t num1, int64_t num2,
 int64_t num3) {
    if (arreglo->total_sums == arreglo->capacity) {
        if(incrementar_capacidad(arreglo) != EXIT_SUCCESS) {
            return EXIT_FAILURE;
        }
    }
    arreglo->sums[arreglo->total_sums].num1 = num1;
    arreglo->sums[arreglo->total_sums].num2 = num2;
    arreglo->sums[arreglo->total_sums].num3 = num3;
    arreglo->total_sums++;
    return EXIT_SUCCESS;
}

int incrementar_capacidad(number_t* arreglo){
    if (arreglo->capacity == 0) {
        arreglo->sums = (sum_t*) calloc(10, sizeof(sum_t)); // cast to sum_t* cuz calloc returns void*
        arreglo->capacity = 10; 
    } else {
        int64_t nueva_capacidad = arreglo->capacity * 10;
        sum_t* nuevo_arreglo = realloc(arreglo->sums
            , nueva_capacidad);
        if(nuevo_arreglo == NULL) {
            return EXIT_FAILURE;
        }
        arreglo->capacity = nueva_capacidad;
        arreglo->sums = nuevo_arreglo;
    }
    return EXIT_SUCCESS;
}

int destruir_arreglo(number_t* arreglo){
    free(arreglo->sums);
    arreglo->sums = NULL;
    arreglo->total_sums = 0;
    arreglo->capacity = 0;
    arreglo->number = 0;

    return EXIT_SUCCESS;
}