// Copyrigth

#include "goldbach_serial.h"

int main() {
  number_t* all_numbers = NULL;
  
  int64_t num_total = read_numbers(&all_numbers);
  if(num_total <= 0) {
    return -1; // se puede buscar el error real
  }

  int64_t sum_total = 0;
  for(int i = 0; i < num_total; i++) {
    sum_total += calculate_sums(&all_numbers[i]);
  }

  for(int i = 0; i < num_total; i++) {
    destruir_arreglo(&all_numbers[i]);
  }
  free(all_numbers);

  return 0;
}

int64_t read_numbers(number_t** all_numbers) {
  // create a dynamic memory array for number_t's
  // read the numbers, treat appropiately the array size
  int error;
  int64_t num = 0, num_total = 0, capacity = 10;

  *all_numbers = (number_t*) calloc (10, sizeof(number_t));

  while((error = scanf("%" SCNi64, &num)) != EOF) {
    if(error != 1) {
      fprintf(stderr, "Wrong input data type. Try again.\n");
      return error;
    }

    number_t number;
    ini_arreglo(&number);
    number.number = num;
    (*all_numbers)[num_total] = number;

    if (num_total == capacity - 1) {
      int new_capacity = capacity * 10 * sizeof(number_t);
      number_t* new_array = realloc(*all_numbers, new_capacity);
      if (new_array == NULL) {
        fprintf(stderr, "Memory reallocation failed.\n");
        return EXIT_FAILURE;
      }
      capacity = new_capacity;
      *all_numbers = new_array;
    }
    num_total++;
  }    
  return num_total;
}

int64_t calculate_sums(number_t* num) {
  int64_t* prime_numbers = NULL;
  int64_t prime_count = calculate_primes(num->number, &prime_numbers);
  int sum_quant = 0;
  
  // with all the primes already counted
  if(num->number % 2 == 0) {
    // count sums by two
    for(int64_t i = 0; i < prime_count; i++) {
      for(int64_t j = i; j < prime_count; j++) {
        int64_t sum_of_primes = prime_numbers[i]+prime_numbers[j];
        if(sum_of_primes == num->number) {
          // TODO: check if reference to num.sums is correct
          // for simplicity, even numbers have a 0 as the 3rd number
          agregar(num, prime_numbers[i], prime_numbers[j], 0);
        }
      }
    }
  } else {
    for(int i = 0; i < prime_count; i++) {
      for(int j = i; j < prime_count; j++) {
        for(int k = j; k < prime_count; k++) {
          int64_t sum_of_primes = prime_numbers[i] + prime_numbers[j]
            + prime_numbers[k];
          if(sum_of_primes == num->number) {
            // TODO: check if reference to num.sums is correct
            agregar(num, prime_numbers[i], prime_numbers[j]
              , prime_numbers[k]);
          }
        }
      }
    }
  }
  free(prime_numbers);
  return sum_quant;
} 

// reference from: https://www.geeksforgeeks.org/sieve-of-eratosthenes/
int64_t calculate_primes(int64_t number, int64_t** prime_numbers) {

  int64_t number_copy = 0;
  number_copy = number;
  if(number_copy < 1) {
    number_copy = number_copy * -1;
  }

  int64_t* prime_temp = (int64_t*)malloc((number_copy + 1) * sizeof(int64_t));
  if (prime_temp == NULL) {
    fprintf(stderr, "Memory allocation failed.\n");
    return EXIT_FAILURE;
  }
  
  for(int i = 0; i <= number_copy; i++) {
    prime_temp[i] = 1;  // set to ones (trues) all the indexes
  } 
  for (int p = 2; p * p <= number_copy; p++) {
    if (prime_temp[p] == 1) {
      for (int i = p * p; i <= number_copy; i += p) {
        prime_temp[i] = 0;
      }
    }
  }

  int64_t prime_count = 0;
  int64_t* prime_complete_temp = (int64_t*) calloc (10, sizeof(int64_t));
  int capacity = 10;

  for(int i = 2; i <= number_copy; i++) {
    if(prime_temp[i] == 1) {
      prime_complete_temp[prime_count] = i;
      prime_count++;
      // TODO: Check for index errors
      if(prime_count == capacity) {
        int new_capacity = capacity * 10 * sizeof(int64_t);
        int64_t* new_array = realloc(prime_complete_temp, new_capacity);
        if (new_array == NULL) {
          fprintf(stderr, "Memory reallocation failed.\n");
          return EXIT_FAILURE;
        }
        capacity = new_capacity;
        prime_complete_temp = new_array;
      }
    }
  }

  free(prime_temp);
  *prime_numbers = prime_complete_temp;
  return prime_count;
}

void* print_all(int64_t num_total, int64_t sum_total, number_t* all_numbers) {

}