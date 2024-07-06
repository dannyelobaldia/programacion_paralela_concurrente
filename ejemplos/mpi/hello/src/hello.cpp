// Copyright 2021 Jeisson Hidalgo <jeisson.hidalgo@ucr.ac.cr> CC-BY 4.0

#include <mpi.h>
#include <iostream>

int main(int argc, char* argv[]) {
  //* MPI Initialize se le pasan los argumentos de entrada del main
  if (MPI_Init(&argc, &argv) == MPI_SUCCESS) { //* Devuelve un int, se pueden usar las convenciones de constantes de MPI
    int process_number = -1;
    //* Rank obtiene el numero de proceso
    //* COMM_WORLD es el "mundo" o comunicador al que pertenecen los procesos por defecto, este se puede especificar si es deseado 
    MPI_Comm_rank(MPI_COMM_WORLD, &process_number);
    //* Size obtiene el numero de procesos total
    int process_count = -1;
    MPI_Comm_size(MPI_COMM_WORLD, &process_count);
    //* Get processor name obtiene el identificador del procesador que lleva el proceso
    char process_hostname[MPI_MAX_PROCESSOR_NAME] = { '\0' };
    int hostname_length = -1;
    MPI_Get_processor_name(process_hostname, &hostname_length);

    std::cout << "Hello from main thread of process " << process_number
      << " of " << process_count << " on " << process_hostname << std::endl;
    //* Todo proceso de MPI se debe finalizar con MPI_Finalize()
    MPI_Finalize();
  } else {
    std::cerr << "error: could not init MPI" << std::endl;
  }
  return 0;
}