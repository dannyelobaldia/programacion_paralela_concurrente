// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0

/**
 * @file goldbach_omp.c
 * @brief File for implementations of goldbach_optimized
*/

// HEADERS
#include "goldbach_omp.h"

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
    add_g(&shared_data->gold_arr, &number);
    num_total++;
  }  // end while
  shared_data->num_total = num_total;
  return EXIT_SUCCESS;
}  // end read_numbers()

void* mpi_calculate_sums(int thread_count) {
  // receive the broadcasted thread count
  //MPI_Bcast(&thread_count, 1, MPI_INT, 0, MPI_COMM_WORLD);
  printf("this is process: ");
  int64_t chunck_size;
  int64_t* chunck;
  MPI_Status status;
  
  int rank;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  MPI_Recv(&chunck_size, 1, MPI_INT64_T, 0, 0, MPI_COMM_WORLD, &status);

  chunck = (int64_t*)malloc(chunck_size * sizeof(int64_t));

  MPI_Recv(chunck, chunck_size, MPI_INT64_T, 0, 0, MPI_COMM_WORLD, &status);
  int tag;
  if (rank > 1) {
    tag = chunck_size / (rank-1);
  } else {
    tag = 0;
  }

  printf("rank %d has starting point at tag %d processing %" PRIu64 "datas\n", rank, tag, chunck_size);

  printf("%d processing %" PRIu64 " elements\n", rank, chunck_size);

  #pragma omp parallel for num_threads(thread_count) schedule(dynamic) \
    default(none) \
    shared(tag, chunck, chunck_size, ompi_mpi_comm_world, ompi_mpi_int64_t\
    , ompi_mpi_byte, stderr) 
  for (int64_t i = 0; i < chunck_size; i++) {
    
    int64_t number = chunck[i];

    if(number < 0) {
      number = -number;
    }

    if (number >= 0 && number < 6) {
      int64_t sums_quantity = 0;
      MPI_Send(&sums_quantity, 1, MPI_INT64_T, 0, tag, MPI_COMM_WORLD);
    } else {
      int64_t* prime_numbers = NULL;
      int64_t prime_count = 0;

      calculate_primes(number, &prime_numbers, &prime_count);

      //printf("reassignation by calculate_primes was successful\n");
      //printf("primes is size %" PRIu64 " and it's first number is %" PRIu64 "\n", prime_count, prime_numbers[0]);
      //TODO(you): control de error compatible com omp
      // create array of sums
      int sums_quantity = 0; 
      int64_t resize_factor = 10;
      //printf("trying to allocate memory for sums\n");
      sum_t* sums = (sum_t*)malloc(resize_factor * sizeof(sum_t));
      if (sums == NULL) {
        fprintf(stderr, "Failed to allocate memory for sums\n");
      }
      //printf("allocating memory for sums was successful\n");
      if (number % 2 == 0) {
        // two pointer technique, evens
        int left = 0;
        int right = prime_count - 1;
        while (left <= right) {
          int64_t sum_of_primes = prime_numbers[left] + prime_numbers[right];
          if (sum_of_primes == number) {
            //printf("adding onto index %d\n", sums_quantity);
            sums[sums_quantity].num1 = prime_numbers[left];
            sums[sums_quantity].num2 = prime_numbers[right];
            sums[sums_quantity].num3 = 0;
            //printf("added onto index %d\n", sums_quantity);
            sums_quantity++;
            if(sums_quantity == resize_factor) {
              resize_factor = resize_factor * 10;
                //printf("trying reallocation2\n");
              sum_t* new_sums = realloc(sums, resize_factor * sizeof(sum_t));
              if (new_sums != NULL) {
                sums = new_sums;
                //printf("reallocation successful\n");  
              } else {
                //printf("reallocation failed\n");
              }
            }
            left++;
            right--;
          } else if (sum_of_primes < number) {
            left++;
          } else {
            right--;
          }
        }
      } else {
        // two pointer technique, odds
        for (int j = 0; j < prime_count; j++) {
          int left = j;
          int right = prime_count - 1;
          while (left <= right) {
            int64_t sum_of_primes = prime_numbers[j] + prime_numbers[left]
              + prime_numbers[right];
            if (sum_of_primes == number) {
              //printf("adding onto index %d\n", sums_quantity);
              sums[sums_quantity].num1 = prime_numbers[j];
              sums[sums_quantity].num2 = prime_numbers[left];
              sums[sums_quantity].num3 = right;
              //printf("added onto index %d\n", sums_quantity);
              sums_quantity++;
              if(sums_quantity == resize_factor) {
                resize_factor = resize_factor * 10;
                //printf("trying reallocation1\n");
                sum_t* new_sums = realloc(sums, resize_factor * sizeof(sum_t));
                if (new_sums != NULL) {
                  sums = new_sums;
                  //printf("reallocation successful\n");  
                } else {
                  //printf("reallocation failed\n");
                }
              }
              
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
      free(prime_numbers);
      // sends the size and the array, and sets the tag refering to the space
      // in the array of numbers
      #pragma omp critical
      {
        //printf("successfully calculated sums\n");
        MPI_Send(&sums_quantity, 1, MPI_INT64_T, 0, tag, MPI_COMM_WORLD);
        MPI_Send(sums, sums_quantity * sizeof(sum_t), MPI_BYTE, 0, tag, MPI_COMM_WORLD);
        tag++;
      }
    }
  }  // parallel for
  printf("process rank: %d leaving\n", rank);
  //MPI_Finalize();
  return NULL;
}

// adapted from: https://www.geeksforgeeks.org/sieve-of-eratosthenes/
int64_t calculate_primes(int64_t number, int64_t** prime_numbers
  , int64_t* prime_count_out) {
  // initialize. the size won't change, no need for realloc
  //printf("Calculate primes received %" PRIu64 "\n", number);
  int64_t* prime_bool_arr = (int64_t*)malloc((number + 1) * sizeof(int64_t));
  if (prime_bool_arr == NULL) {
    fprintf(stderr, "Memory allocation failed for prime_bool_arr: %s\n", strerror(errno));
    errno = 0;
    //return EXIT_FAILURE;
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
  if (prime_filtered == NULL) {
    fprintf(stderr, "Memory allocation failed for prime_filtered: %s\n", strerror(errno));
    errno = 0;
  }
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
          fprintf(stderr, "Memory reallocation failed for prime_filtered: %s\n", strerror(errno));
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
