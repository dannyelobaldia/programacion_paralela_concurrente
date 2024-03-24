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
#include <unistd.h>

// STRUCTS
typedef struct athlete {
  int team;
  int player_num;
  double *best_time;
} athlete_t;

/**
 * @brief Managing function for thread creation and destruction.
 * @param player_count Number of players per team, inputted by user.
 * @return error =! 0 if there was a problem in execution.
*/
int create_threads(int player_count);

/**
 * @brief Generates 3 throws and chooses the best one
 * @param athlete The estruct athlete_t of a player
 * @return double *best_throw
*/
void* generate_throw(void *athlete);

/**
 * @brief Calculates the winners for each play and the best team
 * @param team1 Array of team 1 athletes
 * @param team2 Array of team 2 athletes
 * @param num Number of players per team
*/
void* print_winner(athlete_t *team1, athlete_t *team2, int num);

/**
 * @brief Random numbers generator.
 * @param min Floor number for generation.
 * @param max Ceiling number for generation.
*/
double random_between(double min, double max);
#endif
