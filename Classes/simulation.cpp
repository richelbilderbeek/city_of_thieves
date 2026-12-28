#include "simulation.h"

#include <algorithm>
#include <cassert>
#include <fstream>
#include <functional>
#include <iterator>
#include <sstream>
#include <stdexcept>

#include "chapter.h"
#include "dice.h"
#include "game.h"
#include "helper.h"
#include "option.h"

namespace {

/// The author of the article must not know anything about the results of the
/// actual game, before the article is written.
/// Until then, only the example games of the article can be simulated.
const bool is_article_written{false};

/// The actual game has more chapters than this, the example games have less
const int max_n_chapters_of_example_game{100};

const std::string characters_header{"condition,skill,luck,potion,seed"};
const std::string strategy_header{
  "question,chapter,monster_index,monster_condition,n_rounds_until_escape,"
  "condition,initial_condition,skill,initial_skill,luck,initial_luck,"
  "gold,provisions,potion,items,choice"
};
const std::string results_header{"condition,skill,luck,potion,n_games,n_games_won"};

const std::vector<std::pair<QuestionType, std::string>> question_names{
  { QuestionType::other, "other" },
  { QuestionType::chapter, "chapter" },
  { QuestionType::use_luck_after_hit, "use_luck_after_hit" },
  { QuestionType::use_luck_after_being_hit, "use_luck_after_being_hit" },
  { QuestionType::escape, "escape" },
  { QuestionType::use_luck_when_escaping, "use_luck_when_escaping" }
};

const std::vector<std::pair<Item, std::string>> potion_names{
  { Item::stamina_potion, "health" },
  { Item::dexterity_potion, "skill" },
  { Item::luck_potion, "luck" }
};

[[noreturn]] void Stop(const std::string& message)
{
  throw std::runtime_error("ERROR: " + message);
}

std::vector<std::string> Split(const std::string& line)
{
  std::vector<std::string> v;
  std::string::size_type from{0};
  while (1)
  {
    const auto to = line.find(',', from);
    v.push_back(line.substr(from, to - from));
    if (to == std::string::npos) { return v; }
    from = to + 1;
  }
}

/// Read a comma-separated file with a certain header, returns the rows
std::vector<std::vector<std::string>> ReadCsv(
  const std::string& filename, const std::string& header
)
{
  std::ifstream file(filename);
  if (!file.is_open()) { Stop("cannot read file '" + filename + "'"); }
  const auto get_line = [&file](std::string& line)
  {
    if (!std::getline(file, line)) { return false; }
    if (!line.empty() && line.back() == '\r') { line.pop_back(); }
    return true;
  };
  std::string line;
  get_line(line);
  if (line != header)
  {
    Stop("the header of '" + filename + "' must be '" + header + "'");
  }
  const std::size_t n_columns{Split(header).size()};
  std::vector<std::vector<std::string>> rows;
  while (get_line(line))
  {
    rows.push_back(Split(line));
    if (rows.back().size() != n_columns)
    {
      Stop("wrong number of columns in '" + filename + "': '" + line + "'");
    }
  }
  return rows;
}

int ToInt(const std::string& s)
{
  const Helper h;
  if (!h.IsInt(s)) { Stop("'" + s + "' must be a whole number"); }
  return h.ToInt(s);
}

int ToOptionalInt(const std::string& s)
{
  return s.empty() ? -1 : ToInt(s);
}

QuestionType ToQuestionType(const std::string& s)
{
  for (const auto& p: question_names)
  {
    if (p.second == s && p.first != QuestionType::other) { return p.first; }
  }
  Stop("unknown question '" + s + "'");
}

Item ToPotion(const std::string& s)
{
  for (const auto& p: potion_names) { if (p.second == s) { return p.first; } }
  Stop("unknown potion '" + s + "'");
}

/// Is this a choice that can be made for a question?
bool IsChoice(const QuestionType question, const std::string& choice)
{
  if (question != QuestionType::chapter) { return choice == "yes" || choice == "no"; }
  return choice == "eat" || choice == "drink" || choice == "go_on" || Helper().IsInt(choice);
}

/// Is this option the one that is chosen?
bool IsChosen(const Option& option, const std::string& choice)
{
  const auto& consequence = option.GetConsequence();
  switch (consequence.GetType())
  {
    case ConsequenceType::yes: return choice == "yes";
    case ConsequenceType::no: return choice == "no";
    case ConsequenceType::eat_provision: return choice == "eat";
    case ConsequenceType::drink_potion: return choice == "drink";
    case ConsequenceType::leave: return choice == "go_on";
    case ConsequenceType::show_inventory: return false;
    default: return choice == std::to_string(consequence.GetNextChapter());
  }
}

} //~namespace

bool operator==(const SimulatedSituation& lhs, const SimulatedSituation& rhs) noexcept
{
  return lhs.question == rhs.question
    && lhs.chapter == rhs.chapter
    && lhs.monster_index == rhs.monster_index
    && lhs.monster_condition == rhs.monster_condition
    && lhs.n_rounds_until_escape == rhs.n_rounds_until_escape
    && lhs.condition == rhs.condition
    && lhs.initial_condition == rhs.initial_condition
    && lhs.skill == rhs.skill
    && lhs.initial_skill == rhs.initial_skill
    && lhs.luck == rhs.luck
    && lhs.initial_luck == rhs.initial_luck
    && lhs.gold == rhs.gold
    && lhs.provisions == rhs.provisions
    && lhs.potion == rhs.potion
    && lhs.items == rhs.items
  ;
}

std::size_t SimulatedSituationHash::operator()(
  const SimulatedSituation& situation
) const noexcept
{
  std::size_t hash{std::hash<std::bitset<256>>()(situation.items)};
  for (const int value: {
    static_cast<int>(situation.question), situation.chapter,
    situation.monster_index, situation.monster_condition,
    situation.n_rounds_until_escape,
    situation.condition, situation.initial_condition,
    situation.skill, situation.initial_skill,
    situation.luck, situation.initial_luck,
    situation.gold, situation.provisions }
  )
  {
    hash = (hash * 1000003) ^ static_cast<std::size_t>(value + 1);
  }
  return hash;
}

std::string ToStr(const SimulatedSituation& situation)
{
  const auto optional = [](const int i) { return i == -1 ? "" : std::to_string(i); };
  std::vector<std::string> items;
  for (std::size_t i = 0; i != situation.items.size(); ++i)
  {
    if (situation.items[i]) { items.push_back(ToStr(static_cast<Item>(i))); }
  }
  std::sort(std::begin(items), std::end(items));
  std::string item_names;
  for (const auto& item: items) { item_names += (item_names.empty() ? "" : " ") + item; }

  std::stringstream s;
  s
    << std::find_if(
         std::begin(question_names), std::end(question_names),
         [&situation](const auto& p) { return p.first == situation.question; }
       )->second << ','
    << situation.chapter << ','
    << optional(situation.monster_index) << ','
    << optional(situation.monster_condition) << ','
    << optional(situation.n_rounds_until_escape) << ','
    << situation.condition << ',' << situation.initial_condition << ','
    << situation.skill << ',' << situation.initial_skill << ','
    << situation.luck << ',' << situation.initial_luck << ','
    << situation.gold << ',' << situation.provisions << ','
    << situation.potion << ',' << item_names
  ;
  return s.str();
}

Strategy ReadStrategy(const std::string& filename)
{
  Strategy strategy;
  for (const auto& row: ReadCsv(filename, strategy_header))
  {
    SimulatedSituation s;
    s.question = ToQuestionType(row[0]);
    s.chapter = ToInt(row[1]);
    s.monster_index = ToOptionalInt(row[2]);
    s.monster_condition = ToOptionalInt(row[3]);
    s.n_rounds_until_escape = ToOptionalInt(row[4]);
    s.condition = ToInt(row[5]);
    s.initial_condition = ToInt(row[6]);
    s.skill = ToInt(row[7]);
    s.initial_skill = ToInt(row[8]);
    s.luck = ToInt(row[9]);
    s.initial_luck = ToInt(row[10]);
    s.gold = ToInt(row[11]);
    s.provisions = ToInt(row[12]);
    s.potion = row[13];
    if (s.potion != "none") { ToPotion(s.potion); }
    std::stringstream items(row[14]);
    std::string item;
    while (items >> item)
    {
      if (!IsItem(item)) { Stop("unknown item '" + item + "'"); }
      s.items.set(static_cast<std::size_t>(ToItem(item)));
    }
    const std::string choice{row[15]};
    if (!IsChoice(s.question, choice))
    {
      Stop("unknown choice '" + choice + "' for situation '" + ToStr(s) + "'");
    }
    if (!strategy.insert(std::make_pair(s, choice)).second)
    {
      Stop("situation '" + ToStr(s) + "' is present more than once");
    }
  }
  return strategy;
}

std::vector<SimulatedCharacter> ReadCharacters(const std::string& filename)
{
  std::vector<SimulatedCharacter> characters;
  for (const auto& row: ReadCsv(filename, characters_header))
  {
    ToPotion(row[3]);
    characters.push_back(
      { ToInt(row[0]), ToInt(row[1]), ToInt(row[2]), row[3], ToInt(row[4]) }
    );
  }
  return characters;
}

Simulation::Simulation(const std::string& chapter_folder, const Strategy& strategy)
  : m_chapter_folder{chapter_folder},
    m_chapters{},
    m_game{nullptr},
    m_question{},
    m_strategy{strategy}
{
  int n_chapters{0};
  for (int i = 1; i != 1000; ++i)
  {
    const std::string filename{m_chapter_folder + "/" + std::to_string(i) + ".txt"};
    if (std::ifstream(filename).is_open()) { ++n_chapters; }
  }
  if (!is_article_written && n_chapters > max_n_chapters_of_example_game)
  {
    Stop(
      "the actual game cannot be simulated yet, "
      "as the author of the article must not know the results. "
      "See 'is_article_written' in 'simulation.cpp'"
    );
  }
}

Simulation::~Simulation() = default;

int Simulation::CountWins(const SimulatedCharacter& character, const int n_games)
{
  Dice::Get()->SetSeed(character.seed);
  const bool use_auto_combat{false};
  const Character c(
    character.skill, character.condition, character.luck,
    ToPotion(character.potion), use_auto_combat
  );
  int n_wins{0};
  for (int i = 0; i != n_games; ++i)
  {
    if (PlayGame(c)) { ++n_wins; }
  }
  return n_wins;
}

const Chapter& Simulation::GetChapter(const int chapter_number)
{
  auto& chapter = m_chapters[chapter_number];
  if (chapter) { return *chapter; }

  const std::string filename{
    m_chapter_folder + "/" + std::to_string(chapter_number) + ".txt"
  };
  std::ifstream file(filename);
  if (!file.is_open()) { Stop("cannot read chapter file '" + filename + "'"); }
  std::stringstream text;
  text << file.rdbuf();

  chapter.reset(new Chapter(chapter_number, text.str()));

  // Chapters with random values roll the dice when these are read,
  // where chapters are read only once here.
  // The other features ask questions that are not in a strategy file.
  const auto type = chapter->GetType();
  if (text.str().find("random") != std::string::npos
    || !chapter->GetFighting().DoFightSequentially()
    || type == ChapterType::shop
    || type == ChapterType::pawn_shop
    || type == ChapterType::play_dice
  )
  {
    Stop("chapter file '" + filename + "' uses a feature that cannot be simulated yet");
  }
  return *chapter;
}

SimulatedSituation Simulation::GetSituation() const
{
  assert(m_game);
  const Character& c{m_game->GetCharacter()};
  SimulatedSituation s;
  s.question = m_question.type;
  s.chapter = m_game->GetCurrentChapterNumber();
  s.monster_index = m_question.monster_index;
  s.monster_condition = m_question.monster_condition;
  s.n_rounds_until_escape = m_question.n_rounds_until_escape;
  s.condition = c.GetCondition();
  s.initial_condition = c.GetInitialCondition();
  s.skill = c.GetSkillBase();
  s.initial_skill = c.GetInitialSkill();
  s.luck = c.GetLuckBase();
  s.initial_luck = c.GetInitialLuck();
  s.gold = c.GetGold();
  s.provisions = c.GetProvisions();
  s.potion = "none";
  for (const Item item: c.GetItems()) { s.items.set(static_cast<std::size_t>(item)); }
  for (const auto& p: potion_names)
  {
    const auto index = static_cast<std::size_t>(p.first);
    if (s.items[index])
    {
      s.items.reset(index);
      s.potion = p.second;
    }
  }
  return s;
}

bool Simulation::PlayGame(const Character& character)
{
  Game game(character);
  game.SetObserver(this);
  m_game = &game; /// !OCLINT game is only used in scope
  while (!game.HasWon() && !game.HasLost())
  {
    game.DoChapter(GetChapter(game.GetCurrentChapterNumber()));
  }
  m_game = nullptr;
  return game.HasWon();
}

Option Simulation::RequestOption(const std::vector<Option>& options)
{
  const SimulatedSituation situation{GetSituation()};
  m_question = Question();

  const auto iter = m_strategy.find(situation);
  if (iter == std::end(m_strategy))
  {
    Stop("situation '" + ToStr(situation) + "' is not in the strategy file");
  }
  const std::string& choice{iter->second};
  const auto is_chosen = [&choice](const Option& option) { return IsChosen(option, choice); };
  if (std::count_if(std::begin(options), std::end(options), is_chosen) != 1)
  {
    Stop(
      "choice '" + choice + "' must match exactly one option "
      "in situation '" + ToStr(situation) + "'"
    );
  }
  return *std::find_if(std::begin(options), std::end(options), is_chosen);
}

void Simulate(const std::vector<std::string>& arguments)
{
  if (arguments.size() != 5)
  {
    Stop(
      "use --simulate [chapter folder] [characters.csv] [strategy.csv] "
      "[number of games] [results.csv]"
    );
  }
  const auto characters = ReadCharacters(arguments[1]);
  const auto strategy = ReadStrategy(arguments[2]);
  const int n_games{ToInt(arguments[3])};
  if (n_games < 1) { Stop("the number of games must be at least 1"); }
  Simulation simulation(arguments[0], strategy);

  std::ofstream results(arguments[4]);
  if (!results.is_open()) { Stop("cannot write to file '" + arguments[4] + "'"); }
  results << results_header << '\n';
  for (const auto& c: characters)
  {
    const int n_games_won{simulation.CountWins(c, n_games)};
    results
      << c.condition << ',' << c.skill << ',' << c.luck << ',' << c.potion << ','
      << n_games << ',' << n_games_won << std::endl
    ;
  }
}
