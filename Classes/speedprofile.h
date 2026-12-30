#ifndef SPEEDPROFILE_H
#define SPEEDPROFILE_H

#include <string>
#include <vector>

#include "walkthrough.h"

/// The walkthrough that is played to measure the run-time speed:
/// always the same route with the same dice rolls, without showing text
Walkthrough GetWalkthroughForProfile();

/// Measure how long it takes to calculate each chapter, in milliseconds.
/// Each duration is the average of that chapter in n_games games
std::vector<double> MeasureChapterDurations(const int n_games);

/// Summarize the durations of chapters, in milliseconds,
/// as the average, median and slowest chapter
std::string SummarizeChapterDurations(std::vector<double> durations);

#endif // SPEEDPROFILE_H
