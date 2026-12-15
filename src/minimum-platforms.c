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

void generate_trains_data(Trains *trains) {
  if (trains == NULL || trains->count == 0 || trains->arrival == NULL || trains->departure == NULL) {
    fprintf(stderr, "Couldn't generate trains data.\n");
    return;
  }

  const int minutes_per_day = 24 * 60;
  const int max_stay_minutes = 60;

  for (unsigned i = 0; i < trains->count; i++) {
    int arr_min = rand() % minutes_per_day;
    int remaining = (minutes_per_day - 1) - arr_min;
    int max_stay = (remaining < max_stay_minutes) ? remaining : max_stay_minutes;
    int departure_min = arr_min + (rand() % (max_stay + 1));

    trains->arrival[i] = (arr_min / 60) * 100 + (arr_min % 60);
    trains->departure[i] = (departure_min / 60) * 100 + (departure_min % 60);
  }
} // generate_trains_data()

/* End of file minimum-platforms.c */
