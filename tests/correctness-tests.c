/**
 * @file   correctness-tests.c
 * @author Martin Huleja (xhulejm00), FIT VUT
 * @note   IAL - Minimum Platforms Problem
 *
 * @brief  Checks if implemented algorithms return correct values
 */

#include "brute-force-solution.h"
#include "optimalized-solution.h"
#include "minimum-platforms.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

typedef struct {
  char *name;
  Trains trains;
  unsigned expected;
} TestCase;

/**
 * @brief Prints array of integers
 *
 * @param label Label of the array
 * @param array Array of integers to print
 * @param len   Length of the array
 */
void print_int_array(const char *label, const int *array, int len) {
  printf("  %s [", label);
  for (int i = 0; i < len; i++) {
    printf("%d%s", array[i], (i + 1 < len) ? ", " : "");
  }
  printf("]\n");
} // print_int_array()

/**
 * @brief Runs CASES usign given function SOLVER
 *
 * Checks return value and compares to expected one.
 * Prints failed tests details (or all tests, if DETAILED is true).
 *
 * @param suite_name Name of testing suite
 * @param solver Name of tested function
 * @param cases Test cases and its expected values
 * @param tests_count Number of test cases
 * @param detailed If true, prints details of test cases
 */
void run_suite(const char *suite_name, solver_fn solver, const TestCase *cases, unsigned tests_count, bool detailed) {
  unsigned passed = 0;
  unsigned failed = 0;

  printf("=== %s ===\n", suite_name);

  for (unsigned i = 0; i < tests_count; i++) {
    const TestCase *test_case = &cases[i];

    // Copy arrivals and departures in case of sorting
    int arrival_buffer[test_case->trains.count];
    int departure_buffer[test_case->trains.count];
    memcpy(arrival_buffer, test_case->trains.arrival, test_case->trains.count * sizeof(int));
    memcpy(departure_buffer, test_case->trains.departure, test_case->trains.count * sizeof(int));

    Trains work_trains = {arrival_buffer, departure_buffer, test_case->trains.count};

    // Execute testing and compare with expected value
    unsigned actual_value = solver(&work_trains);
    bool test_case_passed = actual_value == test_case->expected;

    char *result;
    if (test_case_passed) {
      passed++;
      result = "PASSED";
    } else {
      failed++;
      result = "FAILED";
    }

    // Print details of test case
    if (!test_case_passed || detailed) {
      printf("[%s] %s: expected = %d, actual = %d\n", result, test_case->name, test_case->expected, actual_value);
      print_int_array("arrival:  ", test_case->trains.arrival, test_case->trains.count);
      print_int_array("departure:", test_case->trains.departure, test_case->trains.count);
    }
  } // for

  printf("Summary: [PASSED] = %u, [FAILED] = %u\n", passed, failed);
} // run_suite()

int main(int argc, char **argv) {
  // Deduce if test cases details should be printed
  bool detailed = false;
  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--detailed") == 0) {
      detailed = true;
      break;
    }
  }

  // Set up test casess
  const TestCase tests[] = {
      {"sorted_disjoint", {(int[]){900, 1030}, (int[]){930, 1100}, 2}, 1},
      {"unsorted_disjoint", {(int[]){1030, 900}, (int[]){1100, 930}, 2}, 1},
      {"sorted_touching", {(int[]){900, 930}, (int[]){930, 1000}, 2}, 2},
      {"unsorted_touching", {(int[]){930, 900}, (int[]){1000, 930}, 2}, 2},
      {"example_6_trains", {(int[]){900, 940, 950, 1100, 1500, 1800}, (int[]){910, 1200, 1120, 1130, 1900, 2000}, 6}, 3},
      {"example_3_disjoint", {(int[]){900, 1235, 1100}, (int[]){1000, 1240, 1200}, 3}, 1},
      {"example_3_overlap", {(int[]){1000, 935, 1100}, (int[]){1200, 1240, 1130}, 3}, 3},
      {"multiple_trains", {(int[]){900, 930, 915, 1115, 1045, 1030}, (int[]){1030, 1115, 1000, 1200, 1130, 1115}, 6}, 4},
    };
  unsigned count = sizeof(tests) / sizeof(TestCase);

  // Exucute testing
  run_suite("Brute Force Solution", brute_force_solution, tests, count, detailed);
  if (!detailed) {
    printf("For details about test cases, use 'make test TEST_FLAGS=--detailed'.\n");
  }
  return 0;
} // main()

/* End of file correctness-tests.c */
