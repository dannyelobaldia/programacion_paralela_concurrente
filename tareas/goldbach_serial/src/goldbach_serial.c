// Copyrigth

#include "goldbach_serial.h"

int main() {
  number_t* all_numbers = NULL;
  int64_t num_total = read_numbers(&all_numbers);
  if(num_total <= 0) {
    return -1; // se puede buscar el error real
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

int64_t calculate_sums(number_t num) {

}

int64_t* calculate_primes(number_t num) {

}

void* print_all(int64_t num_total, int64_t sum_total, number_t* all_numbers) {

}