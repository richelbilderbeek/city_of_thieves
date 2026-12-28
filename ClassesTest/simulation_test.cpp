#include "simulation.h"

#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "helper.h"

// Boost.Test does not play well with -Weffc++
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include <boost/test/unit_test.hpp>

namespace {

const std::string example_games{"ClassesTest/example_games/"};
const std::string strategy_header{
  "question,chapter,monster_index,monster_condition,n_rounds_until_escape,"
  "condition,initial_condition,skill,initial_skill,luck,initial_luck,"
  "gold,provisions,potion,items,choice\n"
};
/// The part of a row that is the same for a character without any losses
const std::string healthy{"14,14,4,4,7,7,30,10,health,carralifs_sword shield,"};

/// A folder with files that is removed after use
struct TempFiles
{
  TempFiles()
    : m_path{std::filesystem::temp_directory_path() / "city_of_thieves_simulation_test"}
  {
    std::filesystem::remove_all(m_path);
    std::filesystem::create_directories(m_path);
  }
  ~TempFiles() { std::filesystem::remove_all(m_path); }
  TempFiles(const TempFiles&) = delete;
  TempFiles& operator=(const TempFiles&) = delete;

  /// Create a file, returns its name
  std::string Create(const std::string& name, const std::string& text) const
  {
    const std::string filename{Get(name)};
    std::ofstream(filename) << text;
    return filename;
  }
  std::string Get(const std::string& name) const { return (m_path / name).string(); }
  std::string GetFolder() const { return m_path.string(); }

  const std::filesystem::path m_path;
};

std::string ReadFile(const std::string& filename)
{
  std::ifstream file(filename);
  std::stringstream s;
  s << file.rdbuf();
  return s.str();
}

/// The error message of a function, empty if there is no error
std::string GetError(const std::function<void()>& f)
{
  try { f(); }
  catch (const std::runtime_error& e) { return e.what(); }
  return "";
}

bool Contains(const std::string& text, const std::string& what)
{
  return text.find(what) != std::string::npos;
}

/// Play games with the weakest character
int CountWins(
  const std::string& folder, const Strategy& strategy, const int n_games, const int seed = 1
)
{
  return Simulation(folder, strategy).CountWins( { 14, 4, 7, "health", seed }, n_games);
}

} //~namespace

/// Tests R15.9: The fraction of games won in the example games matches
/// the chance to win that is calculated for the article
BOOST_AUTO_TEST_CASE(simulation_matches_calculation_in_example_games)
{
  // The calculated chances to win of the weakest character
  const std::map<std::string, double> chances{
    { "no_danger", 1.0 },
    { "luck_test", 21.0 / 36.0 },
    { "two_fights", 0.237324247734 },
    { "different_streets", 1.0 }
  };
  const int n_games{4000};
  for (const auto& p: chances)
  {
    const std::string folder{example_games + p.first};
    const double chance{p.second};
    const auto strategy = ReadStrategy(folder + "/strategy.csv");
    const double fraction{static_cast<double>(CountWins(folder, strategy, n_games)) / n_games};
    const double standard_error{std::sqrt(chance * (1.0 - chance) / n_games)};
    BOOST_CHECK_SMALL(fraction - chance, (4.0 * standard_error) + 1e-12);
  }
}

/// Tests R15.7: No text is shown
BOOST_AUTO_TEST_CASE(simulation_does_not_show_text)
{
  const Strategy strategy;
  const Simulation simulation(example_games + "no_danger", strategy);
  const Observer& observer{simulation};
  BOOST_CHECK(!observer.ShowsText());
  BOOST_CHECK_EQUAL(observer.GetNumberOfCharsPerLine(), 80);
}

/// Tests R13.3: Games with the same random number generator seed give the same results
/// Tests R15.6: The seed of the random number generator is set per character,
/// so that the results are reproducible
BOOST_AUTO_TEST_CASE(simulation_is_reproducible)
{
  const std::string folder{example_games + "luck_test"};
  const auto strategy = ReadStrategy(folder + "/strategy.csv");
  const int n_wins{CountWins(folder, strategy, 1000, 1)};
  BOOST_CHECK_EQUAL(CountWins(folder, strategy, 1000, 1), n_wins);
  BOOST_CHECK(CountWins(folder, strategy, 1000, 2) != n_wins);
}

/// Tests R15.3: The simulation plays a given number of games for each character in a file
/// Tests R15.8: The simulation saves the number of games played and won per character to a file
BOOST_AUTO_TEST_CASE(simulate_saves_results)
{
  const TempFiles files;
  const std::string folder{example_games + "no_danger"};
  Simulate(
    { folder, folder + "/characters.csv", folder + "/strategy.csv", "10", files.Get("results.csv") }
  );
  BOOST_CHECK_EQUAL(
    ReadFile(files.Get("results.csv")),
    "condition,skill,luck,potion,n_games,n_games_won\n14,4,7,health,10,10\n"
  );
}

/// Tests R15.4: Each choice is made using a strategy file. If a situation is not in that
/// file, the simulation stops with an error. It never guesses
BOOST_AUTO_TEST_CASE(simulation_never_guesses)
{
  const TempFiles files;
  const std::string folder{example_games + "no_danger"};
  const auto play = [&](const std::string& rows)
  {
    const auto strategy = ReadStrategy(files.Create("strategy.csv", strategy_header + rows));
    return GetError([&]() { CountWins(folder, strategy, 1); });
  };
  // Chapter 74 is not present
  BOOST_CHECK(Contains(
    play("chapter,1,,,," + healthy + "go_on\n"),
    "situation 'chapter,74,,,,14,14,4,4,7,7,30,10,health,carralifs_sword shield' is not in"
  ));
  // Chapter 74 has no option to go to chapter 400, nor to go on
  for (const std::string choice: { "400", "go_on" })
  {
    BOOST_CHECK(Contains(
      play("chapter,1,,,," + healthy + "go_on\nchapter,74,,,," + healthy + choice + "\n"),
      "choice '" + choice + "' must match exactly one option"
    ));
  }
}

/// Tests R15.2: The chapter files can be in any folder.
/// This game has all kinds of choices
BOOST_AUTO_TEST_CASE(simulation_can_make_all_choices)
{
  const TempFiles files;
  files.Create("1.txt", "You fall. @\nnormal\nchange condition -4\nchange skill -1\ngoto 2\n");
  files.Create("2.txt", "A fight. @\nfight\nescape 1 3\nmonster troll 1 5 2\ngoto 4\n");
  files.Create("3.txt", "Fled. @\ngame_lost\n");
  files.Create("4.txt", "Won. @\nnormal\ngoto 400\n");
  files.Create("400.txt", "The end. @\ngame_won\n");
  const std::string items{"carralifs_sword shield,"};
  const auto play = [&](const std::string& escape)
  {
    // The player has 10003 skill, hence always hits
    const std::string rows{
      "chapter,1,,,,14,14,10000,10000,12,12,30,10,skill," + items + "go_on\n"
      "chapter,2,,,,10,14,9999,10000,12,12,30,10,skill," + items + "eat\r\n"
      "chapter,2,,,,14,14,9999,10000,12,12,30,9,skill," + items + "drink\n"
      "use_luck_after_hit,2,0,5,0,14,14,10000,10000,12,12,30,9,none," + items + "yes\n"
      "escape,2,0,1,0,14,14,10000,10000,11,12,30,9,none," + items + escape + "\n"
      "use_luck_when_escaping,2,0,1,0,14,14,10000,10000,11,12,30,9,none," + items + "no\n"
    };
    const auto strategy = ReadStrategy(files.Create("strategy.csv", strategy_header + rows));
    return Simulation(files.GetFolder(), strategy).CountWins(
      { 14, 10000, 12, "skill", 1 }, 10
    );
  };
  BOOST_CHECK_EQUAL(play("no"), 10);
  BOOST_CHECK_EQUAL(play("yes"), 0);
}

/// Tests R15.10: The actual game cannot be simulated, until the article is written
BOOST_AUTO_TEST_CASE(actual_game_cannot_be_simulated)
{
  const std::string error{GetError([]() { Simulation("Files", Strategy()); })};
  BOOST_CHECK(Contains(error, "the actual game cannot be simulated yet"));
}

/// Tests R15.11: If a chapter uses a feature that cannot be simulated yet,
/// the simulation stops with an error
BOOST_AUTO_TEST_CASE(unsupported_features_give_an_error)
{
  const TempFiles files;
  for (const std::string chapter: {
    "@\nnormal\nchange condition random[1-6]\ngoto 2\n",
    "@\nfight\nfight_both\nmonster a 1 1 2\nmonster b 1 1 2\ngoto 2\n",
    "@\nshop\nshop_items\nlantern 3 @\ngoto 2\n",
    "@\npawn_shop\nsell_items\nlantern 3 @\ngoto 2\n",
    "@\nplay_dice\ngoto 2\n" }
  )
  {
    files.Create("1.txt", chapter);
    BOOST_CHECK(Contains(
      GetError([&]() { CountWins(files.GetFolder(), Strategy(), 1); }),
      "uses a feature that cannot be simulated yet"
    ));
  }
}

/// Tests R15.12: If a file or argument is incorrect, the simulation stops with an error
BOOST_AUTO_TEST_CASE(incorrect_files_and_arguments_give_an_error)
{
  const TempFiles files;
  const std::string start{"chapter,1,,,,"};
  const std::string row{start + healthy + "go_on\n"};
  const std::map<std::string, std::string> errors{
    { row + row, "is present more than once" },
    { start + healthy + "jump\n", "unknown choice 'jump'" },
    { "escape,1,0,1,0," + healthy + "go_on\n", "unknown choice 'go_on'" },
    { "other,1,,,," + healthy + "go_on\n", "unknown question 'other'" },
    { "chapter,one,,,," + healthy + "go_on\n", "'one' must be a whole number" },
    { start + "14,14,4,4,7,7,30,10,beer,shield,go_on\n", "unknown potion 'beer'" },
    { start + "14,14,4,4,7,7,30,10,health,spaceship,go_on\n", "unknown item 'spaceship'" },
    { "chapter,1\n", "wrong number of columns" }
  };
  for (const auto& p: errors)
  {
    const std::string filename{files.Create("strategy.csv", strategy_header + p.first)};
    BOOST_CHECK(Contains(GetError([&]() { ReadStrategy(filename); }), p.second));
  }
  BOOST_CHECK(Contains(
    GetError([&]() { ReadCharacters(files.Create("characters.csv", "wrong\n")); }),
    "the header of"
  ));
  BOOST_CHECK(Contains(GetError([]() { ReadCharacters("absent.csv"); }), "cannot read file"));
  BOOST_CHECK(Contains(
    GetError([&]() { CountWins(files.GetFolder(), Strategy(), 1); }), "cannot read chapter file"
  ));

  const std::string folder{example_games + "no_danger"};
  const auto simulate = [&](const std::string& n_games, const std::string& results)
  {
    return GetError([&]()
      {
        Simulate(
          { folder, folder + "/characters.csv", folder + "/strategy.csv", n_games, results }
        );
      }
    );
  };
  BOOST_CHECK(Contains(simulate("0", files.Get("results.csv")), "at least 1"));
  BOOST_CHECK(Contains(simulate("1", files.Get("absent/results.csv")), "cannot write"));
  BOOST_CHECK(Contains(GetError([]() { Simulate( { "too", "few" } ); }), "use --simulate"));
}

#pragma GCC diagnostic pop
