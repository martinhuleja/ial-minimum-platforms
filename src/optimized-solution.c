/**
 * @file   optimized-solution.c
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 */

#include "optimized-solution.h"

int median_of_three(int x, int y, int z) {
  if ((y <= x && x <= z) || (y >= x && x >= z)) {
    return x;
  }
  if ((x <= y && y <= z) || (x >= y && y >= z)) {
    return y;
  }
  return z;
} // median_of_three()

void partition(int *array, Index *idx) {
  int pseudo_median = median_of_three(array[idx->i], array[(idx->i + idx->j) / 2], array[idx->j]);

  do {
    while (array[idx->i] < pseudo_median) {
      idx->i++;
    }
    while (array[idx->j] > pseudo_median) {
      idx->j--;
    }
    if (idx->i <= idx->j) {
      int tmp = array[idx->i];
      array[idx->i] = array[idx->j];
      array[idx->j] = tmp;

      idx->i++;
      idx->j--;
    }
  } while (idx->i <= idx->j);
} // partition()

void quick_sort(int *array, int left, int right) {
  Index idx = {.left = left, .right = right, .i = left, .j = right};
  partition(array, &idx);

  if (idx.left < idx.j) {
    quick_sort(array, idx.left, idx.j);
  }
  if (idx.i < idx.right) {
    quick_sort(array, idx.i, idx.right);
  }
}

unsigned optimized_solution(Trains *trains) {
  if (trains->count > 1) {
    quick_sort(trains->arrival, 0, (int)trains->count - 1);
    quick_sort(trains->departure, 0, (int)trains->count - 1);
  }

  unsigned arrival_idx = 0;
  unsigned departure_idx = 0;
  unsigned platforms_needed = 0;
  unsigned current_platforms_count = 0;

  while (arrival_idx < trains->count) {
    if (trains->arrival[arrival_idx] <= trains->departure[departure_idx]) {
      if (++current_platforms_count > platforms_needed) {
        platforms_needed++;
      }
      arrival_idx++;
    } else { // arrival[i] > departure[j]
      current_platforms_count--;
      departure_idx++;
    }
  } // while

  return platforms_needed;
} // optimized_solution()

/* End of file optimized-solution.c */
