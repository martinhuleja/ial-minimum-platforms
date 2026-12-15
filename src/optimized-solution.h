/**
 * @file   optimized-solution.h
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 */

#ifndef OPTIMIZED_SOLUTION_H
#define OPTIMIZED_SOLUTION_H

#include "minimum-platforms.h"

typedef struct {
  int left;
  int right;
  int i;
  int j;
} Index;

/**
 * @brief Counts median of three numbers
 *
 * @param x First number
 * @param y Second number
 * @param z Third number
 * @return Median of X, Y, Z
 */
int median_of_three(int x, int y, int z);

/**
 * @brief Divides ARRAY into two parts
 *
 * @param array Array of integers to divide
 * @param idx Struct Index to read and save indexes
 */
void partition(int *array, Index *idx);

/**
 * @brief Sorts an ARRAY in O(n log n)
 *
 * @param array Array of integers
 * @param left  Start of sorting
 * @param right End of sorting
 */
void quick_sort(int *array, int left, int right);

/**
 * @brief  Solves Minimum platforms problem in O(n log n)
 *
 * Sorts ARRIVAL and DEPARTURE arrays using Quick sort.
 * Counts number of trains in a station.
 * Iterates through arrays in O(n).
 *
 * @param  trains Trains arrivals and departures
 * @return Number of needed platforms
 */
unsigned optimized_solution(Trains *trains);

#endif // OPTIMIZED_SOLUTION_H

/* End of file optimized-solution.h */
