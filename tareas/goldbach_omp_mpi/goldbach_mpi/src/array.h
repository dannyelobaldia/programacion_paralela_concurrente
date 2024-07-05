// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0
// Adapted from class by Alberto Rojas Salazar <alberto.rojassalazar@ucr.ac.cr>
#ifndef ARRAY_H
#define ARRAY_H

#include <stdint.h>
#include <stdlib.h>

/**
 * @brief Struct for the numbers of a 2 or 3 number sum.
*/
typedef struct sum {
  int64_t num1;  //< First integer of the sum.
  int64_t num2;  //< Second integer of the sum.
  int64_t num3;  //< Third integer of the sum. For even numbers is 0.
} sum_t;

/**
 * @brief Struct for a number and it's corresponding array.
*/
typedef struct number {
  int64_t number;      //< Integer number.
  int64_t capacity;    //< Integer capacity of elements in the array sums.
  int64_t sum_total;  //< Integer total of sums found and added to the array.
  sum_t* sums;         //< Array of sums found for the number.
} number_t;

// DEFINITIONS

/**
 * @brief Initializer for the array. C++ constructor equivalent.
 * @param array Array of number_t to be initialized.
 * @return EXIT_SUCCESS.
*/
int init_array(number_t* array);

/**
 * @brief Function to add an element to the array, in this case to add a sum.
 * @param array Array of number_t to be added an element to.
 * @param num1 First integer of the sum.
 * @param num2 Second integer of the sum.
 * @param num3 Third integer of the sum.
 * @return EXIT_SUCCESS or EXIT_FAILURE.
*/
int add(number_t* array, int64_t num1, int64_t num2,
 int64_t num3);

/**
 * @brief Copy an array of sums into an number_t array
 * @param sums Array of sums to be copied
 * @param array Array to copy the sums to
 * @param size Size of the sums array
 */
int add_sums(sum_t* sums, number_t* array, int size);

 /**
  * @brief Finalization function for the array. C++ destructor equivalent.
  * @param array Array of number_t to be destroyed.
  * @return EXIT_SUCCESS.
 */
int destroy_array(number_t* array);

#endif  // ARRAY_H
