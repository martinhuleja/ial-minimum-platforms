/**
 * @file   minimum-platforms.h
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 */

#ifndef MINIMUM_PLATFORMS_H
#define MINIMUM_PLATFORMS_H

typedef struct {
  int *arrival;
  int *departure;
  unsigned count;
} Trains;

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

#endif // MINIMUM_PLATFORMS_H

/* End of file minimum-platforms.h */
