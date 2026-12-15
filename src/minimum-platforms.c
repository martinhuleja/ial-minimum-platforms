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

int measure_and_log_time(const Solver *solver, Trains *trains, unsigned *platforms_needed_out) {
  clock_t start = clock();
  unsigned platforms_needed = solver->function(trains);
  clock_t end = clock();
  *platforms_needed_out = platforms_needed;

  if (platforms_needed == 0) {
    fprintf(stderr, "%s failure for %u trains.\n", solver->name, trains->count);
    return EXIT_FAILURE;
  }

  double cpu_seconds = (double)(end - start) / CLOCKS_PER_SEC;

  FILE *output = fopen(solver->output_path, "a");
  if (output == NULL) {
    fprintf(stderr, "Couldn't open file %s.\n", solver->output_path);
    return EXIT_FAILURE;
  }

  // In case output file is empty, insert header
  if (fseek(output, 0, SEEK_END) == 0 && ftell(output) == 0) {
    fprintf(output, "count,cpu_seconds\n");
  }

  fprintf(output, "%u,%.6f\n", trains->count, cpu_seconds);
  fclose(output);

  return EXIT_SUCCESS;
} // measure_and_log_time()

/* End of file minimum-platforms.c */
