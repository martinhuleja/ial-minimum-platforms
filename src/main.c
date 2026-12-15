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
#include <stdlib.h>

int main(int argc, char **argv) {
  int repetitions = 1;
  if (argc == 2) {
    repetitions = convert_string_to_int(argv[1]);
    if (repetitions == -1) {
      return EXIT_FAILURE;
    }
  }

  const Solver brute_force = {"Brute force solution", brute_force_solution, "output/brute-force-solution.csv"};
  const Solver optimized = {"Optimized solution", optimized_solution, "output/optimized-solution.csv"};

  const unsigned trains_count[] = {500, 1000, 2500, 5000, 10000, 20000, 30000, 40000, 50000, 100000};
  const unsigned cases_count = sizeof(trains_count) / sizeof(trains_count[0]);

  Trains *trains = trains_init(trains_count[cases_count - 1]);
  if (trains == NULL) {
    return EXIT_FAILURE;
  }
  generate_trains_data(trains);

  int exit_code = EXIT_SUCCESS;
  unsigned platforms_needed_out = 0;
  for (unsigned i = 0; i < cases_count; i++) {
    trains->count = trains_count[i];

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
