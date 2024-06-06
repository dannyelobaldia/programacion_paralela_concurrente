// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0
// Adapted from class by Alberto Rojas Salazar <alberto.rojassalazar@ucr.ac.cr>

#include "goldbach_array.h"

// DEFINITIONS

/**
 * @brief Function to increase capacity of array.
 * @param array The array to be increased.
 * @return EXIT_SUCCESS or EXIT_FAILURE.
*/
int increase_capacity_g(array_t* array);

int init_array_g(array_t* array) {
  array->capacity = 0;
  array->quantity = 0;
  array->numbers = NULL;

  return EXIT_SUCCESS;
}

int add_g(array_t* array, number_t* number) {
  if (array->quantity == array->capacity) {
    if (increase_capacity_g(array) != EXIT_SUCCESS) {
      return EXIT_FAILURE;
    }
  }
  array->numbers[array->quantity] = *number;
  array->quantity++;
  return EXIT_SUCCESS;
}

int increase_capacity_g(array_t* array) {
  if (array->capacity == 0) {
    // cast to number_t* cuz calloc returns void*
    array->numbers = (number_t*) calloc(10, sizeof(number_t));
    array->capacity = 10;
  } else {
    int64_t new_capacity = array->capacity * 10;
    number_t* new_array = realloc(array->numbers
      , new_capacity * sizeof(number_t));
    if (new_array == NULL) {
      return EXIT_FAILURE;
    }
    array->capacity = new_capacity;
    array->numbers = new_array;
  }
    return EXIT_SUCCESS;
}

int destroy_array_g(array_t* array) {
  for (int i = 0; i < array->quantity; i++) {
      destroy_array(&array->numbers[i]);
  }
  free(array->numbers);
  array->numbers = NULL;
  array->quantity = 0;
  array->capacity = 0;

  return EXIT_SUCCESS;
}
