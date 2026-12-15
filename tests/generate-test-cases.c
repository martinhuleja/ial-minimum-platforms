/**
 * @file   generate-test-cases.c
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 *
 * Generates test cases run by correctness-tests.c
 */

#include "brute-force-solution.h"
#include "minimum-platforms.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
  const Solver brute_force = {"Brute force solution", brute_force_solution, "output/brute-force-solution.csv"};

  const unsigned trains_count[] = {200, 300, 500, 1000};
  const unsigned cases_count = sizeof(trains_count) / sizeof(trains_count[0]);

  Trains *trains = trains_init(trains_count[cases_count - 1]);
  if (trains == NULL) {
    return EXIT_FAILURE;
  }
  generate_trains_data(trains);

  int exit_code = EXIT_SUCCESS;

  FILE *output = fopen("output/tests.txt", "a");
  if (output == NULL) {
    fprintf(stderr, "Couldn't open file %s.\n", "output/tests.txt");
    return EXIT_FAILURE;
  }

  // In case output file is empty, insert header
  if (fseek(output, 0, SEEK_END) == 0 && ftell(output) == 0) {
    fprintf(output, "test_name,arrival,departure,count,expected\n");
  }
  unsigned platforms_needed_out = 0;

  for (unsigned i = 0; i < cases_count; i++) {
    trains->count = trains_count[i];

    fprintf(output, "      {\"rand_%u_trains\", {(int[]){", trains->count);
    for (unsigned j = 0; j < trains->count; j++) {
      fprintf(output, "%d", trains->arrival[j]);
      if (j + 1 < trains->count) {
        fprintf(output, ", ");
      }
    }
    fprintf(output, "}, (int[]){");
    for (unsigned j = 0; j < trains->count; j++) {
      fprintf(output, "%d", trains->departure[j]);
      if (j + 1 < trains->count) {
        fprintf(output, ", ");
      }
    }
    fprintf(output, "}, %u}, ", trains->count);

    int result = measure_and_log_time(&brute_force, trains, 1, &platforms_needed_out);
    if (result == EXIT_FAILURE) {
      exit_code = EXIT_FAILURE;
      break;
    }
    fprintf(output, "%u},\n", platforms_needed_out);
  } // for

  fclose(output);
  free_trains(trains);
  return exit_code;
} // main()

/* End of file generate-test-cases.c */
