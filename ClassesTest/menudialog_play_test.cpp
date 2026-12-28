#include "menudialog.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

#include "ai.h"
#include "character.h"
#include "dice.h"
#include "observer.h"
#include "option.h"
#include "scriptedobserver.h"

// Boost.Test does not play well with -Weffc++
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include <boost/test/unit_test.hpp>

namespace {

/// Work in a fresh temporary folder, so that created files
/// (such as Graph.dot and Graph.png) do not end up in the repository
struct TempFolder
{
  TempFolder()
    : m_original{std::filesystem::current_path()},
      m_path{std::filesystem::temp_directory_path() / "city_of_thieves_test"}
  {
    std::filesystem::create_directories(m_path);
    std::filesystem::current_path(m_path);
  }
  ~TempFolder()
  {
    std::filesystem::current_path(m_original);
    std::filesystem::remove_all(m_path);
  }
  TempFolder(const TempFolder&) = delete;
  TempFolder& operator=(const TempFolder&) = delete;
  const std::filesystem::path m_original;
  const std::filesystem::path m_path;
};

} //~namespace

BOOST_AUTO_TEST_CASE(test_menu_dialog_execute)
{
  const TempFolder folder;
  Dice::Get()->SetSeed(42);
  ScriptedObserver observer(
    {
      "Teaser", "Introduction", "Manual", "Hints", "About",
      "Create graph",
      "Start game",
      "No", "Yes", // Reject the first character, keep the second
      "Yes", // Auto combat
      "Quit"
    }
  );
  MenuDialog menu;
  menu.SetObserver(&observer);
  menu.Execute();
  BOOST_CHECK(observer.m_index == observer.m_script.size());
  BOOST_CHECK(observer.m_n_character_changes > 0);
  BOOST_CHECK(std::filesystem::exists("Graph.dot"));
}

BOOST_AUTO_TEST_CASE(test_menu_dialog_without_auto_combat)
{
  Dice::Get()->SetSeed(43);
  ScriptedObserver observer( { "Start game", "Yes", "No", "Quit" } );
  MenuDialog menu;
  menu.SetObserver(&observer);
  menu.Execute();
  BOOST_CHECK(observer.m_index == observer.m_script.size());
}

BOOST_AUTO_TEST_CASE(test_solve_game)
{
  const TempFolder folder;
  Dice::Get()->SetSeed(42);
  ScriptedObserver observer( { "Solve game", "Quit" } );
  MenuDialog menu;
  menu.SetMaxNumberOfSolveGames(3);
  menu.SetObserver(&observer);
  menu.Execute();
  BOOST_CHECK(std::filesystem::exists("Payoffs.dot"));
}

/// R6.1: the dice are seeded before the character is created
BOOST_AUTO_TEST_CASE(dice_are_seeded_before_creating_a_character)
{
  // A debug version always uses the same seed.
  // Hence, the state of the dice before starting a game must not matter
  std::vector<std::string> texts;
  for (const int seed: { 1, 2, 3 })
  {
    Dice::Get()->SetSeed(seed);
    ScriptedObserver observer( { "Start game", "Yes", "Yes", "Quit" } );
    MenuDialog menu;
    menu.SetObserver(&observer);
    menu.Execute();
    const std::string& text{observer.m_text};
    const auto from = text.find("Skill: ");
    BOOST_REQUIRE(from != std::string::npos);
    texts.push_back(text.substr(from, text.find("Keep this character?") - from));
  }
  BOOST_CHECK_EQUAL(texts[0], texts[1]);
  BOOST_CHECK_EQUAL(texts[0], texts[2]);
}

/// R6.2: The player's initial condition is 12 plus the sum of two dice rolls
BOOST_AUTO_TEST_CASE(initial_condition_is_twelve_plus_two_dice_rolls)
{
  // Reject many characters, to see many initial conditions
  const int n_rejected{200};
  std::vector<std::string> script(n_rejected, "No");
  script.insert(std::begin(script), "Start game");
  for (const std::string text: { "Yes", "Yes", "Quit" }) { script.push_back(text); }
  ScriptedObserver observer(script);
  MenuDialog menu;
  menu.SetObserver(&observer);
  menu.Execute();

  std::vector<int> conditions;
  const std::string label{"\nCondition: "};
  const std::string& text{observer.m_text};
  for (auto i = text.find(label); i != std::string::npos; i = text.find(label, i + 1))
  {
    conditions.push_back(std::stoi(text.substr(i + label.size(), 2)));
  }
  BOOST_REQUIRE(static_cast<int>(conditions.size()) > n_rejected);
  BOOST_CHECK_EQUAL(*std::min_element(std::begin(conditions), std::end(conditions)), 12 + 2);
  BOOST_CHECK_EQUAL(*std::max_element(std::begin(conditions), std::end(conditions)), 12 + 12);
}

#pragma GCC diagnostic pop
