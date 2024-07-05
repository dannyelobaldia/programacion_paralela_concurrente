// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0
// Adapted from class by Alberto Rojas Salazar <alberto.rojassalazar@ucr.ac.cr>

#include "array.h"

// DEFINITIONS

/**
 * @brief Function to increase capacity of array.
 * @param array The array to be increased.
 * @return EXIT_SUCCESS or EXIT_FAILURE.
*/
int increase_capacity(number_t* array);

int init_array(number_t* array) {
    array->capacity = 0;
    array->sum_total = 0;
    array->sums = NULL;

    return EXIT_SUCCESS;
}

int add(number_t* array, int64_t num1, int64_t num2,
 int64_t num3) {
    if (array->sum_total == array->capacity) {
        if (increase_capacity(array) != EXIT_SUCCESS) {
            return EXIT_FAILURE;
        }
    }
    array->sums[array->sum_total].num1 = num1;
    array->sums[array->sum_total].num2 = num2;
    array->sums[array->sum_total].num3 = num3;
    array->sum_total++;
    return EXIT_SUCCESS;
}

int add_sums(sum_t* sums, number_t* array, int size) {
    int error = 0;
    while (array->capacity < size) {
        error = increase_capacity(array);
    }
    for (int i = 0; i < size; i++) {
        error = add(array, sums[i].num1, sums[i].num2, sums[i].num3);
    }
    free(sums);
    return error;
}

int increase_capacity(number_t* array) {
    if (array->capacity == 0) {
        // cast to sum_t* cuz calloc returns void*
        array->sums = (sum_t*) calloc(10, sizeof(sum_t));
        array->capacity = 10;
    } else {
        int64_t new_capacity = array->capacity * 10;
        sum_t* new_array = realloc(array->sums
            , new_capacity * sizeof(sum_t));
        if (new_array == NULL) {
            return EXIT_FAILURE;
        }
        array->capacity = new_capacity;
        array->sums = new_array;
    }
    return EXIT_SUCCESS;
}

int destroy_array(number_t* array) {
    free(array->sums);
    array->sums = NULL;
    array->sum_total = 0;
    array->capacity = 0;
    array->number = 0;

    return EXIT_SUCCESS;
}
