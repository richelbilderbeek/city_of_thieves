#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "chapter.h"
#include "character.h"
#include "condition.h"
#include "consequence.h"
#include "dice.h"
#include "game.h"
#include "getfile.h"
#include "helper.h"
#include "menudialog.h"
#include "monster.h"
#include "option.h"
#include "route.h"
#include "scriptedobserver.h"
#include "walkthrough.h"

// Boost.Test does not play well with -Weffc++
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include <boost/test/unit_test.hpp>

namespace {

/// Also remembers the texts of all options that could be chosen
struct RecordingObserver : ScriptedObserver
{
  explicit RecordingObserver(const std::vector<std::string>& script, const int seed = 42)
    : ScriptedObserver(script, seed), m_options{}
  {
  }
  Option RequestOption(const std::vector<Option>& options) override
  {
    std::vector<std::string> texts;
    for (const auto& option: options) { texts.push_back(option.GetText()); }
    m_options.push_back(texts);
    return ScriptedObserver::RequestOption(options);
  }
  std::vector<std::vector<std::string>> m_options;
};

bool Contains(const std::string& text, const std::string& what)
{
  return text.find(what) != std::string::npos;
}

bool Contains(const std::vector<std::string>& v, const std::string& what)
{
  return std::find(std::begin(v), std::end(v), what) != std::end(v);
}

int Count(const std::string& text, const std::string& what)
{
  int n{0};
  for (auto i = text.find(what); i != std::string::npos; i = text.find(what, i + 1)) { ++n; }
  return n;
}

/// All numbers that follow a label in a text
std::vector<int> GetNumbersAfter(const std::string& text, const std::string& label)
{
  std::vector<int> v;
  for (auto i = text.find(label); i != std::string::npos; i = text.find(label, i + 1))
  {
    v.push_back(std::stoi(text.substr(i + label.size(), 3)));
  }
  return v;
}

/// Let a character play a chapter
void Do(const Chapter& chapter, Character& c, Observer& observer)
{
  chapter.SetObserver(&observer);
  c.SetObserver(&observer);
  chapter.Do(c);
}

/// A character that has lost skill, condition and luck
Character CreateWornOutCharacter(const Item potion, Observer& observer)
{
  Character c(7, 20, 12, potion);
  c.SetObserver(&observer);
  c.ChangeSkill(-3);
  c.ChangeCondition(-10);
  c.ChangeLuck(-5);
  return c;
}

/// Play the menu
RecordingObserver PlayMenu(const std::vector<std::string>& script)
{
  RecordingObserver observer(script);
  MenuDialog menu;
  menu.SetObserver(&observer);
  menu.Execute();
  return observer;
}

} //~namespace

/// Tests R2.3: The game can be won: there is a route from the first chapter to the last
BOOST_AUTO_TEST_CASE(the_game_can_be_won)
{
  const bool silent{true};
  Walkthrough w(0, GetBestCharacter(), silent, GetWinningRoute());
  BOOST_CHECK_EQUAL(GetCurrentChapter(w.Run()), 400);
}

/// Tests R4.1: The menu has the options to start the game, show the teaser, show the
/// introduction, show the manual, show the hints, show the about text and quit
/// Tests R4.2: Debug versions also have the options to create a graph of all chapters and to
/// let an AI solve the game
BOOST_AUTO_TEST_CASE(menu_has_all_options)
{
  const auto observer = PlayMenu( { "Quit" } );
  const std::vector<std::string> expected{
    "Start game", "Teaser", "Introduction", "Manual", "Hints", "About",
    "Create graph", "Solve game", "Quit"
  };
  BOOST_CHECK(observer.m_options.at(0) == expected);
}

/// Tests R4.3: When a game has ended, the player goes back to the main menu
/// Tests R6.7: The player chooses whether to use auto combat
BOOST_AUTO_TEST_CASE(goes_back_to_the_menu_after_a_game)
{
  const auto observer = PlayMenu( { "Start game", "Yes", "Yes", "Quit" } );
  BOOST_CHECK_EQUAL(observer.m_index, 4);
  BOOST_CHECK(observer.m_options.front() == observer.m_options.back());
  BOOST_CHECK(Contains(observer.m_text, "Do you want to play with auto combat?"));
}

/// Tests R5.4: Only options that the player can choose are shown, for example depending on gold,
/// items or monsters fought
BOOST_AUTO_TEST_CASE(only_valid_options_are_shown)
{
  const Chapter chapter(1000,
    "@ normal option Pay @ if gold 31 goto 2 option Shield @ if has shield goto 3 "
    "option Mirror @ if has mirror goto 4 option Friend @ if fought rat goto 5"
  );
  Character c(7, 20, 12, Item::luck_potion);
  RecordingObserver before( { "Shield" } );
  Do(chapter, c, before);
  const auto& options = before.m_options.at(0);
  BOOST_CHECK(Contains(options, "Shield"));
  BOOST_CHECK(!Contains(options, "Pay"));
  BOOST_CHECK(!Contains(options, "Mirror"));
  BOOST_CHECK(!Contains(options, "Friend"));
  c.ChangeGold(1);
  c.AddItem(Item::mirror);
  c.AddHasFought("rat");
  BOOST_CHECK_EQUAL(chapter.GetOptions().GetValidOptions(c).size(), 4);
}

/// Helps to test R5.4: having inspected the suit of armor on the fifth floor
/// does not prevent the player from walking back to the stairs on the fourth floor
BOOST_AUTO_TEST_CASE(can_walk_back_to_the_stairs_on_the_fourth_floor)
{
  Character c(7, 20, 12, Item::luck_potion);
  c.AddItem(Item::has_inspected_suit_of_armor);
  c.AddItem(Item::seen_mummy);
  for (const int chapter_number: { 96, 231 })
  {
    const Chapter chapter(chapter_number);
    const auto options = chapter.GetOptions().GetValidOptions(c);
    BOOST_CHECK_EQUAL(options.size(), 2);
    BOOST_CHECK(std::any_of(options.begin(), options.end(),
      [](const Option& option) { return option.GetNextChapter() == 197; }
    ));
  }
}

/// Helps to test R5.4: against the spirit stalker, firing the silver arrow is always possible,
/// as the forest that leads there can only be entered with all items needed to slay Zanbar Bone
BOOST_AUTO_TEST_CASE(forest_can_only_be_entered_with_the_silver_arrow)
{
  Character c(7, 20, 12, Item::luck_potion);
  for (const Item item: { Item::tattoo, Item::lotus_flower, Item::black_pearls, Item::hags_hair })
  {
    c.AddItem(item);
  }
  Character with_arrow(c);
  with_arrow.AddItem(Item::silver_arrow);
  int n_entrances{0};
  for (int i = 1; i != 450; ++i)
  {
    const std::string filename{"Files/" + std::to_string(i) + ".txt"};
    if (!std::filesystem::exists(filename)) { continue; }
    if (!Contains(GetFile(std::to_string(i)), "goto 201")) { continue; }
    ++n_entrances;
    const Chapter chapter(i);
    const auto can_enter = [&chapter](const Character& character)
    {
      const auto options = chapter.GetOptions().GetValidOptions(character);
      return std::any_of(options.begin(), options.end(),
        [](const Option& option) { return option.GetNextChapter() == 201; }
      );
    };
    BOOST_CHECK_MESSAGE(!can_enter(c), filename);
    BOOST_CHECK_MESSAGE(can_enter(with_arrow), filename);
  }
  BOOST_CHECK_EQUAL(n_entrances, 4);
}

/// Tests R6.1: The initial skill is 3 plus one dice roll
/// Tests R6.2: The player's initial condition is 12 plus the sum of two dice rolls
/// Tests R6.3: The initial luck is 6 plus one dice roll
/// Tests R6.4: The player sees how difficult the game will be with this character, as a percentage
/// Tests R6.5: The player can reject a character as often as wanted, after which a new character
/// is rolled
/// Tests R14.4: The lowest possible initial luck is 7. The player starts with 10 provisions
BOOST_AUTO_TEST_CASE(characters_are_rolled_with_dice)
{
  const int n_rejected{500};
  std::vector<std::string> script(n_rejected, "No");
  script.insert(std::begin(script), "Start game");
  for (const std::string s: { "Yes", "Yes", "Quit" }) { script.push_back(s); }
  const std::string text{PlayMenu(script).m_text};
  // The label, the lowest value and the highest value
  const std::vector<std::pair<std::string, std::pair<int, int>>> expected{
    { "\nSkill: ", { 3 + 1, 3 + 6 } },
    { "\nCondition: ", { 12 + 2, 12 + 12 } },
    { "\nLuck: ", { 6 + 1, 6 + 6 } }
  };
  BOOST_CHECK_EQUAL(Count(text, "Keep this character?"), n_rejected + 1);
  for (const auto& p: expected)
  {
    const auto values = GetNumbersAfter("\n" + text, p.first);
    BOOST_REQUIRE(static_cast<int>(values.size()) >= n_rejected);
    BOOST_CHECK_EQUAL(*std::min_element(std::begin(values), std::end(values)), p.second.first);
    BOOST_CHECK_EQUAL(*std::max_element(std::begin(values), std::end(values)), p.second.second);
  }
  for (const int difficulty: GetNumbersAfter(text, "\nDifficulty: "))
  {
    BOOST_CHECK(difficulty >= 0 && difficulty <= 100);
  }
  BOOST_CHECK_EQUAL(Character(7, 20, 12, Item::luck_potion).GetProvisions(), 10);
}

/// Tests R6.6: The player picks one of three potions: stamina, dexterity or luck
BOOST_AUTO_TEST_CASE(player_picks_one_of_three_potions)
{
  const auto observer = PlayMenu( { "Start game", "Yes", "Luck potion", "Yes", "Quit" } );
  const std::vector<std::string> expected{ "Stamina potion", "Dexterity potion", "Luck potion" };
  BOOST_CHECK(observer.m_options.at(2) == expected);
}

/// Tests R7.1: The base skill, condition and base luck never exceed their initial values
BOOST_AUTO_TEST_CASE(scores_never_exceed_their_initial_values)
{
  ScriptedObserver observer({});
  Character c{CreateWornOutCharacter(Item::luck_potion, observer)};
  c.SetObserver(&observer);
  c.ChangeSkill(100);
  c.ChangeCondition(100);
  c.ChangeLuck(100);
  BOOST_CHECK_EQUAL(c.GetSkillBase(), 7);
  BOOST_CHECK_EQUAL(c.GetCondition(), 20);
  BOOST_CHECK_EQUAL(c.GetLuckBase(), 12);
}

/// Tests R7.2: Equipment adds to the base skill
BOOST_AUTO_TEST_CASE(equipment_adds_to_skill)
{
  Character c(7, 20, 12, Item::luck_potion);
  BOOST_CHECK_EQUAL(c.GetSkill(), 7 + 1 + 2); // Shield and Carralif's sword
  c.AddItem(Item::chainmail_coat);
  c.AddItem(Item::magic_elven_boots);
  BOOST_CHECK_EQUAL(c.GetSkill(), 7 + 1 + 2 + 2 + 1);
  BOOST_CHECK_EQUAL(c.GetSkillBase(), 7);
}

/// Tests R7.5: Each time luck is tested, the base luck decreases by one
BOOST_AUTO_TEST_CASE(testing_luck_costs_one_luck)
{
  ScriptedObserver observer({});
  Character c(7, 20, 12, Item::luck_potion);
  c.SetObserver(&observer);
  c.TestLuck();
  BOOST_CHECK_EQUAL(c.GetLuckBase(), 11);
  c.TestLuck();
  BOOST_CHECK_EQUAL(c.GetLuckBase(), 10);
}

/// Tests R7.7: The player is dead when the condition is zero
BOOST_AUTO_TEST_CASE(player_is_dead_without_condition)
{
  Character c(7, 20, 12, Item::luck_potion);
  c.ChangeCondition(-19);
  BOOST_CHECK(!IsDead(c));
  c.ChangeCondition(-1);
  BOOST_CHECK(IsDead(c));
}

/// Tests R7.11: This equipment also changes the scores: the magic elven boots add 1 skill, the cursed
/// white silk glove costs 2 skill, the golden scorpion brooch adds 2 luck and the copper scorpion
/// brooch costs 1 luck
BOOST_AUTO_TEST_CASE(other_equipment_changes_skill_and_luck)
{
  // The effect on skill and on luck
  const std::map<Item, std::pair<int, int>> expected{
    { Item::magic_elven_boots, { 1, 0 } },
    { Item::cursed_white_silk_glove, { -2, 0 } },
    { Item::golden_scorpion_brooch, { 0, 2 } },
    { Item::copper_scorpion_brooch, { 0, -1 } }
  };
  const Character before(7, 20, 12, Item::luck_potion);
  for (const auto& p: expected)
  {
    Character after(before);
    after.AddItem(p.first);
    BOOST_CHECK_EQUAL(after.GetSkill() - before.GetSkill(), p.second.first);
    BOOST_CHECK_EQUAL(after.GetLuck() - before.GetLuck(), p.second.second);
  }
}

/// Tests R8.1: Eating a provision restores 4 condition points
BOOST_AUTO_TEST_CASE(eating_restores_four_condition)
{
  RecordingObserver observer( { "Eat provision", "Continue" } );
  Character c{CreateWornOutCharacter(Item::luck_potion, observer)};
  Do(Chapter(1000, "@ normal goto 2"), c, observer);
  BOOST_CHECK_EQUAL(c.GetCondition(), 10 + 4);
  BOOST_CHECK_EQUAL(c.GetProvisions(), 9);
}

/// Tests R8.2: Drinking the dexterity potion restores the base skill to its initial value
/// Tests R8.3: Drinking the stamina potion restores the condition to its initial value
/// Tests R8.4: Drinking the luck potion increases the initial luck by one, then restores the base
/// luck to that value
/// Tests R8.5: A potion can be used once
/// Tests R14.6: The player starts with one dose of the chosen potion, not two
BOOST_AUTO_TEST_CASE(each_potion_can_be_used_once)
{
  // The skill, condition and luck after drinking
  const std::map<Item, std::vector<int>> expected{
    { Item::dexterity_potion, { 7, 10, 7 } },
    { Item::stamina_potion, { 4, 20, 7 } },
    { Item::luck_potion, { 4, 10, 13 } }
  };
  for (const auto& p: expected)
  {
    ScriptedObserver observer({});
    Character c{CreateWornOutCharacter(p.first, observer)};
    c.SetObserver(&observer);
    BOOST_CHECK(c.HasPotion());
    c.DrinkPotion();
    BOOST_CHECK(!c.HasPotion());
    const std::vector<int> actual{ c.GetSkillBase(), c.GetCondition(), c.GetLuckBase() };
    BOOST_CHECK(actual == p.second);
  }
}

/// Tests R9.1: The player can view the inventory whenever there is a choice between options in the
/// story
BOOST_AUTO_TEST_CASE(inventory_can_be_viewed_when_there_is_a_choice)
{
  RecordingObserver observer( { "Inventory", "B" } );
  Character c(7, 20, 12, Item::stamina_potion);
  Do(Chapter(1000, "@ normal option A @ goto 2 option B @ goto 3"), c, observer);
  BOOST_CHECK_EQUAL(observer.m_index, 2);
  BOOST_CHECK(Contains(observer.m_text, "provisions: 10"));
}

/// Tests R9.2: The inventory shows the scores, gold, provisions, items and monsters fought
BOOST_AUTO_TEST_CASE(inventory_shows_everything)
{
  ScriptedObserver observer({});
  Character c(7, 20, 12, Item::luck_potion);
  c.SetObserver(&observer);
  c.AddItem(Item::mirror);
  c.AddHasFought("giant_rat");
  const std::string s{c.ShowInventory()};
  for (const std::string text: {
    "base: 7/7", "condition: 20/20", "base: 12/12", "gold pieces: 30", "provisions: 10",
    "mirror", "giant rat" }
  )
  {
    BOOST_CHECK(Contains(s, text));
  }
}

/// Tests R9.4: The inventory does not show that the copper scorpion brooch decreases luck
BOOST_AUTO_TEST_CASE(inventory_does_not_show_the_effect_of_the_copper_brooch)
{
  Character c(7, 20, 12, Item::luck_potion);
  c.AddItem(Item::copper_scorpion_brooch);
  BOOST_CHECK_EQUAL(c.GetLuck(), 12 - 1);
  const std::string s{c.ShowInventory()};
  BOOST_CHECK(Contains(s, "copper scorpion brooch"));
  BOOST_CHECK(!Contains(s, "copper scorpion brooch: -1"));
}

/// Tests R9.5: An item can be carried only once
/// Tests R11.1: A shop only offers items that the player can afford and does not have yet
/// Tests R11.3: The player can always leave a shop
BOOST_AUTO_TEST_CASE(shop_offers_items_once)
{
  const Chapter chapter(1000, "@ shop shop_items mirror 5 lantern 25 garlic 31 @ goto 2");
  RecordingObserver observer( { "Buy mirror for 5 gold pieces", "Leave" } );
  Character c(7, 20, 12, Item::stamina_potion);
  Do(chapter, c, observer);
  const std::vector<std::string> first{
    "Leave", "Buy mirror for 5 gold pieces", "Buy lantern for 25 gold pieces"
  };
  const std::vector<std::string> second{ "Leave", "Buy lantern for 25 gold pieces" };
  BOOST_REQUIRE_EQUAL(observer.m_options.size(), 2);
  BOOST_CHECK(observer.m_options[0] == first);
  BOOST_CHECK(observer.m_options[1] == second);
  BOOST_CHECK(HasItem(c, Item::mirror));
  BOOST_CHECK_EQUAL(c.GetGold(), 25);
}

/// Tests R10.1: The attack strength of the player and of a monster is the skill plus two dice rolls.
/// A magic helmet and the better shields add to that of the player
BOOST_AUTO_TEST_CASE(attack_strength_is_skill_plus_two_dice)
{
  const Character c(7, 20, 12, Item::luck_potion);
  Character with_helmet(c);
  with_helmet.AddItem(Item::magic_helmet);
  const Monster monster("rat", 5, 5, 2, false);
  for (int seed = 0; seed != 20; ++seed)
  {
    Dice::Get()->SetSeed(seed);
    const int first_throw{Dice::Get()->Throw()};
    const int sum{first_throw + Dice::Get()->Throw()};
    Dice::Get()->SetSeed(seed);
    BOOST_CHECK_EQUAL(c.CalcAttackStrength(), c.GetSkill() + sum);
    Dice::Get()->SetSeed(seed);
    BOOST_CHECK_EQUAL(with_helmet.CalcAttackStrength(), c.GetSkill() + 1 + sum);
    Dice::Get()->SetSeed(seed);
    BOOST_CHECK_EQUAL(monster.CalcAttackStrength(), 5 + sum);
  }
}

/// Tests R10.2: The one with the highest attack strength wounds the other. If these are equal, nobody
/// is wounded
/// Tests R10.3: A wound costs a monster 2 condition points, and costs the player the attack damage of
/// the monster, which is usually 2
BOOST_AUTO_TEST_CASE(highest_attack_strength_wounds_the_other)
{
  ScriptedObserver observer({});
  Character c(7, 200, 12, Item::stamina_potion, true);
  Dice::Get()->SetSeed(42);
  Do(Chapter(1000, "@ fight monster rat 10 100 3 goto 2"), c, observer);
  const auto player = GetNumbersAfter(observer.m_text, "You attack with strength ");
  const auto monster = GetNumbersAfter(observer.m_text, "rat attacks with strength ");
  BOOST_REQUIRE_EQUAL(player.size(), monster.size());
  int n_hit{0};
  int n_be_hit{0};
  for (std::size_t i = 0; i != player.size(); ++i)
  {
    if (player[i] > monster[i]) { ++n_hit; }
    if (player[i] < monster[i]) { ++n_be_hit; }
  }
  BOOST_CHECK(n_hit + n_be_hit < static_cast<int>(player.size())); // Some are equal
  BOOST_CHECK_EQUAL(Count(observer.m_text, "You did the rat 2 points of damage"), n_hit);
  BOOST_CHECK_EQUAL(Count(observer.m_text, "The rat did 3 points of damage"), n_be_hit);
  BOOST_CHECK_EQUAL(n_hit, 50);
  BOOST_CHECK_EQUAL(c.GetCondition(), 200 - (3 * n_be_hit));
}

/// Tests R10.9: Multiple monsters are fought one after another, or at the same time. In the latter
/// case, all monsters attack in each round, yet the player can wound only one
BOOST_AUTO_TEST_CASE(monsters_are_fought_in_turn_or_at_the_same_time)
{
  const std::string monsters{"monster rat 1 4 2 monster bat 1 4 2 goto 2"};
  const auto fight = [&](const std::string& type)
  {
    ScriptedObserver observer({});
    // Too strong to be hit
    Character c(100, 20, 12, Item::stamina_potion, true);
    Do(Chapter(1000, "@ fight " + type + monsters), c, observer);
    return observer.m_text;
  };
  const std::string in_turn{fight("")};
  BOOST_CHECK(in_turn.find("You hit the bat") > in_turn.find("You defeated the rat"));
  BOOST_CHECK(!Contains(in_turn, "You resisted the bat"));
  const std::string at_once{fight("fight_both ")};
  BOOST_CHECK_EQUAL(Count(at_once, "You resisted the bat"), 2);
  BOOST_CHECK(at_once.find("You resisted the bat") < at_once.find("You defeated the rat"));
  BOOST_CHECK(at_once.find("You hit the bat") > at_once.find("You defeated the rat"));
}

/// Tests R10.10: A monster with a fiery breath does 2 extra damage per round, with a chance of one
/// half
BOOST_AUTO_TEST_CASE(fiery_breath_hits_half_of_the_times)
{
  ScriptedObserver observer({});
  // Too strong to be hit in another way
  Character c(100, 1000, 12, Item::stamina_potion, true);
  Dice::Get()->SetSeed(42);
  Do(Chapter(1000, "@ fight monster dragon 1 802 2+fire goto 2"), c, observer);
  const int n_breaths{Count(observer.m_text, "The monster uses its fiery breath")};
  const int n_hits{Count(observer.m_text, "The fire hits you!")};
  BOOST_CHECK_EQUAL(n_breaths, 400);
  BOOST_CHECK(std::abs(n_hits - 200) < 40); // Four standard errors
  BOOST_CHECK_EQUAL(c.GetCondition(), 1000 - (2 * n_hits));
}

/// Tests R10.11: The silver scorpion brooch restores 1 condition point after each battle, yet does
/// not resurrect the player
BOOST_AUTO_TEST_CASE(silver_brooch_heals_but_does_not_resurrect)
{
  const Chapter chapter(1000, "@ fight monster rat 20 1 2 goto 2");
  for (const int skill: { 100, -100 })
  {
    ScriptedObserver observer({ "Continue" });
    Character c(skill, 20, 12, Item::luck_potion, true);
    c.SetObserver(&observer);
    c.AddItem(Item::silver_scorpion_brooch);
    c.ChangeCondition(-10);
    Do(chapter, c, observer);
    BOOST_CHECK_EQUAL(c.GetCondition(), skill == 100 ? 11 : 0);
  }
}

/// Tests R10.12: The game keeps track of how many monsters are fought
BOOST_AUTO_TEST_CASE(counts_monsters_fought)
{
  ScriptedObserver observer({});
  // Too strong to be hit
  Character c(100, 20, 12, Item::stamina_potion, true);
  c.SetObserver(&observer);
  BOOST_CHECK(Contains(c.ShowInventory(), "monsters fought: 0"));
  Do(Chapter(1000, "@ fight monster rat 1 1 2 monster bat 1 1 2 goto 2"), c, observer);
  BOOST_CHECK(Contains(c.ShowInventory(), "monsters fought: 2"));
  // Monsters with the same name, for example city guards, are counted each time
  Do(Chapter(1001, "@ fight monster rat 1 1 2 goto 3"), c, observer);
  BOOST_CHECK(Contains(c.ShowInventory(), "monsters fought: 3"));
  Do(Chapter(1002, "@ fight fight_both monster rat 1 1 2 monster bat 1 1 2 goto 4"), c, observer);
  BOOST_CHECK(Contains(c.ShowInventory(), "monsters fought: 5"));
}

/// Tests R10.13: The story can have a maximum number of rounds for a fight. When the player wins later
/// than that, the story continues at another chapter
BOOST_AUTO_TEST_CASE(winning_a_fight_too_late_leads_to_another_chapter)
{
  // Each round, the player does two damage
  for (const int n_rounds: { 1, 5, 6, 7, 8 })
  {
    ScriptedObserver observer({});
    // Too strong to be hit
    Character c(100, 20, 12, Item::stamina_potion, true);
    const std::string condition{std::to_string(2 * n_rounds)};
    Do(Chapter(1000, "@ fight monster rat 1 " + condition + " 2 max_rounds 6 3 goto 2"), c, observer);
    BOOST_CHECK_EQUAL(c.GetChapters().back(), n_rounds <= 6 ? 2 : 3);
  }
}

/// Helps to test R10.13: the noise of a fight of more than six rounds at the gate attracts more guards
BOOST_AUTO_TEST_CASE(a_long_fight_at_the_gate_attracts_more_guards)
{
  Dice::Get()->SetSeed(42);
  int n_in_time{0};
  const int n_fights{100};
  for (int i = 0; i != n_fights; ++i)
  {
    ScriptedObserver observer({});
    Character c(5, 1000, 12, Item::stamina_potion, true);
    Do(Chapter(10), c, observer);
    const bool is_in_time{Count(observer.m_text, "Fight round #") <= 6};
    BOOST_CHECK_EQUAL(c.GetChapters().back(), is_in_time ? 212 : 130);
    if (is_in_time) { ++n_in_time; }
  }
  BOOST_CHECK(n_in_time > 0);
  BOOST_CHECK(n_in_time < n_fights);
}

/// Tests R7.10: This equipment adds to the skill: Carralif's sword 2, the ordinary sword 1 and the
/// chainmail coat 2
BOOST_AUTO_TEST_CASE(swords_and_chainmail_coat_add_skill)
{
  ScriptedObserver observer({});
  Character c(7, 20, 12, Item::luck_potion);
  c.SetObserver(&observer);
  c.RemoveItem(Item::shield);
  BOOST_CHECK_EQUAL(c.GetSkill(), 7 + 2);
  // Only the best sword counts
  c.AddItem(Item::ordinary_sword);
  BOOST_CHECK_EQUAL(c.GetSkill(), 7 + 2);
  c.RemoveItem(Item::carralifs_sword);
  BOOST_CHECK_EQUAL(c.GetSkill(), 7 + 1);
  c.RemoveItem(Item::ordinary_sword);
  BOOST_CHECK_EQUAL(c.GetSkill(), 7);
  c.AddItem(Item::chainmail_coat);
  BOOST_CHECK_EQUAL(c.GetSkill(), 7 + 2);
}

/// Tests R12.9: When the pirate surprises the player (chapter 152), 2 points are deducted from the
/// attack strength of the player during each attack round
BOOST_AUTO_TEST_CASE(surprised_by_the_pirate_two_attack_strength_is_deducted)
{
  for (const Item sword: { Item::carralifs_sword, Item::ordinary_sword })
  {
    // The attack strengths of the player in the first two rounds, with the same dice rolls
    const auto get_strengths = [&](const Chapter& chapter, const int next_chapter)
    {
      ScriptedObserver observer({});
      // Too strong to be hit
      Character c(100, 20, 12, Item::luck_potion, true);
      c.SetObserver(&observer);
      c.RemoveItem(Item::carralifs_sword);
      c.AddItem(sword);
      Dice::Get()->SetSeed(42);
      Do(chapter, c, observer);
      BOOST_CHECK_EQUAL(c.GetChapters().back(), next_chapter);
      BOOST_CHECK(HasItem(c, sword));
      return GetNumbersAfter(observer.m_text, "You attack with strength ");
    };
    const auto normal = get_strengths(Chapter(1000, "@ fight monster pirate 7 5 2 goto 2"), 2);
    const auto surprised = get_strengths(Chapter(152), 20);
    BOOST_REQUIRE_EQUAL(normal.size(), 3);
    BOOST_REQUIRE_EQUAL(surprised.size(), 3);
    for (int i = 0; i != 3; ++i) { BOOST_CHECK_EQUAL(surprised[i], normal[i] - 2); }
  }
}

/// Tests R11.2: A pawn shop only offers to buy items that the player has
BOOST_AUTO_TEST_CASE(pawn_shop_buys_what_the_player_has)
{
  RecordingObserver observer( { "Sell mirror for 5 gold pieces", "Leave" } );
  Character c(7, 20, 12, Item::stamina_potion);
  c.AddItem(Item::mirror);
  Do(Chapter(1000, "@ pawn_shop sell_items mirror 5 garlic 6 @ goto 2"), c, observer);
  const std::vector<std::string> first{ "Leave", "Sell mirror for 5 gold pieces" };
  const std::vector<std::string> second{ "Leave" };
  BOOST_REQUIRE_EQUAL(observer.m_options.size(), 2);
  BOOST_CHECK(observer.m_options[0] == first);
  BOOST_CHECK(observer.m_options[1] == second);
  BOOST_CHECK_EQUAL(c.GetGold(), 35);
}

/// Tests R11.6: Pill game: the player dies with a chance of one in six, else gets 20 gold pieces
BOOST_AUTO_TEST_CASE(pill_game_kills_one_in_six)
{
  const Chapter chapter(223);
  int n_dead{0};
  const int n_games{600};
  Dice::Get()->SetSeed(42);
  for (int i = 0; i != n_games; ++i)
  {
    ScriptedObserver observer({ "Continue" });
    Character c(7, 20, 12, Item::stamina_potion);
    Do(chapter, c, observer);
    if (IsDead(c)) { ++n_dead; }
    else { BOOST_CHECK_EQUAL(c.GetGold(), 30 + 20); }
  }
  BOOST_CHECK(std::abs(n_dead - 100) < 37); // Four standard errors
}

/// Tests R12.2: A chapter can be visited only once, except for a few that are allowed to be revisited
BOOST_AUTO_TEST_CASE(chapters_are_visited_once)
{
  const std::set<int> revisitable{ 65, 96, 122, 197, 231, 232, 234, 277, 284, 314, 319, 383 };
  const bool silent{true};
  Walkthrough w(0, GetBestCharacter(), silent, GetWinningRoute());
  const Character final_character{w.Run()};
  std::set<int> visited;
  for (const int chapter: final_character.GetChapters())
  {
    BOOST_CHECK(visited.insert(chapter).second || revisitable.count(chapter) == 1);
  }
}

/// Helps to test R12.2: the player can back out of the room of the zombies, both before and after
/// having been at the roof
BOOST_AUTO_TEST_CASE(can_back_out_of_the_room_of_the_zombies_twice)
{
  Character c(7, 20, 12, Item::luck_potion);
  const std::string choice{"Back out of the room and shut them in"};
  RecordingObserver observer( { choice, choice } );
  Do(Chapter(122), c, observer);
  BOOST_CHECK_EQUAL(GetCurrentChapter(c), 277);
  c.AddHasFought("first_death_hawk");
  Do(Chapter(122), c, observer);
  BOOST_CHECK_EQUAL(GetCurrentChapter(c), 277);
  Do(Chapter(277), c, observer);
  BOOST_CHECK_EQUAL(GetCurrentChapter(c), 65);
}

/// Helps to test R12.2: the mirror and the ring of ice can each be used once against the spirit
/// stalker, in any order
BOOST_AUTO_TEST_CASE(cannot_go_back_and_forth_at_the_spirit_stalker)
{
  const std::string ring{"Fire your ring of ice at him"};
  const std::string mirror{"Reflect his stare in your mirror"};
  for (const auto& script: { std::vector<std::string>{ mirror, ring }, { ring, mirror } })
  {
    Character c(7, 20, 12, Item::luck_potion);
    c.AddItem(Item::mirror);
    c.AddItem(Item::ring_of_ice);
    c.AddItem(Item::silver_arrow);
    int chapter{35};
    for (const auto& choice: script)
    {
      const auto options = Chapter(chapter).GetOptions().GetValidOptions(c);
      const auto i = std::find_if(options.begin(), options.end(),
        [&](const Option& option) { return option.GetText() == choice; }
      );
      BOOST_REQUIRE(i != options.end());
      chapter = i->GetNextChapter();
    }
    const auto options = Chapter(chapter).GetOptions().GetValidOptions(c);
    BOOST_REQUIRE_EQUAL(options.size(), 1);
    BOOST_CHECK_EQUAL(options[0].GetNextChapter(), 189);
  }
}

/// Tests R12.3: The story can change the skill, condition, luck, gold, provisions, items and arrows
/// of the player
BOOST_AUTO_TEST_CASE(story_can_change_everything)
{
  ScriptedObserver observer({ "Continue" });
  Character c(7, 20, 12, Item::stamina_potion);
  Do(
    Chapter(1000,
      "@ normal change skill -1 change luck -2 change gold -3 change provisions -4 "
      "change condition -5 change add mirror change remove shield goto 2"
    ), c, observer
  );
  BOOST_CHECK_EQUAL(c.GetSkillBase(), 7 - 1);
  BOOST_CHECK_EQUAL(c.GetLuckBase(), 12 - 2);
  BOOST_CHECK_EQUAL(c.GetGold(), 30 - 3);
  BOOST_CHECK_EQUAL(c.GetProvisions(), 10 - 4);
  BOOST_CHECK_EQUAL(c.GetCondition(), 20 - 5);
  BOOST_CHECK(HasItem(c, Item::mirror));
  BOOST_CHECK(!HasItem(c, Item::shield));
  Do(Chapter(1000, "@ normal change arrows random[1-6] goto 2000"), c, observer);
  BOOST_CHECK(c.GetArrows() > 0);
}

/// Tests R12.4: Each arrow that hits the player costs 3 condition points
BOOST_AUTO_TEST_CASE(each_arrow_costs_three_condition)
{
  ScriptedObserver observer({});
  Character c(7, 20, 12, Item::luck_potion);
  c.SetObserver(&observer);
  Consequence consequence;
  consequence.SetChangeArrows(2);
  consequence.Apply(c);
  BOOST_CHECK_EQUAL(c.GetArrows(), 2);
  BOOST_CHECK_EQUAL(c.GetCondition(), 20 - (2 * 3));
}

/// Tests R12.5: To slay Zanbar Bone, the player needs the tattoo, lotus flower, black pearls, hag's
/// hair and silver arrow
BOOST_AUTO_TEST_CASE(five_items_are_needed_to_slay_zanbar_bone)
{
  Condition condition;
  condition.AddItemNeeded(Item::all_needed_to_slay_zanbar_bone);
  Character c(7, 20, 12, Item::luck_potion);
  for (const Item item: {
    Item::tattoo, Item::lotus_flower, Item::black_pearls, Item::hags_hair, Item::silver_arrow }
  )
  {
    BOOST_CHECK(!condition.IsSatisfied(c));
    c.AddItem(item);
  }
  BOOST_CHECK(condition.IsSatisfied(c));
}

/// Tests R12.6: The game is won at chapter 400
BOOST_AUTO_TEST_CASE(game_is_won_at_chapter_400)
{
  ScriptedObserver observer({});
  Character c(7, 20, 12, Item::luck_potion);
  c.SetObserver(&observer);
  c.SetChapter(400);
  Game game(c);
  game.SetObserver(&observer);
  BOOST_CHECK(!game.HasWon());
  game.DoChapter();
  BOOST_CHECK(game.HasWon());
}

/// Tests R14.3: The magnificent shield increases the attack strength by 1, as written in chapter 340
/// of the book
BOOST_AUTO_TEST_CASE(magnificent_shield_adds_one_attack_strength)
{
  const Character before(7, 20, 12, Item::luck_potion);
  Character after(before);
  after.AddItem(Item::magnificent_shield);
  Dice::Get()->SetSeed(42);
  const int bonus_before{before.CalcAttackStrength() - before.GetSkill()};
  Dice::Get()->SetSeed(42);
  BOOST_CHECK_EQUAL(after.CalcAttackStrength() - after.GetSkill(), bonus_before + 1);
}

/// Tests R14.5: The player can eat provisions without being instructed to by the story
BOOST_AUTO_TEST_CASE(eating_needs_no_instruction)
{
  const Chapter chapter(74); // The first junction, which does not mention food
  RecordingObserver observer({});
  Character c(7, 20, 12, Item::stamina_potion);
  Do(chapter, c, observer);
  BOOST_CHECK(Contains(observer.m_options.at(0), "Eat provision"));
}

/// Tests R14.7: The player does not start with a lantern
BOOST_AUTO_TEST_CASE(player_starts_without_a_lantern)
{
  BOOST_CHECK(!HasItem(Character(7, 20, 12, Item::luck_potion), Item::lantern));
}

/// Helps to test R9.7: When the player loses a random item, any item can be lost, including the sword.
/// Events in the story are remembered as items, yet cannot be lost
BOOST_AUTO_TEST_CASE(events_cannot_be_lost)
{
  for (const Item loss: { Item::two_random_items, Item::random_item_or_one_gold })
  {
    Consequence consequence;
    consequence.AddItemToRemove(loss);
    for (int seed = 0; seed != 50; ++seed)
    {
      Dice::Get()->SetSeed(seed);
      Character c(7, 20, 12, Item::luck_potion);
      c.AddItem(Item::seen_mummy);
      c.AddItem(Item::lifted_goblet_a);
      consequence.Apply(c);
      BOOST_CHECK(HasItem(c, Item::seen_mummy));
      BOOST_CHECK(HasItem(c, Item::lifted_goblet_a));
      BOOST_CHECK(c.GetItems().size() < 5 || c.GetGold() == 29);
    }
  }
}

/// Helps to test R10.7: The player is not asked to use luck when it cannot change the outcome of the
/// battle. Here tested for two monsters at the same time
BOOST_AUTO_TEST_CASE(no_useless_questions_when_fighting_two_monsters)
{
  const auto fight = [](const int skill, const int condition, const std::string& monster)
  {
    ScriptedObserver observer(std::vector<std::string>(100, "No"));
    Character c(skill, condition, 12, Item::stamina_potion, false);
    Dice::Get()->SetSeed(42);
    Do(Chapter(1000, "@ fight escape 0 3 fight_both " + monster + " monster bat 1 2 2 goto 2"),
      c, observer);
    return observer.m_text;
  };
  // Each monster is killed by one hit
  BOOST_CHECK(!Contains(fight(100, 20, "monster rat 1 2 2"), "Do you want to use luck?"));
  // The player cannot survive a hit. When dead, nothing can be chosen
  const std::string text{fight(-100, 1, "monster rat 1 2 2")};
  BOOST_CHECK(!Contains(text, "Do you want to use luck?"));
  BOOST_CHECK(!Contains(text, "Do you want to escape?"));
}

/// Helps to test R10.8: Escaping costs 2 condition points. The player can use luck on this wound.
/// Hence, a player with 2 condition can escape when using luck, but not with auto combat
BOOST_AUTO_TEST_CASE(can_escape_with_two_condition_when_using_luck)
{
  const std::string monsters{"monster rat 1 9 2 monster bat 1 9 2 goto 2"};
  for (const std::string type: { "", "fight_both " })
  {
    for (const bool auto_combat: { false, true })
    {
      ScriptedObserver observer({ "Continue" });
      observer.m_script = { "No", "Yes", "Yes" }; // No luck for the hit, escape and use luck
      if (auto_combat) { observer.m_script = { "Yes" }; }
      // Too strong to be hit, always lucky
      Character c(100, 20, 1000, Item::dexterity_potion, auto_combat);
      c.SetObserver(&observer);
      c.ChangeProvisions(-10);
      c.ChangeCondition(-18);
      Do(Chapter(1000, "@ fight escape 1 3 " + type + monsters), c, observer);
      BOOST_CHECK_EQUAL(GetCurrentChapter(c), auto_combat ? 2 : 3);
      BOOST_CHECK_EQUAL(c.GetCondition(), auto_combat ? 2 : 1);
    }
  }
}

/// Helps to test R12.4: Each arrow that hits the player costs 3 condition points.
/// When an arrow is removed, 2 condition points are restored
BOOST_AUTO_TEST_CASE(removing_an_arrow_restores_two_condition)
{
  ScriptedObserver observer({ "Continue" });
  Character c(7, 20, 12, Item::stamina_potion);
  c.SetObserver(&observer);
  Consequence arrows;
  arrows.SetChangeArrows(3);
  arrows.Apply(c);
  BOOST_CHECK_EQUAL(c.GetCondition(), 20 - (3 * 3));
  Do(Chapter(126), c, observer);
  BOOST_CHECK_EQUAL(c.GetArrows(), 0);
  BOOST_CHECK_EQUAL(c.GetCondition(), 20 - (3 * 3) + (3 * 2));
}

#pragma GCC diagnostic pop
