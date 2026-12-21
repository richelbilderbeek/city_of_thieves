#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "ai.h"
#include "chapter.h"
#include "character.h"
#include "dice.h"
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
}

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
  BOOST_CHECK(c.ShowInventory().find(tower_crest + ": -1 (equipped, cursed)") != std::string::npos);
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

#pragma GCC diagnostic pop
