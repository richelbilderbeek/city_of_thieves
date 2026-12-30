#include <algorithm>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "ai.h"
#include "chapter.h"
#include "character.h"
#include "dice.h"
#include "getfile.h"
#include "helper.h"
#include "monster.h"
#include "observer.h"
#include "option.h"
#include "scriptedobserver.h"
#include "terminal.h"

// Boost.Test does not play well with -Weffc++
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include <boost/test/unit_test.hpp>

namespace {

/// Temporarily replace std::cin and std::cout
struct RedirectedConsole
{
  explicit RedirectedConsole(const std::string& input)
    : m_in{input}, m_out{},
      m_old_in{std::cin.rdbuf(m_in.rdbuf())},
      m_old_out{std::cout.rdbuf(m_out.rdbuf())}
  {
  }
  ~RedirectedConsole()
  {
    std::cin.rdbuf(m_old_in);
    std::cout.rdbuf(m_old_out);
  }
  RedirectedConsole(const RedirectedConsole&) = delete;
  RedirectedConsole& operator=(const RedirectedConsole&) = delete;
  std::istringstream m_in;
  std::ostringstream m_out;
  std::streambuf * const m_old_in;
  std::streambuf * const m_old_out;
};

/// A rich and healthy character
Character CreateRichCharacter(const bool auto_attack = true)
{
  Character c(12, 100, 12, Item::luck_potion, auto_attack);
  c.ChangeGold(1000);
  return c;
}

} //~namespace

/// Tests R5.1: The player chooses by the number of an option, where the first option is number zero
/// Tests R5.2: Input that is not a number, or not the number of an option, is rejected with a message,
/// after which the player can try again
BOOST_AUTO_TEST_CASE(terminal_reads_a_valid_option_from_the_console)
{
  const RedirectedConsole console("not a number\n7\n1\n");
  Terminal t;
  t.CharacterChanged(CreateRichCharacter());
  BOOST_CHECK(t.GetNumberOfCharsPerLine() > 0);
  const auto chosen = t.RequestOption(CreateYesNoOptions());
  BOOST_CHECK_EQUAL(chosen.GetText(), CreateYesNoOptions()[1].GetText());
  const std::string text{console.m_out.str()};
  BOOST_CHECK(text.find("Please enter an integer") != std::string::npos);
  BOOST_CHECK(text.find("Please enter a valid input: 0, 1") != std::string::npos);
  BOOST_CHECK(text.find("[0] " + CreateYesNoOptions()[0].GetText()) != std::string::npos);
}

/// Tests R5.3: If there is only one option, it is chosen automatically
BOOST_AUTO_TEST_CASE(terminal_picks_the_only_option)
{
  Terminal t;
  t.SetSilent(true);
  const std::vector<Option> options{CreateYesNoOptions()[0]};
  BOOST_CHECK_EQUAL(t.RequestOption(options).GetText(), options[0].GetText());
}

BOOST_AUTO_TEST_CASE(ai_as_an_observer)
{
  Ai ai;
  Observer& observer{ai};
  BOOST_CHECK_EQUAL(observer.GetNumberOfCharsPerLine(), 80);
  observer.ShowText("Ignored");
  observer.Wait();
  observer.CharacterChanged(CreateRichCharacter());
  // Options without a payoff: the first option is chosen
  const std::vector<Option> options{
    CreateShowInventoryOption(), CreateShowInventoryOption()
  };
  BOOST_CHECK_EQUAL(observer.RequestOption(options).GetText(), options[0].GetText());
}

BOOST_AUTO_TEST_CASE(helper_is_between)
{
  BOOST_CHECK(Helper().IsBetween(2.0, 1.0, 3.0));
  BOOST_CHECK(Helper().IsBetween(2.0, 3.0, 1.0));
  BOOST_CHECK(!Helper().IsBetween(5.0, 1.0, 3.0));
}

BOOST_AUTO_TEST_CASE(summarize_all_chapters)
{
  BOOST_CHECK_EQUAL(SummarizeChapter(1), "Before gate");
  BOOST_CHECK_EQUAL(SummarizeChapter(400), "Game won");
  BOOST_CHECK_EQUAL(SummarizeChapter(5), ""); // A fight has no summary
  for (int i = 1; i <= 450; ++i) { SummarizeChapter(i); }
}

BOOST_AUTO_TEST_CASE(character_drinks_stamina_potion)
{
  Terminal t;
  t.SetSilent(true);
  Character c(12, 20, 12, Item::stamina_potion);
  c.SetObserver(&t);
  c.ChangeCondition(-5);
  c.DrinkPotion();
  BOOST_CHECK_EQUAL(c.GetCondition(), c.GetInitialCondition());
  BOOST_CHECK(!c.HasPotion());
}

/// Tests R9.3: The inventory shows which equipment is used and its effect on skill
BOOST_AUTO_TEST_CASE(character_shows_inventory_with_all_shields_and_swords)
{
  Terminal t;
  t.SetSilent(true);
  Character c(12, 20, 12, Item::luck_potion);
  c.SetObserver(&t);
  const std::string tower_crest{ToPrettyStr(Item::shield_with_tower_crest)};
  const std::string unicorn_crest{ToPrettyStr(Item::shield_with_unicorn_crest)};
  const std::string magnificent{ToPrettyStr(Item::magnificent_shield)};
  const std::string ordinary_sword{ToPrettyStr(Item::ordinary_sword)};
  c.AddItem(Item::ordinary_sword);
  c.RemoveItem(Item::carralifs_sword);
  BOOST_CHECK(c.ShowInventory().find(ordinary_sword + ": +1 (equipped)") != std::string::npos);
  c.AddItem(Item::magnificent_shield);
  BOOST_CHECK(c.ShowInventory().find(magnificent + ": +2 (equipped)") != std::string::npos);
  c.AddItem(Item::shield_with_unicorn_crest);
  BOOST_CHECK(c.ShowInventory().find(unicorn_crest + ": +3 (equipped)") != std::string::npos);
  c.AddItem(Item::shield_with_tower_crest);
  BOOST_CHECK(c.ShowInventory().find(tower_crest + ": +0 (equipped, cursed)") != std::string::npos);
  BOOST_CHECK(c.ShowInventory().find(unicorn_crest + ": +3\n") != std::string::npos);
  BOOST_CHECK(c.ShowInventory().find(magnificent + ": +2\n") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(play_ball_without_enough_gold)
{
  for (int seed = 0; seed != 20; ++seed)
  {
    Dice::Get()->SetSeed(seed);
    ScriptedObserver observer({}, seed);
    const Chapter chapter(378);
    chapter.SetObserver(&observer);
    Character c(12, 20, 12, Item::luck_potion);
    c.SetObserver(&observer);
    c.ChangeGold(-c.GetGold());
    chapter.Do(c);
    BOOST_CHECK(c.GetGold() >= 0);
  }
}

BOOST_AUTO_TEST_CASE(play_dice_with_little_gold)
{
  for (const int gold: { 0, 2 })
  {
    for (int seed = 0; seed != 20; ++seed)
    {
      Dice::Get()->SetSeed(seed);
      ScriptedObserver observer({"Yes"}, seed);
      const Chapter chapter(206);
      chapter.SetObserver(&observer);
      Character c(12, 20, 12, Item::luck_potion);
      c.SetObserver(&observer);
      c.ChangeGold(gold - c.GetGold());
      chapter.Do(c);
      BOOST_CHECK(c.GetGold() >= 0);
    }
  }
}

BOOST_AUTO_TEST_CASE(play_pill_can_kill)
{
  bool has_died{false};
  for (int seed = 0; seed != 50; ++seed)
  {
    Dice::Get()->SetSeed(seed);
    ScriptedObserver observer({}, seed);
    const Chapter chapter(223);
    chapter.SetObserver(&observer);
    Character c(12, 20, 12, Item::luck_potion);
    c.SetObserver(&observer);
    chapter.Do(c);
    if (IsDead(c)) has_died = true;
  }
  BOOST_CHECK(has_died);
}

BOOST_AUTO_TEST_CASE(buy_everything_in_a_shop)
{
  Terminal t;
  t.SetSilent(true);
  t.SetAutoPlay(true); // Always picks the second option, which is to buy
  const Chapter chapter(52);
  chapter.SetObserver(&t);
  Character c{CreateRichCharacter()};
  c.SetObserver(&t);
  const int gold_before{c.GetGold()};
  chapter.Do(c);
  BOOST_CHECK(c.GetGold() < gold_before);
}

BOOST_AUTO_TEST_CASE(fight_two_monsters_without_auto_attack)
{
  for (int seed = 0; seed != 30; ++seed)
  {
    Dice::Get()->SetSeed(seed);
    ScriptedObserver observer({}, seed);
    const Chapter chapter(326);
    chapter.SetObserver(&observer);
    Character c(4, 100, 12, Item::luck_potion, false);
    c.SetObserver(&observer);
    chapter.Do(c);
  }
}

BOOST_AUTO_TEST_CASE(fight_a_fire_breathing_monster)
{
  for (int seed = 0; seed != 20; ++seed)
  {
    Dice::Get()->SetSeed(seed);
    ScriptedObserver observer({}, seed);
    const Chapter chapter(392);
    chapter.SetObserver(&observer);
    Character c(12, 100, 12, Item::luck_potion, true);
    c.SetObserver(&observer);
    chapter.Do(c);
  }
}

BOOST_AUTO_TEST_CASE(first_of_two_monsters_hurts_in_auto_combat)
{
  const Chapter chapter(326);
  const std::string name{
    Helper().ToPretty(chapter.GetFighting().GetMonsters()[0].GetName())
  };
  bool has_been_hit{false};
  for (int seed = 0; seed != 10; ++seed)
  {
    Dice::Get()->SetSeed(seed);
    ScriptedObserver observer({}, seed);
    chapter.SetObserver(&observer);
    Character c(1, 100, 12, Item::luck_potion, true);
    c.SetObserver(&observer);
    chapter.Do(c);
    if (observer.m_text.find("The " + name + " hit you with") != std::string::npos)
    {
      has_been_hit = true;
    }
  }
  BOOST_CHECK(has_been_hit);
}

/// Tests R7.4: the player is lucky if the sum of the dice
/// is equal to or less than the luck score
BOOST_AUTO_TEST_CASE(dice_equal_to_luck_is_lucky)
{
  ScriptedObserver observer({});
  for (int seed = 0; seed != 20; ++seed)
  {
    Dice::Get()->SetSeed(seed);
    const int first_throw{Dice::Get()->Throw()};
    const int sum{first_throw + Dice::Get()->Throw()};
    Character lucky(12, 20, sum, Item::luck_potion);
    lucky.SetObserver(&observer);
    Dice::Get()->SetSeed(seed);
    BOOST_CHECK(lucky.TestLuck());
    Character unlucky(12, 20, sum - 1, Item::luck_potion);
    unlucky.SetObserver(&observer);
    Dice::Get()->SetSeed(seed);
    BOOST_CHECK(!unlucky.TestLuck());
  }
}

/// Helps to test R12.3: the story can change the condition of the player,
/// also when being unlucky
BOOST_AUTO_TEST_CASE(being_unlucky_has_a_penalty)
{
  ScriptedObserver observer({});
  const Chapter chapter(291);
  chapter.SetObserver(&observer);
  // With a luck of zero, the player is always unlucky
  Character unlucky(12, 20, 0, Item::luck_potion);
  unlucky.SetObserver(&observer);
  chapter.Do(unlucky);
  BOOST_CHECK_EQUAL(unlucky.GetCondition(), 18);
  BOOST_CHECK_EQUAL(GetCurrentChapter(unlucky), 10);
  // With a luck of twelve, the player is always lucky
  Character lucky(12, 20, 12, Item::luck_potion);
  lucky.SetObserver(&observer);
  chapter.Do(lucky);
  BOOST_CHECK_EQUAL(lucky.GetCondition(), 20);
  BOOST_CHECK_EQUAL(GetCurrentChapter(lucky), 74);
}

/// Tests R10.5: Using luck after wounding a monster:
/// with luck the monster loses 2 extra condition points, without luck 1 less.
/// Here tested for the first of two monsters
BOOST_AUTO_TEST_CASE(luck_helps_against_the_first_of_two_monsters)
{
  const Chapter chapter(326);
  const std::string name{
    Helper().ToPretty(chapter.GetFighting().GetMonsters()[0].GetName())
  };
  const std::string more_damage{"You did the " + name + " 4 points of damage"};
  const std::string less_damage{"You did the " + name + " 1 points of damage"};
  for (const bool is_lucky: { true, false })
  {
    // Always use luck
    ScriptedObserver observer(std::vector<std::string>(100, "Yes"));
    chapter.SetObserver(&observer);
    Dice::Get()->SetSeed(42);
    // Too strong to be hit
    Character c(100, 100, is_lucky ? 1000 : 0, Item::luck_potion, false);
    c.SetObserver(&observer);
    chapter.Do(c);
    const bool has_more_damage{observer.m_text.find(more_damage) != std::string::npos};
    const bool has_less_damage{observer.m_text.find(less_damage) != std::string::npos};
    BOOST_CHECK_EQUAL(has_more_damage, is_lucky);
    BOOST_CHECK_EQUAL(has_less_damage, !is_lucky);
  }
}

/// Tests R10.6: using luck after being wounded reduces the damage
/// with luck and increases the damage without luck
BOOST_AUTO_TEST_CASE(luck_helps_when_being_wounded)
{
  const Chapter chapter(392);
  const std::string name{
    Helper().ToPretty(chapter.GetFighting().GetMonsters()[0].GetName())
  };
  const std::string less_damage{"The " + name + " did 1 points of damage"};
  const std::string more_damage{"The " + name + " did 3 points of damage"};
  for (const bool is_lucky: { true, false })
  {
    // Always use luck and escape
    ScriptedObserver observer(std::vector<std::string>(100, "Yes"));
    chapter.SetObserver(&observer);
    for (int seed = 0; seed != 10; ++seed)
    {
      Dice::Get()->SetSeed(seed);
      // Weak, hence easy to hit
      Character c(1, 100, is_lucky ? 1000 : 0, Item::luck_potion, false);
      c.SetObserver(&observer);
      chapter.Do(c);
    }
    const bool has_less_damage{observer.m_text.find(less_damage) != std::string::npos};
    const bool has_more_damage{observer.m_text.find(more_damage) != std::string::npos};
    BOOST_CHECK_EQUAL(has_less_damage, is_lucky);
    BOOST_CHECK_EQUAL(has_more_damage, !is_lucky);
  }
}

/// Tests R12.7: The game is lost when the player dies,
/// also when dying from a penalty in the story
BOOST_AUTO_TEST_CASE(a_penalty_can_kill)
{
  ScriptedObserver observer({});
  const Chapter chapter(291);
  chapter.SetObserver(&observer);
  // With a luck of zero, the player is always unlucky and loses 2 condition
  Character c(12, 2, 0, Item::luck_potion);
  c.SetObserver(&observer);
  chapter.Do(c);
  BOOST_CHECK(IsDead(c));
  BOOST_CHECK(observer.m_text.find("GAME OVER") != std::string::npos);
}

/// Helps to test R10.5: Using luck after wounding a monster:
/// with luck the monster loses 2 extra condition points, without luck 1 less.
/// Here tested for a single monster
BOOST_AUTO_TEST_CASE(luck_helps_against_a_single_monster)
{
  const Chapter chapter(392);
  const std::string name{
    Helper().ToPretty(chapter.GetFighting().GetMonsters()[0].GetName())
  };
  const std::string more_damage{"You did the " + name + " 4 points of damage"};
  const std::string less_damage{"You did the " + name + " 1 points of damage"};
  for (const bool is_lucky: { true, false })
  {
    // Always use luck and escape
    ScriptedObserver observer(std::vector<std::string>(100, "Yes"));
    chapter.SetObserver(&observer);
    Dice::Get()->SetSeed(42);
    // Too strong to be hit
    Character c(100, 100, is_lucky ? 1000 : 0, Item::luck_potion, false);
    c.SetObserver(&observer);
    chapter.Do(c);
    const bool has_more_damage{observer.m_text.find(more_damage) != std::string::npos};
    const bool has_less_damage{observer.m_text.find(less_damage) != std::string::npos};
    BOOST_CHECK_EQUAL(has_more_damage, is_lucky);
    BOOST_CHECK_EQUAL(has_less_damage, !is_lucky);
  }
}

/// Tests R11.5: Dice game: the player and three dwarves each roll two dice
BOOST_AUTO_TEST_CASE(dice_game_uses_two_dice_each)
{
  const Chapter chapter(206);
  // Always play another round
  std::string text;
  for (int seed = 0; seed != 100; ++seed)
  {
    Dice::Get()->SetSeed(seed);
    ScriptedObserver observer(std::vector<std::string>(4, "Yes"));
    chapter.SetObserver(&observer);
    Character c{CreateRichCharacter()};
    c.SetObserver(&observer);
    chapter.Do(c);
    text += observer.m_text;
  }
  for (const std::string label: {
    "You throw: ", "Dwarf 1 throws: ", "Dwarf 2 throws: ", "Dwarf 3 throws: " }
  )
  {
    std::vector<int> totals;
    for (auto i = text.find(label); i != std::string::npos; i = text.find(label, i + 1))
    {
      totals.push_back(std::stoi(text.substr(i + label.size(), 2)));
    }
    BOOST_REQUIRE_EQUAL(totals.size(), 400); // 100 games of 4 rounds
    BOOST_CHECK_EQUAL(*std::min_element(std::begin(totals), std::end(totals)), 2);
    BOOST_CHECK_EQUAL(*std::max_element(std::begin(totals), std::end(totals)), 12);
  }
}

/// Tests R11.4: Ball game: the player and the man take turns in rolling a die.
/// Whoever first rolls a one, pays the other 5 gold pieces
BOOST_AUTO_TEST_CASE(ball_game_changes_gold_by_five)
{
  const Chapter chapter(378);
  bool has_won{false};
  bool has_lost{false};
  for (int seed = 0; seed != 20; ++seed)
  {
    Dice::Get()->SetSeed(seed);
    ScriptedObserver observer({}, seed);
    chapter.SetObserver(&observer);
    Character c{CreateRichCharacter()};
    c.SetObserver(&observer);
    const int gold_before{c.GetGold()};
    chapter.Do(c);
    const int gold_change{c.GetGold() - gold_before};
    BOOST_CHECK(gold_change == 5 || gold_change == -5);
    if (gold_change == 5) has_won = true;
    if (gold_change == -5) has_lost = true;
  }
  BOOST_CHECK(has_won);
  BOOST_CHECK(has_lost);
}

/// Helps to test R13.2: All code of the game is covered by tests, i.e. code coverage is 100%.
/// The pictures of Zanbar Bone are not used by the console version
BOOST_AUTO_TEST_CASE(pictures_of_zanbar_bone_are_present)
{
  for (const std::string name: { "ZanbarBone58", "ZanbarBone59", "ZanbarBone80" })
  {
    BOOST_CHECK(!GetFile(name).empty());
  }
}

/// Tests R7.3: Only the best shield and the best sword count, unless a shield is
/// cursed: then the cursed shield is used, which adds no skill
BOOST_AUTO_TEST_CASE(cursed_shield_adds_no_skill)
{
  ScriptedObserver observer({});
  Character c(7, 20, 12, Item::luck_potion);
  c.SetObserver(&observer);
  // The initial shield adds 1 skill, hence the cursed shield costs 1
  const int skill_with_initial_shield{c.GetSkill()};
  c.AddItem(Item::shield_with_tower_crest);
  const int skill_with_cursed_shield{c.GetSkill()};
  BOOST_CHECK_EQUAL(skill_with_cursed_shield, skill_with_initial_shield - 1);
  // A better shield does not help
  c.AddItem(Item::magnificent_shield);
  BOOST_CHECK_EQUAL(c.GetSkill(), skill_with_cursed_shield);
}

/// Tests R7.6: To test your skill, two dice are rolled. The test succeeds
/// if the sum is equal to or less than the skill score
BOOST_AUTO_TEST_CASE(dice_equal_to_skill_is_a_success)
{
  // Skill given by the initial shield and sword
  const int equipment_skill{
    Character(0, 20, 12, Item::luck_potion).GetSkill()
  };
  for (int seed = 0; seed != 20; ++seed)
  {
    Dice::Get()->SetSeed(seed);
    const int first_throw{Dice::Get()->Throw()};
    const int sum{first_throw + Dice::Get()->Throw()};
    Character skilled(sum - equipment_skill, 20, 12, Item::luck_potion);
    BOOST_REQUIRE_EQUAL(skilled.GetSkill(), sum);
    Dice::Get()->SetSeed(seed);
    BOOST_CHECK(skilled.TestSkill());
    Character unskilled(sum - 1 - equipment_skill, 20, 12, Item::luck_potion);
    Dice::Get()->SetSeed(seed);
    BOOST_CHECK(!unskilled.TestSkill());
  }
}

/// Tests R6.8: The player starts with a shield, Carralif's sword, 30 gold pieces
/// and 10 provisions. The sword is a gift from Carralif, the shield is not
BOOST_AUTO_TEST_CASE(initial_equipment)
{
  Character c(7, 20, 12, Item::luck_potion);
  BOOST_CHECK_EQUAL(c.GetGold(), 30);
  BOOST_CHECK_EQUAL(c.GetProvisions(), 10);
  BOOST_CHECK(HasItem(c, Item::shield));
  BOOST_CHECK(HasItem(c, Item::carralifs_sword));
  BOOST_CHECK_EQUAL(ToPrettyStr(Item::shield), "shield");
  BOOST_CHECK_EQUAL(ToPrettyStr(Item::carralifs_sword), "Carralif's sword");
  BOOST_CHECK(c.ShowInventory().find("Carralif's shield") == std::string::npos);
}

/// Tests R14.1: The bite of the serpent queen costs 4 condition and 1 skill when it
/// comes as a surprise. In the fight, a wound costs the usual 2 condition
BOOST_AUTO_TEST_CASE(serpent_queen_does_more_damage_by_surprise)
{
  ScriptedObserver observer({});
  for (const int chapter_number: { 32, 79, 88 })
  {
    const Chapter chapter(chapter_number);
    chapter.SetObserver(&observer);
    Character c(7, 20, 12, Item::luck_potion);
    c.SetObserver(&observer);
    chapter.Do(c);
    BOOST_CHECK_EQUAL(c.GetCondition(), 20 - 4);
    BOOST_CHECK_EQUAL(c.GetSkillBase(), 7 - 1);
  }
  for (const int chapter_number: { 249, 404, 418 })
  {
    const auto monsters = Chapter(chapter_number).GetFighting().GetMonsters();
    BOOST_REQUIRE_EQUAL(monsters.size(), 1);
    BOOST_CHECK_EQUAL(monsters[0].GetName(), "serpent_queen");
    BOOST_CHECK_EQUAL(monsters[0].GetAttackDamage(), 2);
  }
}

/// Tests R14.9: The key that the innkeeper gives in the introduction is called
/// a room key, as it is not the iron key that can be used later
BOOST_AUTO_TEST_CASE(innkeeper_gives_a_room_key)
{
  const std::string introduction{GetFile("Introduction")};
  BOOST_CHECK(introduction.find("He hands you a room key") != std::string::npos);
  BOOST_CHECK(introduction.find("iron key") == std::string::npos);
}

/// Tests R7.8: The shields add this much skill: the cursed shield 0, the initial
/// shield 1, the magnificent shield 2 and the unicorn shield 3.
/// Tests R7.9: The magnificent shield and the unicorn shield also add 1 to the
/// attack strength
BOOST_AUTO_TEST_CASE(shields_add_skill_and_attack_strength)
{
  ScriptedObserver observer({});
  Character without_shield(7, 20, 12, Item::luck_potion);
  without_shield.SetObserver(&observer);
  without_shield.RemoveItem(Item::shield);
  Dice::Get()->SetSeed(42);
  const int attack_strength_without_shield{without_shield.CalcAttackStrength()};

  const auto check = [&](const Item shield, const int skill, const int attack)
  {
    Character c(without_shield);
    c.SetObserver(&observer);
    c.AddItem(shield);
    BOOST_CHECK_EQUAL(c.GetSkill(), without_shield.GetSkill() + skill);
    // Skill is part of the attack strength
    Dice::Get()->SetSeed(42);
    BOOST_CHECK_EQUAL(
      c.CalcAttackStrength(), attack_strength_without_shield + skill + attack
    );
  };
  check(Item::shield_with_tower_crest, 0, 0); // Cursed
  check(Item::shield, 1, 0);
  check(Item::magnificent_shield, 2, 1);
  check(Item::shield_with_unicorn_crest, 3, 1);
}

/// Tests R10.4: After each wound, the player can use luck, unless auto combat is used.
/// Here tested for two monsters at the same time
BOOST_AUTO_TEST_CASE(auto_combat_does_not_ask_to_use_luck)
{
  const Chapter chapter(326);
  for (int seed = 0; seed != 10; ++seed)
  {
    ScriptedObserver observer({}, seed);
    chapter.SetObserver(&observer);
    Dice::Get()->SetSeed(seed);
    // Not a luck potion, as drinking it after the fight increases luck
    Character c(7, 100, 12, Item::stamina_potion, true);
    c.SetObserver(&observer);
    chapter.Do(c);
    BOOST_CHECK(observer.m_text.find("Do you want to use luck?") == std::string::npos);
    BOOST_CHECK_EQUAL(c.GetLuck(), 12);
  }
}

/// Tests R8.6: The player can eat and drink at any time, except in a battle.
/// Here tested for a chapter in which only one option can be chosen
BOOST_AUTO_TEST_CASE(can_eat_and_drink_when_there_is_one_option)
{
  const Chapter chapter(11);
  Character c(7, 20, 12, Item::stamina_potion);
  const auto story_options = chapter.GetOptions().GetValidOptions(c);
  BOOST_REQUIRE_EQUAL(story_options.size(), 1);
  ScriptedObserver observer(
    { "Eat provision", "Drink potion", "Inventory", story_options[0].GetText() }
  );
  chapter.SetObserver(&observer);
  c.SetObserver(&observer);
  c.ChangeCondition(-10);
  chapter.Do(c);
  BOOST_CHECK_EQUAL(c.GetProvisions(), 9);
  BOOST_CHECK_EQUAL(c.GetCondition(), 20);
  BOOST_CHECK(!c.HasPotion());
  BOOST_CHECK_EQUAL(GetCurrentChapter(c), 408);
}

/// Tests R9.7: When the player loses a random item, any item can be lost,
/// including the sword
BOOST_AUTO_TEST_CASE(losing_two_random_items_uses_the_dice)
{
  Consequence consequence;
  consequence.AddItemToRemove(Item::two_random_items);
  std::set<Item> lost_items;
  for (int seed = 0; seed != 50; ++seed)
  {
    std::vector<std::vector<Item>> items_left;
    for (int i = 0; i != 2; ++i)
    {
      Dice::Get()->SetSeed(seed);
      Character c(7, 20, 12, Item::luck_potion);
      const auto items_before = c.GetItems();
      consequence.Apply(c);
      BOOST_CHECK_EQUAL(c.GetItems().size() + 2, items_before.size());
      items_left.push_back(c.GetItems());
      for (const Item item: items_before)
      {
        if (!HasItem(c, item)) lost_items.insert(item);
      }
    }
    // The same dice give the same loss
    BOOST_CHECK(items_left[0] == items_left[1]);
  }
  // Any item can be lost
  BOOST_CHECK_EQUAL(lost_items.size(), 3);
}

/// Tests R4.4: The about text shows the version, the author and the original author
BOOST_AUTO_TEST_CASE(about_shows_the_newest_version)
{
  const std::string about{GetFile("About")};
  BOOST_CHECK(about.find("Richel Bilderbeek") != std::string::npos);
  BOOST_CHECK(about.find("Ian Livingstone") != std::string::npos);
  // The newest version is the first in the news
  std::ifstream news("docs/NEWS.md");
  BOOST_REQUIRE_MESSAGE(news.is_open(), "Run the tests from the root folder");
  const std::string label{"Version "};
  std::string line;
  while (std::getline(news, line) && line.find(label) == std::string::npos) {}
  const std::string version{line.substr(line.find(label) + label.size())};
  BOOST_CHECK(about.find("version " + version + "\n") != std::string::npos);
}

/// Helps to test R8.6: The player can eat and drink at any time, except in a battle:
/// at the start of each chapter, also when it has no options
BOOST_AUTO_TEST_CASE(can_eat_and_drink_at_the_start_of_each_chapter)
{
  // A fight, a luck test, a skill test, a shop and going on with the story
  for (const int chapter_number: { 311, 291, 18, 52, 79 })
  {
    const Chapter chapter(chapter_number);
    ScriptedObserver observer({ "Inventory", "Eat provision", "Drink potion" });
    chapter.SetObserver(&observer);
    // Too strong to be hit
    Character c(100, 20, 12, Item::luck_potion, true);
    c.SetObserver(&observer);
    c.ChangeCondition(-10);
    chapter.Do(c);
    BOOST_CHECK_EQUAL(observer.m_index, observer.m_script.size());
    BOOST_CHECK(c.GetProvisions() < 10);
    BOOST_CHECK(!c.HasPotion());
  }
}

/// Helps to test R8.6: The player can eat and drink at any time, except in a battle.
/// The player is not asked to do so when this has no use
BOOST_AUTO_TEST_CASE(no_rest_when_it_has_no_use)
{
  const Chapter chapter(311);
  // The potion restores condition or skill, and nothing is lost
  for (const Item potion: { Item::stamina_potion, Item::dexterity_potion })
  {
    ScriptedObserver observer({ "Continue" });
    chapter.SetObserver(&observer);
    Character c(100, 20, 12, potion, true);
    c.SetObserver(&observer);
    chapter.Do(c);
    BOOST_CHECK_EQUAL(observer.m_index, 0);
    BOOST_CHECK_EQUAL(GetCurrentChapter(c), 405);
  }
  // There is nothing to eat or drink
  ScriptedObserver observer({ "Continue" });
  chapter.SetObserver(&observer);
  Character c(100, 20, 12, Item::luck_potion, true);
  c.SetObserver(&observer);
  c.ChangeProvisions(-c.GetProvisions());
  c.DrinkPotion();
  c.ChangeCondition(-10);
  chapter.Do(c);
  BOOST_CHECK_EQUAL(observer.m_index, 0);
  // Each potion has a use
  Character stamina(7, 20, 12, Item::stamina_potion);
  BOOST_CHECK(!stamina.CanUsePotion());
  stamina.ChangeCondition(-1);
  BOOST_CHECK(stamina.CanUsePotion());
  Character dexterity(7, 20, 12, Item::dexterity_potion);
  dexterity.SetObserver(&observer);
  BOOST_CHECK(!dexterity.CanUsePotion());
  dexterity.ChangeSkill(-1);
  BOOST_CHECK(dexterity.CanUsePotion());
  BOOST_CHECK(Character(7, 20, 12, Item::luck_potion).CanUsePotion());
}

/// Tests R10.7: The player is not asked to use luck when it cannot change the outcome
/// of the battle. With 3 condition, luck saves the player from a wound of 4
BOOST_AUTO_TEST_CASE(can_use_luck_when_it_saves_the_player)
{
  const Chapter chapter(253); // Snakes, of which a wound costs 4 condition
  BOOST_REQUIRE_EQUAL(chapter.GetFighting().GetMonsters()[0].GetAttackDamage(), 4);
  for (const int condition: { 2, 3 })
  {
    ScriptedObserver observer(std::vector<std::string>(100, "Yes"));
    chapter.SetObserver(&observer);
    Dice::Get()->SetSeed(42);
    // Too weak to hit
    Character c(-100, condition, 1000, Item::stamina_potion, false);
    c.SetObserver(&observer);
    chapter.Do(c);
    BOOST_CHECK(IsDead(c));
    const bool can_use_luck{
      observer.m_text.find("Do you want to use luck?") != std::string::npos
    };
    BOOST_CHECK_EQUAL(can_use_luck, condition == 3);
  }
}

/// Tests R10.8: The player can only escape when the story allows it.
/// Escaping costs 2 condition points. The player can use luck on this wound:
/// with luck it costs 1 point less, without luck 1 more
BOOST_AUTO_TEST_CASE(can_use_luck_when_escaping)
{
  const auto escape = [](
    const int chapter_number, const int luck, const bool auto_combat
  )
  {
    const Chapter chapter(chapter_number);
    // Always use luck and escape
    ScriptedObserver observer(std::vector<std::string>(100, "Yes"));
    chapter.SetObserver(&observer);
    Dice::Get()->SetSeed(42);
    // Too strong to be hit
    Character c(100, 100, luck, Item::luck_potion, auto_combat);
    c.SetObserver(&observer);
    chapter.Do(c);
    return observer.m_text;
  };
  const auto has_damage = [](const std::string& text, const int damage)
  {
    return text.find(
      "You escaped and took " + std::to_string(damage) + " damage."
    ) != std::string::npos;
  };
  // One monster and two monsters at the same time
  for (const int chapter_number: { 392, 326 })
  {
    BOOST_CHECK(has_damage(escape(chapter_number, 1000, false), 1));
    BOOST_CHECK(has_damage(escape(chapter_number, 0, false), 3));
    // Auto combat does not use luck
    BOOST_CHECK(has_damage(escape(chapter_number, 1000, true), 2));
  }
}

/// Tests R9.6: Gold and provisions never become negative
BOOST_AUTO_TEST_CASE(gold_never_becomes_negative)
{
  Character c(7, 20, 12, Item::luck_potion);
  c.ChangeGold(-c.GetGold() - 1);
  BOOST_CHECK_EQUAL(c.GetGold(), 0);
}

/// An unknown keyword in a story file gives a clear error, also in release versions
BOOST_AUTO_TEST_CASE(unknown_keyword_in_a_chapter_is_an_error)
{
  BOOST_CHECK_THROW(Chapter(1, "You are here. @ normal nonsense 123"), std::runtime_error);
}

#pragma GCC diagnostic pop
