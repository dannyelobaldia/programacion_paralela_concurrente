// Copyright 2024 Dannyel Obaldia <dannyel.obaldia@ucr.ac.cr CC-BY 3.0

#include "common.h"

useconds_t random_between(useconds_t min, useconds_t max) {
  return min + (max > min ? (random() % (max - min)) : 0);
}
