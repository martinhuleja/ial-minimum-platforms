/**
 * @file   minimum-platforms.h
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 */

#ifndef MINIMUM_PLATFORMS_H
#define MINIMUM_PLATFORMS_H

#include <stdbool.h>

typedef struct {
  int *arrival;
  int *departure;
  unsigned count;
} Trains;

typedef unsigned (*solver_fn)(Trains *trains);

typedef struct {
  char *name;
  solver_fn function;
  const char *output_path;
} Solver;

/**
 * @brief Parses input
 *
 * @param argc Number of params
 * @param argv Arguments value
 * @param sorted Flag showing data should be sorted
 * @return Number of repetetions
 */
int parse_input(int argc, char **argv, bool *sorted);

/**
 * @brief Convert string to integer
 *
 * @param input String to convert
 * @returns Converted integer
 */
int convert_string_to_int(char *input);

/**
 * @brief  Allocates memory for struct Train, array arrival and departure
 * @return Allocated struct Trains
 */
Trains *trains_init(unsigned count);

/**
 * @brief Frees memory used for TRAINS
 * @param trains Struct Trains to free
 */
void free_trains(Trains *trains);

/**
 * @brief Generates arrivals and departures for TRAINS
 * @param trains Initialized struct Trains for trains data
 */
void generate_trains_data(Trains *trains);

/**
 * @brief Compare function used in qsort
 *
 * @param a First number
 * @param b Second number
 * @return 1 if a > b, 0 if a == b, -1 if a < b
 */
int compare_doubles(const void *a, const void *b);

/**
 * @brief Measures CPU time spend by SOLVER and logs it to output file
 *
 * @param solver Details about solver function to use
 * @param trains Details about trains
 * @param repetetions Number of measurement repetetions
 * @param platforms_needed_out Number of necessarily platforms
 * @return 0 on success, 1 on failure
 */
int measure_and_log_time(const Solver *solver, Trains *trains, int repetetions, unsigned *platforms_needed_out);

#endif // MINIMUM_PLATFORMS_H

/* End of file minimum-platforms.h */
