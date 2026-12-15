/**
 * @file   minimum-platforms.c
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 */

#include "minimum-platforms.h"
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int parse_input(int argc, char **argv, bool *sorted) {
  int repetitions = 1;
  if (argc == 1) {
    return repetitions;
  }

  *sorted = false;
  bool repetitions_set = false;

  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "--sorted") == 0) {
      *sorted = true;
    } else if (!repetitions_set) {
      repetitions = convert_string_to_int(argv[i]);

      if (repetitions == -1) {
        return -1;
      }
      repetitions_set = true;
    } else {
      fprintf(stderr, "Invalid arguments. Usage: %s [N] [--sorted]\n", argv[0]);
      return -1;
    }
  }
  return repetitions;
} // parse_input()

int convert_string_to_int(char *input) {
  if (input == NULL || *input == '\0') {
    return -1;
  }

  char *endptr = NULL;
  errno = 0;
  long val = strtol(input, &endptr, 10);

  if (endptr == input || *endptr != '\0' || errno == ERANGE || val < INT_MIN || val > INT_MAX || val <= 0) {
    fprintf(stderr, "Invalid input. Use './minimum-platforms' for 1 repetition, "
                    "'./minimum-platforms N' for N repetitions (optionally '--sorted' for sorted data).\n");
    return -1;
  }

  return (int)val;
} // convert_string_to_int()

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

int compare_doubles(const void *a, const void *b) {
  double da = *(const double *)a;
  double db = *(const double *)b;
  return (da > db) - (da < db);
} // compare_doubles()

int measure_and_log_time(const Solver *solver, Trains *trains, int repetitions, unsigned *platforms_needed_out) {
  int arrival_copy[trains->count];
  int departure_copy[trains->count];
  memcpy(arrival_copy, trains->arrival, trains->count * sizeof(int));
  memcpy(departure_copy, trains->departure, trains->count * sizeof(int));

  double cpu_seconds_measured[repetitions];
  for (int i = 0; i < repetitions; i++) {
    clock_t start = clock();
    unsigned platforms_needed = solver->function(trains);
    clock_t end = clock();
    *platforms_needed_out = platforms_needed;

    if (platforms_needed == 0) {
      fprintf(stderr, "%s failure for %u trains.\n", solver->name, trains->count);
      return EXIT_FAILURE;
    }

    cpu_seconds_measured[i] = (double)(end - start) / CLOCKS_PER_SEC;
    memcpy(trains->arrival, arrival_copy, trains->count * sizeof(int));
    memcpy(trains->departure, departure_copy, trains->count * sizeof(int));
  }

  double cpu_seconds;
  if (repetitions == 1) {
    cpu_seconds = cpu_seconds_measured[0];
  } else {
    qsort(cpu_seconds_measured, (size_t)repetitions, sizeof(double), compare_doubles);

    if (repetitions % 2 == 0) {
      cpu_seconds = (cpu_seconds_measured[(repetitions / 2) - 1] + cpu_seconds_measured[repetitions / 2]) / 2.0;
    } else {
      cpu_seconds = cpu_seconds_measured[repetitions / 2];
    }
  }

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
