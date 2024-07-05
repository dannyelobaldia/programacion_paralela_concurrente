// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr> CC-BY 4.0

/**
 * @file main.c
 * @brief Main function for goldbach_optimized
*/

// HEADERS

#include <errno.h>
#include <omp.h>
#include <stdio.h>
#include <mpi.h>


#include "goldbach_omp.h"

// MAIN
int64_t start(int64_t i, int64_t D, int64_t w) {
  return i * floor(D / w) + MIN(i, D % w);
}

int64_t finish(int64_t i, int64_t D, int64_t w) {
  return start(i+1, D, w);
}

int main(int argc, char* argv[]) {
  int error = EXIT_SUCCESS;
  int64_t thread_count = omp_get_max_threads();

  if (argc == 2) {
    if (sscanf(argv[1], "%" SCNu64, &thread_count) != 1) {
      fprintf(stderr, "Error: invalid thread count\n");
      return EXIT_FAILURE;
    }
  }

  shared_data_t* shared_data = (shared_data_t*)calloc(1, sizeof(shared_data_t));
  if (!shared_data) {
    fprintf(stderr, "Error: failed to allocate memory for shared data\n");
    return EXIT_FAILURE;
  }

  init_array_g(&shared_data->gold_arr);
  shared_data->num_total = 0;
  shared_data->thread_count = thread_count;

  if ((error = read_numbers(shared_data)) != EXIT_SUCCESS) {
    return error;
  }

  if (MPI_Init(&argc, &argv) != MPI_SUCCESS) {
    fprintf(stderr, "Error: could not initialize MPI\n");
    return EXIT_FAILURE;
  }

  int rank, size;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  if (size < 2) {
    if (rank == 0) {
      fprintf(stderr, "At least two MPI processes needed.\n");
    }
    MPI_Finalize();
    return EXIT_FAILURE;
  }

  if (rank == PRINCIPAL_PROCESS) {
    shared_data->sum_total = 0;
    int processes_working = size - 1;
    int tag = 0;

    for (int worker = 1; worker < size; worker++) {
      int64_t start_index = start(worker-1, shared_data->num_total, size-1);
      int64_t finish_index = finish(worker-1, shared_data->num_total, size-1);
      int64_t workload = finish_index - start_index;
      tag = worker * start_index;

      int64_t* workload_chunk = (int64_t*)malloc(workload * sizeof(int64_t));
      if (!workload_chunk) {
        fprintf(stderr, "Error: failed to allocate memory for workload chunk\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
      }

      int inside_index = 0;
      for(int i = start_index; i < finish_index; i++) {
        workload_chunk[inside_index++] = shared_data->gold_arr.numbers[i].number;
      }
      printf("sending process %d its workload with tag %d and start_index %" PRIu64 "\n", worker, tag, start_index);
      error = MPI_Send(&workload, 1, MPI_INT64_T, worker, tag, MPI_COMM_WORLD);
      if (error != EXIT_SUCCESS) {
        fprintf(stderr, "Error, could not perform MPI_Send workload to rank %d\n", worker);
      }
      error= MPI_Send(workload_chunk, workload, MPI_INT64_T, worker, tag, MPI_COMM_WORLD);
      if (error != EXIT_SUCCESS) {
        fprintf(stderr, "Error, could not perform MPI_Send workload chunk to rank %d\n", worker);
      }
      free(workload_chunk);
      tag++;
    }

    int receiving_tag = 0;

    for (int i = 0; i < shared_data->num_total; i++) {
      int array_size;
      MPI_Status status;

      printf("this is master waiting for %d\n", i);

      error = MPI_Recv(&array_size, 1, MPI_INT64_T, MPI_ANY_SOURCE, MPI_ANY_TAG, MPI_COMM_WORLD, &status);
      if (error != MPI_SUCCESS) {
        fprintf(stderr, "Error: MPI Recv error code %d\n", error);
        MPI_Finalize();
        return error;
      }
      receiving_tag = status.MPI_TAG;

      printf("this is process: %d receiving rank: %d\n", rank, receiving_tag);

      sum_t* sums = (sum_t*)malloc(array_size * sizeof(sum_t));
      if (!sums) {
        fprintf(stderr, "Error: failed to allocate memory for sums\n");
        MPI_Abort(MPI_COMM_WORLD, EXIT_FAILURE);
      }

      error = MPI_Recv(sums, array_size * sizeof(sum_t), MPI_BYTE, MPI_ANY_SOURCE, /*receiving_tag*/ MPI_ANY_TAG, MPI_COMM_WORLD, &status);
      if (error != MPI_SUCCESS) {
        fprintf(stderr, "Error: MPI Recv error code %d\n", error);
        MPI_Finalize();
        return error;
      }

      printf("this is process: %d having received rank: %d\n", rank, receiving_tag);

      add_sums(sums, &shared_data->gold_arr.numbers[receiving_tag], array_size);
      shared_data->sum_total += array_size;
      shared_data->gold_arr.numbers[receiving_tag].sum_total = array_size;

      receiving_tag++;
    }

    print_all(shared_data);   
  } else {
    printf("This is process rank: %d\n", rank);
    mpi_calculate_sums(thread_count);
    printf("Process rank %d is about to finalize\n", rank);
    //MPI_Finalize();
  }
  MPI_Finalize();
  return error;
}
