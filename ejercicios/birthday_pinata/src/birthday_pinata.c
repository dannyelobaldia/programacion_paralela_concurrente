// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0
#include "birthday_pinata.h"

int main(int argc, char* argv[]) {
  srand(time(NULL));
  int error = EXIT_SUCCESS;

  uint64_t thread_count = sysconf(_SC_NPROCESSORS_ONLN);
  uint64_t hit_count = 10000;  // for only one hit
  if (argc == 3) {
    if (sscanf(argv[1], "%" SCNu64, &thread_count) == 1) {
    } else {
      fprintf(stderr, "Error: invalid thread count\n");
      return 11;
    }
    if (sscanf(argv[2], "%" SCNu64, &hit_count) == 1) {
    } else {
      fprintf(stderr, "Error: invalid hit count\n");
      return 14;
    }
  }

  shared_data_t* shared_data = (shared_data_t*)calloc(1, sizeof(shared_data_t));

  if (shared_data) {
    shared_data->hit_count = hit_count;

    error = pthread_mutex_init(&shared_data->can_access_print, NULL);

    if (error != EXIT_SUCCESS) {
      fprintf(stderr, "Error: could not init mutex\n");
      return 13;
    }

    error = pthread_mutex_init(&shared_data->can_access_hit_count, NULL);

    if (error == EXIT_SUCCESS) {
      shared_data->thread_count = thread_count;
      error = create_threads(shared_data);
      // free memory destroy mutex object
      pthread_mutex_destroy(&shared_data->can_access_hit_count);
      pthread_mutex_destroy(&shared_data->can_access_print);
      free(shared_data);
    } else {
      fprintf(stderr, "Error: could not init mutex\n");
      return 13;
    }
  } else {
    fprintf(stderr, "Error: could not allocate shared data\n");
    return 12;
  }
  return error;
}  // end procedure main()

// procedure create_threads
int create_threads(shared_data_t* shared_data) {
  int error = EXIT_SUCCESS;
  // for thread_number := 0 to thread_count do
  pthread_t* threads = (pthread_t*)
    malloc(shared_data->thread_count * sizeof(pthread_t));
  private_data_t* private_data = (private_data_t*)
    calloc(shared_data->thread_count, sizeof(private_data_t));
  if (threads && private_data) {
    for (uint64_t thread_number = 0; thread_number < shared_data->thread_count
        ; ++thread_number) {
      private_data[thread_number].thread_number = thread_number;
      private_data[thread_number].shared_data = shared_data;
      // create_thread(greet, thread_number)
      error = pthread_create(&threads[thread_number], /*attr*/ NULL, hit
        , /*arg*/ &private_data[thread_number]);
      // printf("created thread %" PRIu64 "\n", thread_number);
      if (error == EXIT_SUCCESS) {
      } else {
        fprintf(stderr, "Error: could not create secondary thread\n");
        error = 21;
        break;
      }
    }

    for (uint64_t thread_number = 0; thread_number < shared_data->thread_count
        ; ++thread_number) {
      pthread_join(threads[thread_number], NULL);
    }

    free(private_data);
    free(threads);
  } else {
    fprintf(stderr, "Error: could not allocate %" PRIu64 " threads\n"
      , shared_data->thread_count);
    error = 22;
  }
  return error;
}  // end procedure create_threads()

// procedure hit:
void* hit(void* data) {
  assert(data);
  private_data_t* private_data = (private_data_t*) data;
  shared_data_t* shared_data = private_data->shared_data;
  uint64_t my_hits = 0, broke_it = FALSE;

  while (TRUE) {
    pthread_mutex_lock(&shared_data->can_access_hit_count);
    if (shared_data->hit_count > 0) {
      my_hits++;
      shared_data->hit_count--;
      if (shared_data->hit_count <= 0) {
        // broke the pinata
        broke_it = TRUE;
      }
    } else {
      pthread_mutex_unlock(&shared_data->can_access_hit_count);
      break;
    }
    pthread_mutex_unlock(&shared_data->can_access_hit_count);
  }

  pthread_mutex_lock(&shared_data->can_access_print);
  printf("Thread %" PRIu64 "/%" PRIu64 ": %" PRIu64 " hits"
    , private_data->thread_number, shared_data->thread_count, my_hits);

  if (broke_it == TRUE) {
    printf(", I broke the pinata\n");
  } else {
    printf("\n");
  }
  pthread_mutex_unlock(&shared_data->can_access_print);
  return NULL;
}  // end procedure hit()
