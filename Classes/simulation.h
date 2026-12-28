#ifndef SIMULATION_H
#define SIMULATION_H

#include <bitset>
#include <cstddef>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

#include "character.h"
#include "observer.h"

struct Chapter;
struct Game;

/// Lets the game play by itself, using choices from a file.
/// The files are described in 'docs/misc/simulation.md'

/// All that determines a choice
struct SimulatedSituation
{
  QuestionType question{QuestionType::other};
  int chapter{0};
  int monster_index{-1};
  int monster_condition{-1};
  int other_monster_condition{-1};
  int n_rounds_until_escape{-1};
  int n_rounds_left_in_time{-1};
  int n_dice_rounds_left{-1};
  int condition{0};
  int initial_condition{0};
  int skill{0}; ///Without that of the equipment
  int initial_skill{0};
  int luck{0}; ///Without that of the equipment
  int initial_luck{0};
  int gold{0};
  int provisions{0};
  int n_arrows{0};
  std::string potion{};
  std::bitset<256> items{}; ///Without the potion

  ///The monsters fought, sorted by name and separated by spaces.
  ///Only those that an option in the story depends on
  std::string monsters_fought{};
};

bool operator==(const SimulatedSituation& lhs, const SimulatedSituation& rhs) noexcept;

struct SimulatedSituationHash
{
  std::size_t operator()(const SimulatedSituation& situation) const noexcept;
};

/// Convert to a row of a strategy file, without the choice
std::string ToStr(const SimulatedSituation& situation);

/// The best choice for each situation
using Strategy = std::unordered_map<SimulatedSituation, std::string, SimulatedSituationHash>;

/// Read a strategy file
Strategy ReadStrategy(const std::string& filename);

/// A character that is simulated
struct SimulatedCharacter
{
  int condition;
  int skill;
  int luck;
  std::string potion;
  int seed;
};

/// Read a file with characters
std::vector<SimulatedCharacter> ReadCharacters(const std::string& filename);

/// Plays games by making the choices of a strategy.
/// Throws an exception if a situation is not in that strategy: it never guesses
struct Simulation final : public Observer
{
  Simulation(const std::string& chapter_folder, const Strategy& strategy);
  ~Simulation() override;
  Simulation(const Simulation&) = delete;
  Simulation& operator=(const Simulation&) = delete;

  /// Play a number of games. Returns the number of games won
  int CountWins(const SimulatedCharacter& character, const int n_games);

  private:

  /// The text of each chapter
  std::map<int, std::string> m_chapter_texts;

  /// The chapters that have been created
  std::map<int, std::unique_ptr<Chapter>> m_chapters;

  /// The monsters that an option in the story depends on
  std::set<std::string> m_important_monsters;

  /// The game that is played now
  const Game * m_game;

  Question m_question;
  const Strategy& m_strategy;

  void CharacterChanged(const Character&) override {} //Ignore
  const Chapter& GetChapter(const int chapter_number);
  int GetNumberOfCharsPerLine() const noexcept override { return 80; }
  SimulatedSituation GetSituation() const;
  bool PlayGame(const Character& character);
  Option RequestOption(const std::vector<Option>& options) override;
  void SetQuestion(const Question& question) override { m_question = question; }
  void ShowText(const std::string&) override {} //Ignore
  bool ShowsText() const noexcept override { return false; }
  void Wait() override {} //Ignore
};

/// Simulate all characters in a file and save the number of games won.
/// 'arguments' are the chapter folder, the characters file, the strategy file,
/// the number of games per character and the results file
void Simulate(const std::vector<std::string>& arguments);

#endif // SIMULATION_H
