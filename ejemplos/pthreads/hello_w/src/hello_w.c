// Copyright 2021 Jeisson Hidalgo <jeisson.hidalgo@ucr.ac.cr> CC-BY 4.0

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
// #include <unistd.h>

/**
 * @brief Proceso hijo que imprime un mensaje desde un thread secundario.
 * @param data Placeholder para datos a futuro.
 */
void* greet(void* data);

// procedure main:
/**
 * @brief Proceso padre que controla el thread hijo e imprime un mensaje.
*/
int main(void) {
  // create_thread(greet)
  pthread_t thread; /*Declaracion del thread hijo, identificador*/
  // Crear el thread con pthread. 
  int error = pthread_create(/*thread destino*/ &thread, /*attr prioridad*/ NULL
    , /*process*/ greet, /*arg*/ NULL);
  if (error == EXIT_SUCCESS) { // Si no hubo errores
    // print "Hello from main thread"
    // usleep(1);  // indeterminism
    printf("Hello from main thread\n");
    // Esperar al thread hijo para evitar condiciones de carrera
    pthread_join(/*thread a esperar*/ thread, /*value_ptr*/ NULL); 
  } else {
    // Mensaje de error
    fprintf(stderr, "Error: could not create secondary thread\n");
  }
  return error;
}  // end procedure

// procedure greet:
void* greet(void* data) {
  (void)data;
  // print "Hello from secondary thread"
  printf("Hello from secondary thread\n");
  return NULL; // No devuelve nada significativo
}  // end procedure
