// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0

// HEADERS
#include "goldbach_serial.h"

// DEFINITIONS
/**
 * @brief Private function that calculates the prime numbers below number.
 * @param number Integer copy of the number being analized.
 * @param prime_numbers Reference to array of prime numbers to save the found.
 * @param prime_count_out Outside of function integer to save the prime count.
*/
int64_t calculate_primes(int64_t number, int64_t** prime_numbers
  , int64_t* prime_count_out);

int main() {
  errno = 0;  // usage of variable errno from 0
  number_t* all_numbers = NULL;  // main array declaration
  int64_t error;
  int64_t num_total = 0;
  error = read_numbers(&all_numbers, &num_total);  // read numbers, return total

  if (error != EXIT_SUCCESS) {
    return EXIT_FAILURE;
  }

  int64_t sum_total = 0;
  for (int i = 0; i < num_total; i++) {
    // calculate each sums and return total of sums
    error = calculate_sums(&all_numbers[i], &sum_total);
    if (error != EXIT_SUCCESS) {
      return EXIT_FAILURE;
    }
  }

  print_all(num_total, sum_total, all_numbers);  // print numbers in format

  // deallocate dynamic memory
  for (int i = 0; i < num_total; i++) {
    destroy_array(&all_numbers[i]);
  }
  free(all_numbers);

  return EXIT_SUCCESS;
}  // end main()

int64_t read_numbers(number_t** all_numbers, int64_t *num_total_out) {
  int64_t num = 0, num_total = 0, capacity = 10;  // for dynamic memory alloc

  *all_numbers = (number_t*) calloc (10, sizeof(number_t));  // initialize
  if (*all_numbers == NULL) {
    fprintf(stderr, "Memory allocation failed: %s\n", strerror(errno));
    errno = 0;
    return EXIT_FAILURE;
  }
  // read all the numbers
  int error = 0;
  while ((error = scanf("%" SCNd64, &num)) != EOF) {
     // if num is not appropiate type
    if (errno != 0) {
      fprintf(stderr, "Scan failed: %s\n", strerror(errno));
      errno = 0;
      return EXIT_FAILURE;
    }
    if (error != 1) {
      fprintf(stderr, "Scan failed: invalid character\n");
      return EXIT_FAILURE;
    }

    number_t number;  // number struct
    init_array(&number);  // array.h function
    number.number = num;  // asign the number to the struct name
    (*all_numbers)[num_total] = number;  // save number in the main array

    // realloc
    if (num_total == capacity - 1) {
      int new_capacity = capacity * 10;
      number_t* new_array = realloc(*all_numbers
        , new_capacity * sizeof(number_t));

      if (new_array == NULL) {
        fprintf(stderr, "Memory reallocation failed: %s\n", strerror(errno));
        return EXIT_FAILURE;
      }
      capacity = new_capacity;
      *all_numbers = new_array;
    }
    num_total++;
  }  // end while
  *num_total_out = num_total;
  return EXIT_SUCCESS;
}  // end read_numbers()

int64_t calculate_sums(number_t* num, int64_t *sum_total_out) {
  // only need a copy of the number to work here
  int64_t number = 0;
  number = num->number;
  // treat number as a possitive number
  if (number < 1) {
    number = number * -1;
  }
  if (number > 0 && number < 6) {
    return EXIT_SUCCESS;
  }

  int64_t* prime_numbers = NULL;  // declare prime numbers array
  int64_t prime_count = 0;
  int64_t error = calculate_primes(number, &prime_numbers, &prime_count);

  if (error == EXIT_FAILURE) {
    return EXIT_FAILURE;
  }
  // calculate the sums that equal the number
  if (number % 2 == 0) {
    // count sums of two numbers (even)
    for (int i = 0; i < prime_count; i++) {
      for (int j = i; j < prime_count; j++) {
        int64_t sum_of_primes = prime_numbers[i]+prime_numbers[j];
        if (sum_of_primes == number) {
          // even numbers have a 0 as the third component
          add(num, prime_numbers[i], prime_numbers[j], 0);  // array.h func
        }
      }  // end for j
    }  // end for i
  } else {
    for (int i = 0; i < prime_count; i++) {
      for (int j = i; j < prime_count; j++) {
        for (int k = j; k < prime_count; k++) {
          int64_t sum_of_primes = prime_numbers[i] + prime_numbers[j]
            + prime_numbers[k];
          if (sum_of_primes == number) {
            add(num, prime_numbers[i], prime_numbers[j]
              , prime_numbers[k]);  // array.h func
          }
        }  // end for k
      }  // end for j
    }  // end for i
  }
  free(prime_numbers);  // free dynamic memory
  *sum_total_out += num->sum_total;
  return EXIT_SUCCESS;  // return total quantity of sums for number
}  // end calculate_sums()

// adapted from: https://www.geeksforgeeks.org/sieve-of-eratosthenes/
int64_t calculate_primes(int64_t number, int64_t** prime_numbers
  , int64_t* prime_count_out) {
  // initialize. the size won't change, no need for realloc
  int64_t* prime_bool_arr = (int64_t*)malloc((number + 1) * sizeof(int64_t));
  if (prime_bool_arr == NULL) {
    fprintf(stderr, "Memory allocation failed: %s\n", strerror(errno));
    errno = 0;
    return EXIT_FAILURE;
  }
  // sieve of eratosthenes
  for (int i = 0; i <= number; i++) {
    prime_bool_arr[i] = 1;  // set to ones (trues) all the indexes
  }
  // sieve of eratosthenes
  for (int p = 2; p * p <= number; p++) {
    if (prime_bool_arr[p] == 1) {
      for (int i = p * p; i <= number; i += p) {
        prime_bool_arr[i] = 0;
      }
    }
  }  // end for p
  // create the temporal array for the primes below number
  int64_t prime_count = 0;
  int64_t* prime_filtered = (int64_t*) calloc (10, sizeof(int64_t));
  int capacity = 10;

  for (int i = 2; i <= number; i++) {
    if (prime_bool_arr[i] == 1) {  // if index number is prime
      prime_filtered[prime_count] = i;
      prime_count++;
      // realloc
      if (prime_count == capacity) {
        int new_capacity = capacity * 10;
        int64_t* new_array = realloc(prime_filtered
          , new_capacity * sizeof(int64_t));
        if (new_array == NULL) {
          fprintf(stderr, "Memory reallocation failed: %s\n", strerror(errno));
          errno = 0;
          return EXIT_FAILURE;
        }
        capacity = new_capacity;
        prime_filtered = new_array;
      }
    }  // end if prime
  }  // end for

  free(prime_bool_arr);  // free dynamic memory
  *prime_numbers = prime_filtered;  // save the prime number array
  *prime_count_out = prime_count;  // number of primes in the array
  return EXIT_SUCCESS;
}  // end calculate_primes()

void* print_all(int64_t num_total, int64_t sum_total, number_t* all_numbers) {
  if (all_numbers == NULL) {
        fprintf(stderr, "Input array is NULL.\n");
        return NULL;
    }
  // print header
  printf("Total: %" PRIu64 " numbers %" PRIu64 " sums\n", num_total, sum_total);
  // for all the numbers already read and processed
  for (int i = 0; i < num_total; i++) {
    printf("%" PRIi64 ": ", all_numbers[i].number);  // print number
    if (all_numbers[i].sum_total == 0) {  // if there are NO sums
      printf("NA\n");
    } else {  // if there are sums
      printf("%" PRIi64 " sums", all_numbers[i].sum_total);  // total of sums
      if (all_numbers[i].number < 0) {  // if number negative, print accordingly
        printf(": ");
        int64_t sum_total = all_numbers[i].sum_total;
        if (all_numbers[i].number % 2 == 0) {  // if number is even
          for (int j = 0; j < sum_total; j++) {
            // obtain the first two numbers of the sum and print them
            int64_t num1 = all_numbers[i].sums[j].num1;
            int64_t num2 = all_numbers[i].sums[j].num2;
            printf("%" PRIu64 " + %" PRIu64, num1, num2);
            if (j < sum_total - 1) {  // for control of the commas in print
              printf(", ");
            }
          }  // end for j
          printf("\n");  // end print of respective number
        } else {  // if number is odd
          for (int j = 0; j < sum_total; j++) {
            // obtain the three numbers of the sum and print them
            int64_t num1 = all_numbers[i].sums[j].num1;
            int64_t num2 = all_numbers[i].sums[j].num2;
            int64_t num3 = all_numbers[i].sums[j].num3;
            printf("%" PRIu64 " + %" PRIu64 " + %" PRIu64, num1, num2, num3);
            if (j < sum_total - 1) {  // for control of commas in print
              printf(", ");
            }
          }  // end for j
          printf("\n");
        }  // end if even else odd
      } else {
        printf("\n");
      }  // end if number is negative
    }  // end if there are no sums
  }  // end for i
  return NULL;
}
