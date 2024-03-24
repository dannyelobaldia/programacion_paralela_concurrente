// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr CC-BY 4.0
#ifndef GRANDMA_LOTTERY_H
#define GRANDMA_LOTTERY_H
#define _DEFAULT_SOURCE

//  HEADERS
#include <inttypes.h>
#include <pthread.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/random.h>

/**
 * @brief Random lottery generator. Returns number as true memory value.
*/
void* generate_rand();

/**
 * @brief Random lottery generator. Returns number as false memory reference.
*/
void* generate_rand2();

/**
 * @brief Random numbers generator.
 * @param min Floor number for generation.
 * @param max Ceiling number for generation.
*/
int64_t random_between(int64_t min, int64_t max);
#endif
