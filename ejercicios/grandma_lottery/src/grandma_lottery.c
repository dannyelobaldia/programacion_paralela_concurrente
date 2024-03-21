// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr CC-BY 4.0

// HEADERS
#include "grandma_lottery.h"

/**
 * @brief Main routine
*/
int main(void) {
  pthread_t gson1;  // grandson 1
  pthread_t gson2;  // grandson 2

  // first thread create
  int error1 = pthread_create(&gson1, NULL, generate_rand, NULL);
  if (error1 == EXIT_FAILURE) {
      fprintf(stderr, "Error: could not create secondary thread\n");
      return error1;
  }  // end if

  //  second thread create
  int error2 = pthread_create(&gson2, NULL, generate_rand2, NULL);
  if (error2 == EXIT_FAILURE) {
      fprintf(stderr, "Error: could not create secondary thread\n");
      return error2;
  }  // end if

  void* lottery1;  // lottery result 1
  void* lottery2;  // lottery result 2

  pthread_join(gson1, &lottery1);  // join 1
  pthread_join(gson2, &lottery2);  // join 2
  int64_t lottery1_true = *(int64_t*) lottery1;  // true memory
  int64_t lottery2_true = (int64_t) lottery2;  // false memory

  //  prints
  printf("La loteria del nieto 1 es %" PRIi64 ".\n", lottery1_true);
  printf("La loteria del nieto 2 es %" PRIi64 ".\n", lottery2_true);

  //  free memory
  free(lottery1);

  return 0;
}  //  end main

void* generate_rand() {
  int64_t value_is = random_between(1, 99);  // random value

  int64_t *value;  // declare value pointer
  value =(int64_t*) malloc(sizeof(int64_t));  // allocate memory for int
  *value = value_is;  // save result in dynamic memory
  pthread_exit(value);  // return value to thread
}  // end generate_rand

void* generate_rand2() {
  int64_t value_is = random_between(1, 99);  // random value
  void* value = (void*)value_is;  // cast random number as void*
  pthread_exit(value);  // return value to thread
}  // end generate_rand2

int64_t random_between(int64_t min, int64_t max) {
  return min + (max > min ? (random() % (max - min)) : 0);
}
