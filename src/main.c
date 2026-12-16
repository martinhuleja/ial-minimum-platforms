/**
 * @file   main.c
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 *
 * Handles whole program flow from generating trains data, measuring time of both algorithms
 * to saving measured time to output file (used to generate a graph).
 */

#include "brute-force-solution.h"
#include "minimum-platforms.h"
#include "optimized-solution.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
  bool sorted = false;
  int repetitions = parse_input(argc, argv, &sorted);
  if (repetitions == -1) {
    return EXIT_FAILURE;
  }

  const Solver brute_force = {
      .name = "Brute force solution",
      .function = brute_force_solution,
      .output_path = sorted ? "output/brute-force-sorted.csv" : "output/brute-force-random.csv",
  };
  const Solver optimized = {
      .name = "Optimized solution",
      .function = optimized_solution,
      .output_path = sorted ? "output/optimized-sorted.csv" : "output/optimized-random.csv",
  };

  const unsigned trains_count[] = {500, 1000, 2500, 5000, 10000, 20000, 30000, 40000, 50000, 60000, 80000, 100000};
  const unsigned cases_count = sizeof(trains_count) / sizeof(trains_count[0]);

  Trains *trains = trains_init(trains_count[cases_count - 1]);
  if (trains == NULL) {
    return EXIT_FAILURE;
  }
  generate_trains_data(trains);

  int exit_code = EXIT_SUCCESS;
  unsigned platforms_needed_out = 0;
  remove(brute_force.output_path);
  remove(optimized.output_path);

  for (unsigned i = 0; i < cases_count; i++) {
    trains->count = trains_count[i];

    if (sorted && trains->count > 1) {
      quick_sort(trains->arrival, 0, (int)trains->count - 1);
      quick_sort(trains->departure, 0, (int)trains->count - 1);
    }

    int result = measure_and_log_time(&brute_force, trains, repetitions, &platforms_needed_out);
    if (result != EXIT_FAILURE) {
      result = measure_and_log_time(&optimized, trains, repetitions, &platforms_needed_out);
    }

    if (result == EXIT_FAILURE) {
      exit_code = EXIT_FAILURE;
      break;
    }
  } // for

  free_trains(trains);
  return exit_code;
} // main()

/* End of file main.c */
