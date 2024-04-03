// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0
#ifndef GOLDBACH_SERIAL_H
#define GOLDBACH_SERIAL_H

// HEADERS
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>
#include <errno.h>
#include <string.h>

// FILE HEADERS
#include "array.h"
#include "goldbach_array.h"

// DEFINITIONS

/**
 * @brief Read the numbers from stdinput.
 * @param array Reference to array to save the read numbers.
 * @param num_total_out Integer outside of function to save number total.
 * @return EXIT_SUCCESS or EXIT_FAILURE.
*/
int64_t read_numbers(array_t* array, int64_t *num_total_out);

/**
 * @brief Calculate the sums of a number.
 * @param num Reference to number_t number.
 * @param sum_total_out Integer outside of function to save sum total.
 * @return EXIT_SUCCESS or EXIT_FAILURE.
*/
int64_t calculate_sums(number_t* num, int64_t *sum_total_out);

/**
 * @brief Function to print all the results with appropiate syntax.
 * @param num_total Integer number of total numbers read.
 * @param sum_total Integer number of total of sums found.
 * @param all_numbers Array of all the numbers read.
 * @return NULL.
*/
void* print_all(int64_t num_total, int64_t sum_total, number_t* all_numbers);

#endif  // GOLDBACH_SERIAL_H
