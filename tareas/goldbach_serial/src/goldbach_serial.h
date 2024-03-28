// Copyrigth
#ifndef GOLDBACH_SERIAL_H
#define GOLDBACH_SERIAL_H

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>

#include "arreglo.h"

int64_t read_numbers(number_t** all_numbers);
int64_t calculate_sums(number_t* num);
int64_t calculate_primes(int64_t num, int64_t** prime_numbers);
void* print_all(int64_t num_total, int64_t sum_total, number_t* all_numbers);

#endif