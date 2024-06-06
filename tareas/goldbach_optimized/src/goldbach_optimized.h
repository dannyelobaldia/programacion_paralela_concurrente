// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0

/**
 * @file goldbach_optimized.h
 * @brief Header file for goldbach_optimized
*/

#ifndef GOLDBACH_OPTIMIZED_H
#define GOLDBACH_OPTIMIZED_H

// extracted from https://stackoverflow.com/questions/3437404/min-and-max-in-c
#define MIN(a, b)(((a) < (b))?(a):(b))

// HEADERS

#include <errno.h>
#include <inttypes.h>
#include <math.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// FILE HEADERS

#include "array.h"
#include "goldbach_array.h"

// DEFINITIONS

/**
 * @brief Struct for shared data in goldbach_pthread
*/
typedef struct shared_data {
  int64_t num_total;                    ///< total numbers
  int64_t sum_total;                    ///< total sums for all numbers
  pthread_mutex_t can_access_sum_total;  ///< mutex for sum_total thread control
  array_t gold_arr;                     ///< struct array of numbers
  int64_t thread_count;                 ///< number of threads to create
  int64_t position;                     ///< number position of number worked on
  pthread_mutex_t can_access_position;  ///< mutex for position thread control
} shared_data_t;

// FUNCTIONS

/**
 * @brief Read the numbers from stdinput
 * @param shared_data Reference to struct of shared data
 * @return EXIT_SUCCESS or EXIT_FAILURE.
*/
int64_t read_numbers(shared_data_t* shared_data);

/**
 * @brief Function to create threads to calculate goldbach's sums for numbers
 * @param shared_data Reference to struct of shared data
 * @return error
*/
int64_t create_threads(shared_data_t* shared_data);

/**
 * @brief Function to call start to finish times calculate_sums
 * @param data Private data with start, finish and direction to shared_data
*/
void* call_calculate_sums(void* data);

/**
 * @brief Calculate the sums of a number
 * @param num Reference to number_t number
 * @return EXIT_SUCCESS or EXIT_FAILURE
*/
void* calculate_sums(number_t* num);

/**
 * @brief Function to print all the results with appropiate syntax.
 * @param shared_data Reference to struct of shared data
*/
void* print_all(shared_data_t* shared_data);

#endif  // GOLDBACH_OPTIMIZED_H
