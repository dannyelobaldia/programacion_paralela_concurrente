// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0

#include <errno.h>  

#include "goldbach_serial.h"

int main() {
  errno = 0;  // usage of variable errno from 0
  array_t gold_arr;  // array containing all numbers
  init_array_g(&gold_arr);  // initialize array

  int64_t error;
  int64_t num_total = 0;
  error = read_numbers(&gold_arr, &num_total);  // read numbers, return total

  if (error != EXIT_SUCCESS) {
    return EXIT_FAILURE;
  }

  int64_t sum_total = 0;
  for (int i = 0; i < num_total; i++) {
    // calculate each sums and return total of sums
    error = calculate_sums(&gold_arr.numbers[i], &sum_total);
    if (error != EXIT_SUCCESS) {
      return EXIT_FAILURE;
    }
  }

  print_all(num_total, sum_total, gold_arr.numbers);  // print numbers in format
  destroy_array_g(&gold_arr);  // destroy the array of numbers (free)

  return EXIT_SUCCESS;
}  // end main()