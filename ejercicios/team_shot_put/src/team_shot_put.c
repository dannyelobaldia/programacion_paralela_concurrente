// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr CC-BY 4.0

// HEADERS
#include "team_shot_put.h"

int main() {
  int num;
  srand(time(NULL));
  // create a thread array and athlete_t array
  scanf("%d", &num);  // Input

  if(num % 2 == 0) {
    fprintf(stderr, "error: athlete count must be odd");
    return EXIT_FAILURE;
  }
  
  for(int i = 1; i <= num; i++) {
    pthread_t thread;
    // create and asign T.n. to every athlete
    // execute each thread 
  }

  // create a searching algorithm in the athletes array to compare each

  // prints and calculation

  // free everything
}

double random_between(double min, double max) {
  return min + (max > min ? ((double) random() / RAND_MAX * (max - min)) : 0);
}
