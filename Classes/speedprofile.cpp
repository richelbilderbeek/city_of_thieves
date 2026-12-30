#include "speedprofile.h"

#include <algorithm>
#include <cassert>
#include <chrono>
#include <numeric>
#include <sstream>

Walkthrough GetWalkthroughForProfile()
{
  const int seed{0};
  const bool silent{true};
  return Walkthrough(seed, GetBestCharacter(), silent);
}

std::vector<double> MeasureChapterDurations(const int n_games)
{
  assert(n_games > 0);
  std::vector<double> durations;
  for (int game = 0; game != n_games; ++game)
  {
    Walkthrough walkthrough{GetWalkthroughForProfile()};
    for (std::size_t i = 0; !walkthrough.IsDone(); ++i)
    {
      const auto start = std::chrono::steady_clock::now();
      walkthrough.DoChapter();
      const std::chrono::duration<double, std::milli> duration{
        std::chrono::steady_clock::now() - start
      };
      if (i == durations.size()) { durations.push_back(0.0); }
      durations[i] += duration.count() / n_games;
    }
  }
  return durations;
}

std::string SummarizeChapterDurations(std::vector<double> durations)
{
  assert(!durations.empty());
  std::sort(std::begin(durations), std::end(durations));
  const double sum{std::accumulate(std::begin(durations), std::end(durations), 0.0)};
  std::stringstream s;
  s << "Average chapter (ms): " << sum / static_cast<double>(durations.size()) << '\n'
    << "Median chapter (ms): " << durations[durations.size() / 2] << '\n'
    << "Slowest chapter (ms): " << durations.back() << '\n'
  ;
  return s.str();
}
