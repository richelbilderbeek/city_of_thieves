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
  "question,chapter,monster_index,monster_condition,other_monster_condition,"
  "n_rounds_until_escape,n_rounds_left_in_time,n_dice_rounds_left,"
  "condition,initial_condition,skill,initial_skill,luck,initial_luck,"
  "gold,provisions,n_arrows,potion,items,monsters_fought,choice\n"
};
/// The part of a row that is the same for a character without any losses
const std::string healthy{"14,14,4,4,7,7,30,10,0,health,carralifs_sword shield,,"};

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
    play("chapter,1,,,,,,," + healthy + "go_on\n"),
    "situation 'chapter,74,,,,,,,14,14,4,4,7,7,30,10,0,health,carralifs_sword shield,' is not in"
  ));
  // Chapter 74 has no option to go to chapter 400, nor to go on
  for (const std::string choice: { "400", "go_on" })
  {
    BOOST_CHECK(Contains(
      play("chapter,1,,,,,,," + healthy + "go_on\nchapter,74,,,,,,," + healthy + choice + "\n"),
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
  const std::string items{"carralifs_sword shield,,"};
  const auto play = [&](const std::string& escape)
  {
    // The player has 10003 skill, hence always hits
    const std::string rows{
      "chapter,1,,,,,,,14,14,10000,10000,12,12,30,10,0,skill," + items + "go_on\n"
      "chapter,2,,,,,,,10,14,9999,10000,12,12,30,10,0,skill," + items + "eat\r\n"
      "chapter,2,,,,,,,14,14,9999,10000,12,12,30,9,0,skill," + items + "drink\n"
      "use_luck_after_hit,2,0,5,,0,,,14,14,10000,10000,12,12,30,9,0,none," + items + "yes\n"
      "escape,2,0,1,,0,,,14,14,10000,10000,11,12,30,9,0,none," + items + escape + "\n"
      "use_luck_when_escaping,2,0,1,,0,,,14,14,10000,10000,11,12,30,9,0,none," + items + "no\n"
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

/// Tests R15.11: The simulation supports all features of the game: shops, the pawn shop, the ball, dice
/// and pill games, fighting two monsters at once, fights with a maximum number of rounds, fights with a changed
/// attack strength, random monsters,
/// random changes and options that depend on the monsters fought
BOOST_AUTO_TEST_CASE(simulation_supports_all_features)
{
  // Each made-up game has the best choices of one character in its strategy file,
  // and its chance to win, as calculated by a separate program
  for (const std::string name: { "fights", "shops_and_games" })
  {
    const std::string folder{"ClassesTest/made_up_games/" + name};
    const double chance{std::stod(ReadFile(folder + "/chance_to_win.txt"))};
    const auto strategy = ReadStrategy(folder + "/strategy.csv");
    const int n_games{4000};
    const double fraction{static_cast<double>(CountWins(folder, strategy, n_games)) / n_games};
    const double standard_error{std::sqrt(chance * (1.0 - chance) / n_games)};
    BOOST_CHECK(chance > 0.1 && chance < 0.9);
    BOOST_CHECK_SMALL(fraction - chance, 4.0 * standard_error);
  }
}

/// Helps to test R15.4: If multiple options go to the same chapter, the choice also has the name of what
/// is given up. If the choice is still unclear, the simulation stops with an error
BOOST_AUTO_TEST_CASE(choice_can_mention_what_is_given_up)
{
  const TempFiles files;
  files.Create("1.txt",
    "@\nnormal\noption A @ if shield change remove shield goto 2\n"
    "option B @ if carralifs_sword change remove carralifs_sword goto 2\n"
    "option C @ if provisions 2 change provisions -2 goto 2\n"
  );
  files.Create("2.txt",
    "@\nnormal\noption Yes @ if has shield goto 3\noption No @ if has_not shield goto 400\n"
  );
  files.Create("3.txt", "@\ngame_lost\n");
  files.Create("400.txt", "@\ngame_won\n");
  const std::string before{"14,14,4,4,7,7,30,"};
  const auto play = [&](const std::string& choice)
  {
    const auto strategy = ReadStrategy(files.Create("strategy.csv", strategy_header
      + "chapter,1,,,,,,," + before + "10,0,health,carralifs_sword shield,," + choice + "\n"
      + "chapter,2,,,,,,," + before + "10,0,health,carralifs_sword,,400\n"
      + "chapter,2,,,,,,," + before + "10,0,health,shield,,3\n"
      + "chapter,2,,,,,,," + before + "8,0,health,carralifs_sword shield,,3\n"
    ));
    return CountWins(files.GetFolder(), strategy, 1);
  };
  BOOST_CHECK_EQUAL(play("2 shield"), 1);
  BOOST_CHECK_EQUAL(play("2 carralifs_sword"), 0);
  BOOST_CHECK_EQUAL(play("2 provisions"), 0);
  for (const std::string choice: { "2", "2 mirror" })
  {
    BOOST_CHECK(Contains(GetError([&]() { play(choice); }), "must match exactly one option"));
  }
}

/// Helps to test R15.4: The simulation stops with an error if a strategy never ends
BOOST_AUTO_TEST_CASE(endless_strategy_gives_an_error)
{
  const TempFiles files;
  files.Create("1.txt", "@\nnormal\ngoto 65\n");
  files.Create("65.txt", "@\nnormal\noption Again @ goto 65\noption Stop @ goto 400\n");
  files.Create("400.txt", "@\ngame_won\n");
  const auto strategy = ReadStrategy(files.Create("strategy.csv", strategy_header
    + "chapter,65,,,,,,," + healthy + "65\n"
  ));
  BOOST_CHECK(Contains(
    GetError([&]() { CountWins(files.GetFolder(), strategy, 1); }), "does not end"
  ));
}

/// Tests R15.12: If a file or argument is incorrect, the simulation stops with an error
BOOST_AUTO_TEST_CASE(incorrect_files_and_arguments_give_an_error)
{
  const TempFiles files;
  const std::string start{"chapter,1,,,,,,,"};
  const std::string row{start + healthy + "go_on\n"};
  const std::map<std::string, std::string> errors{
    { row + row, "is present more than once" },
    { start + healthy + "jump\n", "unknown choice 'jump'" },
    { "escape,1,0,1,,0,,," + healthy + "go_on\n", "unknown choice 'go_on'" },
    { "other,1,,,,,,," + healthy + "go_on\n", "unknown question 'other'" },
    { "chapter,one,,,,,,," + healthy + "go_on\n", "'one' must be a whole number" },
    { start + "14,14,4,4,7,7,30,10,0,beer,shield,,go_on\n", "unknown potion 'beer'" },
    { start + "14,14,4,4,7,7,30,10,0,health,spaceship,,go_on\n", "unknown item 'spaceship'" },
    { "shop,1,,,,,,," + healthy + "beer\n", "unknown choice 'beer'" },
    { start + healthy + "2 beer\n", "unknown choice '2 beer'" },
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
    GetError([&]() { CountWins(files.GetFolder(), Strategy(), 1); }), "cannot read chapter 1"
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
