#!/usr/bin/env python3
"""Create the plot of the run-time speed history.

Adapted from Conquer Chess, at https://github.com/richelbilderbeek/conquer_chess

It reads `docs/misc/runtime_speed_profiles.csv`, which has one row per commit
that changed the run-time speed, from the oldest to the newest commit,
and creates `docs/misc/runtime_speed_profiles.png`.

Usage, from the root folder:

  ./scripts/create_runtime_speed_profile_plot.py
"""
import csv
import pathlib

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt  # noqa: E402

CSV_FILE = pathlib.Path("docs/misc/runtime_speed_profiles.csv")
PLOT_FILE = pathlib.Path("docs/misc/runtime_speed_profiles.png")
# The maximum time the calculation of a chapter can take, in milliseconds:
# the time in which the console version shows one character of text,
# see m_wait_character_secs in Classes/terminal.cpp
MAX_CHAPTER_TIME = 50.0
COLUMNS = {
    "Average chapter (ms)": "#1f77b4",
    "Median chapter (ms)": "#2ca02c",
    "Slowest chapter (ms)": "#d62728",
}


def main():
    with CSV_FILE.open(encoding="utf-8", newline="") as f:
        rows = list(csv.DictReader(f))
    fig, ax = plt.subplots(figsize=(8, 4))
    x = list(range(1, len(rows) + 1))
    for column, color in COLUMNS.items():
        ax.plot(x, [float(r[column]) for r in rows], marker="o", color=color, label=column.replace(" (ms)", ""))
    # Each commit is a timepoint, the commit numbers are not shown
    ax.set_xticks([])
    ax.set_xlabel("Commits that changed the run-time speed, from old to new")
    ax.set_ylabel("Time (ms)")
    # The vertical axis goes up to the maximum time a chapter can take,
    # shown as a horizontal dashed line
    highest = max([MAX_CHAPTER_TIME] + [float(r[c]) for r in rows for c in COLUMNS])
    ax.axhline(MAX_CHAPTER_TIME, color="black", linestyle="--", label="Maximum (one character of text)")
    # A chapter takes far less than the maximum time,
    # hence a logarithmic axis is needed to see the lines
    ax.set_yscale("log")
    ax.set_ylim(top=2.0 * highest)
    ax.legend()
    fig.tight_layout()
    fig.savefig(PLOT_FILE, dpi=100)
    print(f"Created {PLOT_FILE}")


main()
