// Copyright 2021 Jeisson Hidalgo <jeisson.hidalgo@ucr.ac.cr> CC-BY 4.0
#include <omp.h>
#include <iostream>

int main(int argc, char* argv[]) {
  //* Funcion para obtener la cantidad de hilos/cpus del sistema con omp
  int thread_count = omp_get_max_threads();
  if (argc == 2) {
    thread_count = atoi(argv[1]);  //* obtener de linea de comandos
  }

  //* Concurrencia declarativa con omp
  /**
   * parallel: paralelizado
   * num_treads(thread_count): hilos a crear con el int thread_count como parametro
   */
  #pragma omp parallel num_threads(thread_count)
  {
    /**
     * critical(stdout): zona critica como la lograda con mutex
     * marcar stdout especifica el nombre de lo que se ejecuta y asegura que sea
     * exclusivo para esa directriz (no es exclusivo para otros critical con nombre)
     */
    #pragma omp critical(stdout)
    std::cout << "Hello from secondary thread " << omp_get_thread_num()  // funcion propia de cada hilo con su numero
      << " of " << omp_get_num_threads() << std::endl;  // funcion global de omp que contiene la cantidad de hilos de la seccion parallel
  }
}