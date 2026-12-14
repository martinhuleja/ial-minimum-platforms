/**
 * @file   brute-force-solution.c
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 */

#include "brute-force-solution.h"
#include "minimum-platforms.h"
#include <stdio.h>
#include <time.h>

unsigned brute_force_solution(Trains *trains) {
  unsigned platforms_needed = 0;
  unsigned current_platforms_count = 0;

  for (unsigned i = 0; i < trains->count; i++) {
    for (unsigned j = 0; j < trains->count; j++) {
      if (trains->arrival[i] >= trains->arrival[j] && trains->arrival[i] <= trains->departure[j]) {
        if (++current_platforms_count > platforms_needed) {
          platforms_needed++;
        }
      }
    } // for inner

    current_platforms_count = 0;
  } // for outer

  return platforms_needed;
} // brute_force_solution()

/* End of file brute-force-solution.c */
