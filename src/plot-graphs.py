"""
File:   plot-graphs.py
Author: Martin Huleja (xhulejm00), FIT VUT
Note:   IAL - Minimum Platforms Problem

Reads measured CPU times from CSV files in output/ and generates
comparison graphs for random and sorted input data.
"""

import csv
import os
import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

def load_csv(path):
    """Loads (count, cpu_seconds) columns from a CSV file."""
    counts = []
    times = []

    with open(path, mode="r", encoding="utf-8") as file:
        reader = csv.DictReader(file)
        for row in reader:
            counts.append(int(row["count"]))
            times.append(float(row["cpu_seconds"]))

    return counts, times


def plot_graph(brute_force_csv, optimized_csv, title, output_path):
    """Plots brute-force vs. optimized execution times and saves the graph."""
    if not os.path.exists(brute_force_csv) or not os.path.exists(optimized_csv):
        print(f"Skipping {output_path}: missing input CSV files.")
        return

    bf_counts, bf_times = load_csv(brute_force_csv)
    opt_counts, opt_times = load_csv(optimized_csv)

    fig, ax = plt.subplots(figsize=(8, 4.8))

    ax.plot(bf_counts, bf_times, label="Brute force O(n²)", color="#D94E4E", linewidth=2.2, marker="o", markersize=5)
    ax.plot(opt_counts, opt_times, label="Optimized O(n log n)", color="#2563EB", linewidth=2.2, marker="o", markersize=5)

    ax.set_title(title, fontsize=13, fontweight="bold", pad=12)
    ax.set_xlabel("Number of trains (n)", fontsize=11)
    ax.set_ylabel("CPU time [s]", fontsize=11)

    ax.grid(True, linestyle="--", alpha=0.4)
    ax.spines["top"].set_visible(False)
    ax.spines["right"].set_visible(False)
    ax.legend(frameon=False, fontsize=10)

    fig.tight_layout()
    fig.savefig(output_path, dpi=300)
    plt.close(fig)
    print(f"Saved {output_path}")


def main():
    plot_graph(
        "output/brute-force-random.csv",
        "output/optimized-random.csv",
        "Minimum Platforms – Random Data",
        "output/graph-random.png",
    )
    plot_graph(
        "output/brute-force-sorted.csv",
        "output/optimized-sorted.csv",
        "Minimum Platforms – Sorted Data",
        "output/graph-sorted.png",
    )


if __name__ == "__main__":
    main()
