// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0

/**
 * @file goldbach_MPI.h
 * @brief Header file for goldbach_MPI
*/

#ifndef GOLDBACH_MPI_H
#define GOLDBACH_MPI_H

// extracted from https://stackoverflow.com/questions/3437404/min-and-max-in-c
#define MIN(a, b)(((a) < (b))?(a):(b))

// HEADERS

#include <errno.h>
#include <inttypes.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <omp.h>
#include <mpi.h>

// FILE HEADERS

#include "array.h"
#include "goldbach_array.h"

// DEFINITIONS

#define PRINCIPAL_PROCESS 0

/**
 * @brief Struct for shared data in goldbach_pthread
*/
typedef struct shared_data {
  int64_t num_total;                    ///< total numbers
  int64_t sum_total;                    ///< total sums for all numbers
  array_t gold_arr;                     ///< struct array of numbers
  int64_t thread_count;                 ///< number of threads to create
} shared_data_t;

// FUNCTIONS

/**
 * @brief Read the numbers from stdinput
 * @param shared_data Reference to struct of shared data
 * @return EXIT_SUCCESS or EXIT_FAILURE.
*/
int64_t read_numbers(shared_data_t* shared_data);

/**
 * @brief MPI process and thread optimized function to calculate sums
 * @param thread_count Number of threads to create
 */
void* mpi_calculate_sums(int thread_count);

/**
 * @brief Function to print all the results with appropiate syntax.
 * @param shared_data Reference to struct of shared data
*/
void* print_all(shared_data_t* shared_data);

#endif  // GOLDBACH_MPI_H
