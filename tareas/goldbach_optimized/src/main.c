// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0

/**
 * @file main.c
 * @brief Main function for goldbach_pthreads
*/

// HEADERS

#include <errno.h>

#include "goldbach_pthread.h"

// MAIN

int main(int argc, char* argv[]) {
  errno = 0;  // initialize errno to 0

  // if argument, pass argument, else use system processors
  // int64_t thread_count = sysconf(_SC_NPROCESSORS_ONLN);
  int64_t thread_count = 1;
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
      error = pthread_mutex_init(&shared_data->can_access_sum_total, NULL);
      error = pthread_mutex_init(&shared_data->can_access_position, NULL);
      if (error == EXIT_SUCCESS) {
        // calculate and print
        create_threads(shared_data);
        print_all(shared_data);
      } else {
        fprintf(stderr, "Error: Failed to initialize mutex\n");
        return EXIT_FAILURE;
      }
    } else {
      return error;
    }
  } else {
    fprintf(stderr, "Error: %s\n", strerror(errno));
    return EXIT_FAILURE;
  }
  // deallocate memory and destroy objects
  pthread_mutex_destroy(&shared_data->can_access_sum_total);
  pthread_mutex_destroy(&shared_data->can_access_position);
  destroy_array_g(&shared_data->gold_arr);
  free(shared_data);
  return EXIT_SUCCESS;
}  // end main()
