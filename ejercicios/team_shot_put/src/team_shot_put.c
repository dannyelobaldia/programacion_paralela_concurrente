// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr CC-BY 4.0

// HEADERS
#include "team_shot_put.h"

int main() {
  int num;
  srand(time(NULL));
  scanf("%d", &num);  // Input

  if(num % 2 == 0) {
    fprintf(stderr, "error: athlete count must be odd");
    return EXIT_FAILURE;
  }
  pthread_t threads[num*2];
  athlete_t team1[num];
  athlete_t team2[num];

  // maybe modularize
  int player = 0;

  for(int i = 0; i < num*2; i++) {
    athlete_t athlete;  // create athlete
    athlete.player_num = player + 1;  
    athlete.team = (i % 2) + 1;  // 1 o 2 alternating
    athlete.best_time = 0;  // initialize
    if(i % 2 == 0) {
      team1[player] = athlete;
    } else if (i % 2 == 1) {
      team2[player] = athlete;
      player++;
    }
  }

  player = 0;
  for (int i = 0; i < num*2; i++) {
    if(i % 2 == 0) {
      if(pthread_create(&threads[i], NULL, generate_throw, &team1[player])){
        fprintf(stderr, "Error creating thread %d\n", i);
        return EXIT_FAILURE;
      }
    } else if (i % 2 == 1) {
      if(pthread_create(&threads[i], NULL, generate_throw, &team2[player])){
        fprintf(stderr, "Error creating thread %d\n", i);
        return EXIT_FAILURE;
      }
      player++;
    }
  }

  player = 0;
  for (int i = 0; i < num*2; i++) {
    void* best_time_v;
    pthread_join(threads[i], &best_time_v);

    if(i % 2 == 0) {
      team1[player].best_time = (double*) best_time_v;
    } else if(i % 2 == 1) {
      team2[player].best_time = (double*) best_time_v;
      player++;
    }
  }

  //modularize
  int contador1 = 0;
  int contador2 = 0;
  for (int i = 0; i < num; i++) {
    if(team1[i].best_time > team2[i].best_time) {
      contador1++;
    } else if(team1[i].best_time < team2[i].best_time) {
      contador2++;
    }  //else is a tie, no points
  }
  
  //modularize
  printf("result %d:%d, ", contador1, contador2);
  if(contador1 > contador2) {
    printf("team 1 wins\n");
  } else if (contador1 < contador2) {
    printf("team 2 wins\n");
  } else {
    printf("it's a tie");
  }

  for(int i = 0; i < num; i++){
    free(team1[i].best_time);
    free(team2[i].best_time);
  }

  return EXIT_SUCCESS;
}

double random_between(double min, double max) {
  return min + (max > min ? ((double) random() / RAND_MAX * (max - min)) : 0);
}

void* generate_throw(athlete_t *athlete){
  double min = 0.0;
  double max = 25.0;
  
  double one = random_between(min, max);
  double two = random_between(min, max);
  double three = random_between(min, max);

  double throws[] = {one, two, three};
  double *best_throw;
  best_throw = (double*) malloc(sizeof(double));
  *best_throw = one;

  for(int i = 1; i < 3; i++){
    if(*best_throw <= throws[i]){
      *best_throw = throws[i];
    }
  }

  printf("%d.%d: best shot put %.3fm\n", athlete->team, athlete->player_num
    , *best_throw);

  pthread_exit(best_throw);
}
