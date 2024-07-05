// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0
// Adapted from class by Alberto Rojas Salazar <alberto.rojassalazar@ucr.ac.cr>
#ifndef GOLDBACH_ARRAY_H
#define GOLDBACH_ARRAY_H

#include <stdint.h>
#include <stdlib.h>

#include "array.h"

/**
 * @brief Struct for an array of number_t*
*/
typedef struct array {
  int64_t quantity;    //< Integer quantity in the array
  int64_t capacity;    //< Integer capacity of elements in the array all_numbers
  number_t* numbers;   //< Array of numbers.
} array_t;

// DEFINITIONS

/**
 * @brief Initializer for the array. C++ constructor equivalent.
 * @param array Array of array_t to be initialized.
 * @return EXIT_SUCCESS.
*/
int init_array_g(array_t* array);

/**
 * @brief Function to add an element to the array, in this case to add a number.
 * @param array Array to be added an element to.
 * @param number number_t number to add to the array.
 * @return EXIT_SUCCESS or EXIT_FAILURE.
*/
int add_g(array_t* array, number_t* number);

 /**
  * @brief Finalization function for the array. C++ destructor equivalent.
  * @param array Array to be destroyed.
  * @return EXIT_SUCCESS.
 */
int destroy_array_g(array_t* array);

#endif  // GOLDBACH_ARRAY_H
