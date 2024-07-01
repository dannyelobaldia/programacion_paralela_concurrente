// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0

/**
 * @file main.c
 * @brief Main function for goldbach_optimized
*/

// HEADERS

#include <errno.h>
#include <omp.h>
#include <stdio.h>

#include "goldbach_omp.h"

// MAIN

int main(int argc, char* argv[]) {
  errno = 0;  // initialize errno to 0
  int64_t thread_count = omp_get_max_threads();
  if (argc == 2) {
    if (sscanf(argv[1], "%" SCNu64, &thread_count) == 1) {
    } else {
      fprintf(stderr, "Error: invalid thread count\n");
      return 11;
    }
  }

  int64_t error;
  shared_data_t* shared_data = (shared_data_t*)calloc(1, sizeof(shared_data_t));
  if (shared_data) {
    // array of numbers
    init_array_g(&shared_data->gold_arr);
    shared_data->num_total = 0;
    shared_data->thread_count = thread_count;
    // read numbers for gold_arr
    error = read_numbers(shared_data);
    if (error == EXIT_SUCCESS) {
      shared_data->sum_total = 0;
      omp_call_calculate_sums(shared_data);
      print_all(shared_data);
    } else {
      return error;
    }
  } else {
    fprintf(stderr, "Error: %s\n", strerror(errno));
    return EXIT_FAILURE;
  }
}  // end main()
