/**
 * @file   minimum-platforms.c
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 */

#include "minimum-platforms.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

Trains *trains_init(unsigned count) {
  if (count <= 0) {
    return NULL;
  }

  Trains *trains = (Trains *)malloc(sizeof(Trains));
  if (trains == NULL) {
    fprintf(stderr, "Couldn't allocate struct Trains.\n");
    return NULL;
  }
  trains->arrival = (int *)malloc(count * sizeof(int));
  trains->departure = (int *)malloc(count * sizeof(int));
  if (trains->arrival == NULL || trains->departure == NULL) {
    fprintf(stderr, "Couldn't allocate int[] for arrival/departure");
    free_trains(trains);
    return NULL;
  }
  trains->count = count;
  return trains;
} // train_init()

void free_trains(Trains *trains) {
  if (trains != NULL) {
    free(trains->arrival);
    free(trains->departure);
    free(trains);
    trains = NULL;
  }
} // free_trains()

/* End of file minimum-platforms.c */
