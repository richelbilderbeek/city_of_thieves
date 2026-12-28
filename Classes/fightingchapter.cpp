#include "fightingchapter.h"

#include <algorithm>
#include <cassert>
#include <sstream>
#include <iostream>

#include "character.h"
#include "chapter.h"
#include "dice.h"
#include "helper.h"

FightingChapter::FightingChapter(Chapter& chapter)
  : m_attack_strength_change{0},
    m_chapter{chapter},
    m_escape_chapter{-1},
    m_first_monster_index{0},
    m_fight_sequentially{true},
    m_max_rounds{0},
    m_monsters{},
    m_rounds_to_escape{1000},
    m_too_late_chapter{-1},
    m_verbose{false}
{

}

void FightingChapter::AddMonster(const Monster& monster)
{
  m_monsters.push_back(monster);
}

void FightingChapter::Do(Character& character) const
{
  //In the story, only fights with one monster have a maximum number of rounds
  assert(m_too_late_chapter == -1 || m_monsters.size() == 1);
  if (DoFightSequentially())
  {
    DoFight(GetMonsters(),character);
  }
  else
  {
    DoFightTwoMonsters(GetMonsters(),character);
  }
  if (HasItem(character, Item::silver_scorpion_brooch) && !IsDead(character))
  {
    character.ChangeCondition(1);
  }
}

void FightingChapter::DoFight(std::vector<Monster> monsters, Character& character) const
{
  const int n_monsters{static_cast<int>(monsters.size())};
  for (int i=0; i!=n_monsters; ++i)
  {
    const int n_chapters_before{static_cast<int>(character.GetChapters().size())};

    DoFight(monsters[i],i,character);

    const int n_chapters_after{static_cast<int>(character.GetChapters().size())};
    if (n_chapters_after != n_chapters_before)
    {
      //Character escaped or won too late
      return;
    }

    if (IsDead(character)) return;
  }
}

void FightingChapter::DoFightTwoMonsters(std::vector<Monster> monsters,Character& character) const
{
  const Helper h;
  //Fight both
  assert(monsters.size() == 2);
  const std::string monster_name_0{h.ToPretty(monsters[0].GetName())};
  const std::string monster_name_1{h.ToPretty(monsters[1].GetName())};
  for (int round=1; ; ++round)
  {
    if (IsDead(character)) { return; }
    if (monsters[0].IsDead())
    {
      m_chapter.ShowText("You defeated the " + monster_name_0 + "!\n");
      character.AddHasFought(monsters[0].GetName()); //Must be raw name
      break;
    }

    if (m_chapter.ShowsText())
    {
      std::stringstream s;
      s
        << '\n'
        << "Fight round #" << round << '\n'
        << "You " << character.GetSkill() << " "
        << character.GetCondition() << "/"
        << character.GetInitialCondition() << '\n'
        << monster_name_0 << " "
        << monsters[0].GetSkill() << " "
        << monsters[0].GetCondition() << "/"
        << monsters[0].GetInitialCondition() << '\n'
        << monster_name_1 << " "
        << monsters[1].GetSkill() << " "
        << monsters[1].GetCondition() << "/"
        << monsters[1].GetInitialCondition() << '\n'
      ;
      m_chapter.ShowText(s.str());
    }

    //First monster
    {
      const Question question{CreateQuestion(0, monsters[0], &monsters[1], round)};
      const int monster_attack{monsters[0].CalcAttackStrength()};
      const int player_attack{character.CalcAttackStrength() + m_attack_strength_change};
      if (player_attack > monster_attack)
      {
        m_chapter.ShowText("You hit the " + monster_name_0 + ".\n");
        const int damage{GetDamageToMonster(monsters[0], character, question)};
        monsters[0].ChangeCondition(-damage);
        m_chapter.ShowText(
          "You did the " + monster_name_0
          + " " + h.ToStr(damage) + " points of damage \n"
        );
      }
      else if (player_attack < monster_attack)
      {
        m_chapter.ShowText("You were hit by the " + monster_name_0 + ".\n");
        const int damage{GetDamageToPlayer(monsters[0], character, question)};
        character.ChangeCondition(-damage);
        m_chapter.ShowText(
          "The " + monster_name_0
          + " hit you with " + h.ToStr(damage) + " points of damage \n"
        );
      }
      else
      {
        m_chapter.ShowText("No damage was dealt.\n");
      }
    }
    if (IsDead(character)) { return; }

    //Second monster
    {
      const Question question{CreateQuestion(1, monsters[1], &monsters[0], round)};
      const int monster_attack{monsters[1].CalcAttackStrength()};
      const int player_attack{character.CalcAttackStrength() + m_attack_strength_change};
      if (player_attack >= monster_attack)
      {
        m_chapter.ShowText("You resisted the " + monster_name_1 + ".\n");
      }
      else
      {
        m_chapter.ShowText("You were hit by the " + monster_name_1 + ".\n");
        const int damage{GetDamageToPlayer(monsters[1], character, question)};
        character.ChangeCondition(-damage);
        m_chapter.ShowText(
          "The " + monster_name_1
          + " hit you with " + h.ToStr(damage) + " points of damage \n"
        );
      }
    }
    m_chapter.Wait();

    if (Escapes(character, CreateQuestion(0, monsters[0], &monsters[1], round))) { return; }
  }

  //Fight the remaining monster normally
  DoFight(monsters[1],1,character);
}

bool FightingChapter::Ask(const std::string& text, const Question& question) const
{
  m_chapter.ShowText(text + "\n");
  m_chapter.SetQuestion(question);
  const Option selected_option{m_chapter.RequestOption(CreateYesNoOptions())};
  assert(selected_option.GetConsequence().GetType() == ConsequenceType::yes
    || selected_option.GetConsequence().GetType() == ConsequenceType::no
  );
  return selected_option.GetConsequence().GetType() == ConsequenceType::yes;
}

void FightingChapter::DoFight(
  Monster monster, const int monster_index, Character& character
) const
{
  const Helper h;
  const std::string monster_name{h.ToPretty(monster.GetName())};

  int round{1};
  for ( ; ; ++round)
  {
    if (IsDead(character)) break;
    if (monster.IsDead()) break;
    const Question question{CreateQuestion(monster_index, monster, nullptr, round)};

    if (m_chapter.ShowsText())
    {
      std::stringstream s;
      s
        << '\n'
        << "Fight round #" << round << '\n'
        << "You " << character.GetSkill() << " "
        << character.GetCondition() << "/"
        << character.GetInitialCondition() << '\n'
        << monster_name << " "
        << monster.GetSkill() << " "
        << monster.GetCondition() << "/"
        << monster.GetInitialCondition() << '\n'
      ;
      m_chapter.ShowText(s.str());
    }

    const int monster_attack{monster.CalcAttackStrength()};
    const int player_attack{character.CalcAttackStrength() + m_attack_strength_change};

    if (m_chapter.ShowsText())
    {
      std::stringstream s;
      s
        << "You attack with strength " << player_attack << '\n'
        << monster_name << " attacks with strength " << monster_attack << '\n'
      ;
      m_chapter.ShowText(s.str());
    }

    if (player_attack > monster_attack)
    {
      m_chapter.ShowText("You hit the " + monster_name + ".\n");
      const int damage{GetDamageToMonster(monster, character, question)};
      monster.ChangeCondition(-damage);
      m_chapter.ShowText("You did the " + monster_name
        + " " + h.ToStr(damage) + " points of damage \n"
      );
    }
    else if (player_attack < monster_attack)
    {
      m_chapter.ShowText("You were hit by the " + monster_name + ".\n");
      const int damage{GetDamageToPlayer(monster, character, question)};
      character.ChangeCondition(-damage);
      m_chapter.ShowText("The " + monster_name
        + " did " + h.ToStr(damage) + " points of damage \n"
      );
    }
    else
    {
      m_chapter.ShowText("No damage was dealt.\n");
    }

    m_chapter.Wait();

    if (IsDead(character)) break;
    if (monster.IsDead()) break;

    //Fire breath
    if (monster.HasFireBreath())
    {
      m_chapter.ShowText("The monster uses its fiery breath....\n");
      m_chapter.Wait();
      if (Dice::Get()->Throw() <= 3)
      {
        m_chapter.ShowText("The fire hits you!\n");
        m_chapter.Wait();
        character.ChangeCondition(-2);
      }
      else
      {
        m_chapter.ShowText("The fire missed you!\n");
        m_chapter.Wait();
      }
    }

    if (IsDead(character)) break;
    if (monster.IsDead()) break;

    if (Escapes(character, CreateQuestion(monster_index, monster, nullptr, round))) { return; }
  }

  if (IsDead(character))
  {
    m_chapter.ShowText("The " + monster_name + " defeated you.\n");
  }
  else
  {
    assert(monster.IsDead());
    character.AddHasFought(monster.GetName());
    assert(character.HasFought(monster.GetName()));
    m_chapter.ShowText("You defeated the " + monster_name + "!\n");
    if (m_too_late_chapter != -1 && round > m_max_rounds)
    {
      character.SetChapter(m_too_late_chapter);
    }
  }
  m_chapter.Wait();
}

Question FightingChapter::CreateQuestion(
  const int monster_index,
  const Monster& monster,
  const Monster * const other_monster,
  const int round
) const
{
  Question question;
  question.monster_index = m_first_monster_index + monster_index;
  question.monster_condition = std::max(0, monster.GetCondition());
  if (other_monster)
  {
    question.other_monster_condition = std::max(0, other_monster->GetCondition());
  }
  if (m_escape_chapter != -1)
  {
    question.n_rounds_until_escape = std::max(0, m_rounds_to_escape - round);
  }
  if (m_too_late_chapter != -1)
  {
    question.n_rounds_left_in_time = std::max(0, m_max_rounds - round + 1);
  }
  return question;
}

int FightingChapter::GetDamageToMonster(
  const Monster& monster, Character& character, Question question
) const
{
  const int damage{2};
  //Only ask if luck can make a difference
  if (character.GetAutoAttack() || monster.GetCondition() <= damage) { return damage; }
  question.type = QuestionType::use_luck_after_hit;
  if (!Ask("Do you want to use luck?", question)) { return damage; }
  return character.TestLuck() ? damage + 2 : damage - 1;
}

int FightingChapter::GetDamageToPlayer(
  const Monster& monster, Character& character, Question question
) const
{
  const int damage{monster.GetAttackDamage()};
  const int damage_when_lucky{damage - (damage / 2)};
  //Only ask if luck can save the player
  if (character.GetAutoAttack() || character.GetCondition() <= damage_when_lucky)
  {
    return damage;
  }
  question.type = QuestionType::use_luck_after_being_hit;
  if (!Ask("Do you want to use luck?", question)) { return damage; }
  return character.TestLuck() ? damage_when_lucky : damage + (damage / 2);
}

bool FightingChapter::Escapes(Character& character, Question question) const
{
  if (question.n_rounds_until_escape != 0) { return false; }

  //Only ask if the player can survive being wounded when fleeing
  const int damage_when_lucky{character.GetAutoAttack() ? 2 : 1};
  if (character.GetCondition() <= damage_when_lucky) { return false; }

  question.type = QuestionType::escape;
  if (!Ask("Do you want to escape?", question)) { return false; }

  m_chapter.ShowText("You are wounded as you flee.\n");
  int damage{2};
  if (!character.GetAutoAttack())
  {
    question.type = QuestionType::use_luck_when_escaping;
    if (Ask("Do you want to use luck?", question))
    {
      damage += (character.TestLuck() ? -1 : 1);
    }
  }
  character.ChangeCondition(-damage);
  m_chapter.ShowText("You escaped and took " + Helper().ToStr(damage) + " damage.\n");
  character.SetChapter(m_escape_chapter);
  return true;
}

void FightingChapter::SetRandomMonster(const Monster& monster, const int monster_index)
{
  assert(m_monsters.empty());
  AddMonster(monster);
  m_first_monster_index = monster_index;
}

void FightingChapter::SetEscapeToChapter(const int escape_to_chapter)
{
  m_escape_chapter = escape_to_chapter;
  assert(m_escape_chapter > 0);

}

void FightingChapter::SetMaxRounds(const int max_rounds, const int too_late_chapter)
{
  m_max_rounds = max_rounds;
  m_too_late_chapter = too_late_chapter;
  assert(m_max_rounds > 0);
  assert(m_too_late_chapter > 0);
}

void FightingChapter::SetRoundsToEscape(const int rounds_to_escape)
{
  m_rounds_to_escape = rounds_to_escape;
  assert(m_rounds_to_escape >= 0);
}

