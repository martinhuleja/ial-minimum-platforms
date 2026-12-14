/**
 * @file   brute-force-solution.h
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 */

#ifndef BRUTE_FORCE_SOLUTION_H
#define BRUTE_FORCE_SOLUTION_H

#include "minimum-platforms.h"

/**
 * @brief  Solves Minimum platforms problem in O(n^2)
 *
 * @param  trains Trains arrivals and departures
 * @return Number of needed platforms
 */
unsigned brute_force_solution(Trains *trains);

#endif // BRUTE_FORCE_SOLUTION_H

/* End of file brute-force-solution.h */
