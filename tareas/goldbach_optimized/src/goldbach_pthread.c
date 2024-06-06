// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0

/**
 * @file goldbach_pthread.c
 * @brief File for implementations of goldbach_pthread
*/

// HEADERS
#include "goldbach_pthread.h"

// PRIVATE DEFINITIONS

/**
 * @brief Private function that calculates the prime numbers below number.
 * @param number Integer copy of the number being analized.
 * @param prime_numbers Reference to array of prime numbers to save the found.
 * @param prime_count_out Outside of function integer to save the prime count.
*/
int64_t calculate_primes(int64_t number, int64_t** prime_numbers
  , int64_t* prime_count_out);

// IMPLEMENTATIONS

int64_t start(int64_t i, int64_t D, int64_t w) {
  return i * floor(D / w) + MIN(i, D % w);
}

int64_t finish(int64_t i, int64_t D, int64_t w) {
  return start(i+1, D, w);
}

int64_t read_numbers(shared_data_t* shared_data) {
  int64_t num = 0, num_total = 0;  // for dynamic memory alloc
  // read all the numbers
  int error = 0;
  while ((error = scanf("%" SCNd64, &num)) != EOF) {
     // if num is not appropiate type
    if (errno != 0) {
      fprintf(stderr, "Scan failed: %s\n", strerror(errno));
      errno = 0;
      return EXIT_FAILURE;
    }
    // if there is an invalid character
    if (error != 1) {
      fprintf(stderr, "Scan failed: invalid character\n");
      return EXIT_FAILURE;
    }

    number_t number;  // number struct
    init_array(&number);  // array.h function
    number.number = num;  // asign the number to the struct name
    add_g(&shared_data->gold_arr, &number);  // asked for & not sure
    num_total++;
  }  // end while
  shared_data->num_total = num_total;
  return EXIT_SUCCESS;
}  // end read_numbers()

int64_t create_threads(shared_data_t* shared_data) {
  int64_t error = EXIT_SUCCESS;
  // allocate memory for threads
  pthread_t* threads = (pthread_t*)
    malloc(shared_data->thread_count * sizeof(pthread_t));
  // allocate memory for private data
  private_data_t* private_data_arr = (private_data_t*)
    malloc(shared_data->thread_count * sizeof(private_data_t));
  if (threads && private_data_arr) {
    // create threads as much as thread_count
    for (int64_t index = 0; index < shared_data->thread_count
      ; ++index) {
      // calculate start index
      private_data_arr[index].start_i = start(index, shared_data->num_total
        , shared_data->thread_count);
      // calculate finish index
      private_data_arr[index].finish_i = finish(index, shared_data->num_total
        , shared_data->thread_count);
      // reference shared data
      private_data_arr[index].shared_data = shared_data;
      // create thread
      if (pthread_create(&threads[index], NULL, call_calculate_sums
        , &private_data_arr[index]) == EXIT_SUCCESS) {
      } else {
        fprintf(stderr, "Error: could not create thread %" PRIu64 "\n"
          , index);
        break;
      }
    }  // end for
    // wait for threads to join
    for (int64_t index = 0; index < shared_data->thread_count; index++) {
      pthread_join(threads[index], NULL);
    }  // end for
    // deallocate memory
    free(private_data_arr);
    free(threads);
  } else {
    fprintf(stderr, "Error: could not allocate threads\n");
    error = EXIT_FAILURE;
  }
  return error;
}  // end create_threads()

void* call_calculate_sums(void* data) {
  // re obtain private and shared data
  private_data_t* private_data = (private_data_t*) data;
  shared_data_t* shared_data = private_data->shared_data;

  // call calculate_sums between given indexes for numbers
  for (int64_t i = private_data->start_i; i < private_data->finish_i; i++) {
    calculate_sums(&shared_data->gold_arr.numbers[i]);
    // use mutex to protect data race over sum_total
    pthread_mutex_lock(&shared_data->can_access_sum_total);
    shared_data->sum_total += shared_data->gold_arr.numbers[i].sum_total;
    pthread_mutex_unlock(&shared_data->can_access_sum_total);
  }  // end for
  return NULL;
}  // end call_calculate_sums()

void* calculate_sums(number_t* num) {
  // only need a copy of the number to work here
  int64_t number = num->number;
  // treat number as a possitive number
  if (number < 1) {
    number = number * -1;
  }
  if (number > 0 && number < 6) {
    return NULL;
  }

  int64_t* prime_numbers = NULL;  // declare prime numbers array
  int64_t prime_count = 0;
  calculate_primes(number, &prime_numbers, &prime_count);

  // calculate the sums that equal the number
  if (number % 2 == 0) {
    // two pointer technic, evens
    int left = 0;
    int right = prime_count - 1;

    while (left <= right) {
      int64_t sum_of_primes = prime_numbers[left] + prime_numbers[right];
      if (sum_of_primes == number) {
        add(num, prime_numbers[left], prime_numbers[right], 0);
        left++;
        right--;
      } else if (sum_of_primes < number) {
        left++;
      } else {
        right--;
      }
    }
  } else {
    // two pointer technic, odds
    for (int i = 0; i < prime_count; i++) {
      int left = i;
      int right = prime_count - 1;

      while (left <= right) {
        int64_t sum_of_primes = prime_numbers[i] + prime_numbers[left] + prime_numbers[right];
        if (sum_of_primes == number) {
          add(num, prime_numbers[i], prime_numbers[left], prime_numbers[right]);
          left++;
          right--;
        } else if (sum_of_primes < number) {
          left++;
        } else {
          right--;
        }
      }
    }
  }
  free(prime_numbers);  // free dynamic memory
  return NULL;  // return total quantity of sums for number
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

void* print_all(shared_data_t* shared_data) {
  // print header
  printf("Total: %" PRIu64 " numbers %" PRIu64 " sums\n", shared_data->num_total
    , shared_data->sum_total);
  // for all the numbers already read and processed
  for (int i = 0; i < shared_data->num_total; i++) {
    // print number
    printf("%" PRIi64 ": ", shared_data->gold_arr.numbers[i].number);
    if (shared_data->gold_arr.numbers[i].sum_total == 0) {  // NO sums
      printf("NA\n");
    } else {  // if there are sums
      printf("%" PRIi64 " sums", shared_data->gold_arr.numbers[i].sum_total);
      // total of sums
      if (shared_data->gold_arr.numbers[i].number < 0) {
        // if number negative, print accordingly
        printf(": ");
        int64_t sum_total = shared_data->gold_arr.numbers[i].sum_total;
        if (shared_data->gold_arr.numbers[i].number % 2 == 0) {
          // if number is even
          for (int j = 0; j < sum_total; j++) {
            // obtain the first two numbers of the sum and print them
            int64_t num1 = shared_data->gold_arr.numbers[i].sums[j].num1;
            int64_t num2 = shared_data->gold_arr.numbers[i].sums[j].num2;
            printf("%" PRIu64 " + %" PRIu64, num1, num2);
            if (j < sum_total - 1) {  // for control of the commas in print
              printf(", ");
            }
          }  // end for j
          printf("\n");  // end print of respective number
        } else {  // if number is odd
          for (int j = 0; j < sum_total; j++) {
            // obtain the three numbers of the sum and print them
            int64_t num1 = shared_data->gold_arr.numbers[i].sums[j].num1;
            int64_t num2 = shared_data->gold_arr.numbers[i].sums[j].num2;
            int64_t num3 = shared_data->gold_arr.numbers[i].sums[j].num3;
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
