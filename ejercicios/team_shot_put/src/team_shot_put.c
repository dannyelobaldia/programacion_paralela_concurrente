// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr CC-BY 4.0

// HEADERS
#include "team_shot_put.h"

int main(int argc, char* argv[]) {
  // use system processors as reference
  int player_count = sysconf(_SC_NPROCESSORS_ONLN) / 2;
  if (player_count % 2 == 0) {
    player_count--;
  }
  srand(time(NULL));
  if (argc == 2) {
    if (sscanf(argv[1], "%d", &player_count) == 1) {
    } else {
      fprintf(stderr, "error: invalid thread count\n");
      return EXIT_FAILURE;
    }
  }

  if (player_count % 2 == 0) {
    fprintf(stderr, "error: athlete count must be odd\n");
    return EXIT_FAILURE;
  }

  // call manager for threads
  int error = create_threads(player_count);
  return error;
}  // end main()

int create_threads(int player_count) {
  // DECLARATIONS
  int error = EXIT_SUCCESS;
  // create an array of threads
  pthread_t* threads = (pthread_t*)
    malloc (player_count * sizeof(pthread_t) * 2);
  if (threads) {
    // create teams
    athlete_t* team1 = (athlete_t*) malloc (player_count * sizeof(athlete_t));
    athlete_t* team2 = (athlete_t*) malloc (player_count * sizeof(athlete_t));
    // create players
    int player = 0;
    for (int i = 0; i < player_count*2; i++) {
      athlete_t athlete;  // create athlete
      athlete.player_num = player + 1;
      athlete.team = (i % 2) + 1;  // 1 or 2 alternating
      athlete.best_time = 0;  // initialize
      if (i % 2 == 0) {  // is even
        team1[player] = athlete;
      } else if (i % 2 == 1) {  // is odd
        team2[player] = athlete;
        player++;
      }  // end if
    }  // end for

    // create threads
    player = 0;
    for (int i = 0; i < player_count*2; i++) {
      if (i % 2 == 0) {  // is even
        error = pthread_create(&threads[i], NULL, generate_throw
          , &team1[player]);
        if (error == EXIT_SUCCESS) {
        } else {
          fprintf(stderr, "Error creating thread %d\n", i);
          error = EXIT_FAILURE;
          break;
        }  // end if
      } else if (i % 2 == 1) {  // is odd
        error = pthread_create(&threads[i], NULL, generate_throw
          , &team2[player]);
        if (error == EXIT_SUCCESS) {
          player++;
        } else {
          fprintf(stderr, "Error creating thread %d\n", i);
          error = EXIT_FAILURE;
          break;
        }  // end if
      }  // end if
    }  // end for

    // join threads, receive results
    if (error == EXIT_SUCCESS) {
      player = 0;
      for (int i = 0; i < player_count*2; i++) {
        void* best_time_v;
        pthread_join(threads[i], &best_time_v);

        if (i % 2 == 0) {
          team1[player].best_time = (double*) best_time_v;
        } else if (i % 2 == 1) {
          team2[player].best_time = (double*) best_time_v;
          player++;
        }  // end if
      }  // end for
      // call print winner to calculate and print
      print_winner(team1, team2, player_count);
      // free memory
      for (int i = 0; i < player_count; i++) {
        free(team1[i].best_time);
        free(team2[i].best_time);
      }  // end for
      free(threads);
      free(team1);
      free(team2);
    }
  } else {
    fprintf(stderr, "Error: could not allocate %d threads\n", player_count * 2);
    error = EXIT_FAILURE;
  }  // end if
  return error;
} // end create_threads

double random_between(double min, double max) {
  return min + (max > min ? ((double) random() / RAND_MAX * (max - min)) : 0);
}  // end random_between()

void* generate_throw(void *athlete) {
  athlete_t *athlete_true = (athlete_t*) athlete;  // cast back
  // range
  double min = 0.0;
  double max = 25.0;
  // tries
  double one = random_between(min, max);
  double two = random_between(min, max);
  double three = random_between(min, max);
  double throws[] = {one, two, three};
  double *best_throw;
  best_throw = (double*) malloc(sizeof(double));
  *best_throw = one;

  // calculate best throw
  for (int i = 1; i < 3; i++) {
    if (*best_throw <= throws[i]) {
      *best_throw = throws[i];
    }
  }  // end for

  // print the best throw
  printf("%d.%d: best shot put %.3fm\n", athlete_true->team
    , athlete_true->player_num, *best_throw);

  pthread_exit(best_throw);
}  // end generate_throw()

void* print_winner(athlete_t *team1, athlete_t *team2, int num) {
  int contador1 = 0;
  int contador2 = 0;

  // count wins per team
  for (int i = 0; i < num; i++) {
    if (team1[i].best_time > team2[i].best_time) {
      contador1++;
    } else if (team1[i].best_time < team2[i].best_time) {
      contador2++;
    }  // else is a tie, no points
  }  // end for
  // print the winner
  printf("result %d:%d, ", contador1, contador2);
  if (contador1 > contador2) {
    printf("team 1 wins\n");
  } else if (contador1 < contador2) {
    printf("team 2 wins\n");
  } else {
    printf("it's a tie");  // not probable but technically possible
  }
  return 0;
}  // end print_winner()
