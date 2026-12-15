/**
 * @file   main.c
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 *
 * @brief  {{BRIEF}}
 */

#include "brute-force-solution.h"
#include "minimum-platforms.h"
#include "optimalized-solution.h"
#include <stdlib.h>

int main() {
  const unsigned trains_count[] = {500, 1000, 2500, 5000, 10000, 20000, 30000, 40000, 50000, 100000};
  const unsigned cases_count = sizeof(trains_count) / sizeof(trains_count[0]);

  Trains *trains = trains_init(trains_count[cases_count - 1]);
  if (trains == NULL) {
    return EXIT_FAILURE;
  }
  generate_trains_data(trains);

  free_trains(trains);
  return EXIT_SUCCESS;
} // main()

/* End of file main.c */
