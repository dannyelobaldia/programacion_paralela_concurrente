// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr CC-BY 4.0
#ifndef TEAM_SHOT_PUT_H
#define TEAM_SHOT_PUT_H
#define _DEFAULT_SOURCE

// HEADERS
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/random.h>
#include <time.h>

// STRUCTS
typedef struct athlete {
  int team;
  int player_num;
  double *best_time;
} athlete_t;

void* generate_throw(athlete_t *athlete);

/**
 * @brief Random numbers generator.
 * @param min Floor number for generation.
 * @param max Ceiling number for generation.
*/
double random_between(double min, double max);
#endif
