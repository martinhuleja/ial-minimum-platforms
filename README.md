# Minimum Platforms Problem

This repository contains a solution to the Minimum Platforms Problem from
[www.geeksforgeeks.org](https://www.geeksforgeeks.org/problems/minimum-platforms-1587115620/1).

## Dependencies

**GNU Make, GCC, Python 3 (+ external library `matplotlib`)** and the standard libraries of C and Python.
The dependencies match the configuration of the `merlin.fit.vut.cz` server.

## Testing program functionality

To test the functionality, simply run the **`make graphs`** command, which performs the following steps:

- compiles the program
- generates test data used in the algorithms
- benchmarks the input data on both the naive and optimized solutions with both random and sorted test data
- writes the measured execution time of the algorithms to output/*.csv files
- uses a Python script to generate graphs as output/*.pdf

Testing takes 1-2 minutes. To reduce the time, you can decrease the input size in [main.c](src/main.c#L35) on line 35. \
`make graphs` works regardless of the operating system or shell used.

---

The problem assignment and details of the solution are described in the [technical report](technicka-zprava.pdf).
