// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0
#ifndef BIRTHDAY_PINATA_H
#define BIRTHDAY_PINATA_H

#define TRUE 1
#define FALSE 0

#include <assert.h>
#include <inttypes.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// thread_shared_data_t
typedef struct shared_data {
  uint64_t hit_count;
  pthread_mutex_t can_access_hit_count;  // obj mutex
  uint64_t thread_count;
  pthread_mutex_t can_access_print;  // obj mutex
} shared_data_t;

// thread_private_data_t
typedef struct private_data {
  uint64_t thread_number;  // rank
  shared_data_t* shared_data;
} private_data_t;

/**
 * @brief Function for hitting a pinata
 * @param data Private data of the thread
 */
void* hit(void* data);

/**
 * @brief Function for creating a given number of threads
 * @param shared_data Public information about the program.
*/
int create_threads(shared_data_t* shared_data);
#endif
