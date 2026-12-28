#ifndef FIGHTINGCHAPTER_H
#define FIGHTINGCHAPTER_H

#include <vector>

#include "monster.h"
#include "observer.h"

struct Chapter;
struct Character;

///A chapter in which a fight takes place
///FightingChapter is a State of Chapter
struct FightingChapter
{
  FightingChapter(Chapter& chapter);

  void AddMonster(const Monster& monster);

  void Do(Character& character) const;

  ///Battle the monsters one by one
  bool DoFightSequentially() const noexcept { return m_fight_sequentially; }

  const std::vector<Monster>& GetMonsters() const noexcept { return m_monsters; }

  ///At which round can the player escape? 1000 if player cannot
  int GetRoundsToEscape() const noexcept { return m_rounds_to_escape; }

  ///If the player escapes, which chapter will he/she go to? -1 if player cannot escape
  int GetEscapeToChapter() const noexcept { return m_escape_chapter; }

  ///To which chapter does the story continue when the player wins too late? -1 if there is no hurry
  int GetTooLateChapter() const noexcept { return m_too_late_chapter; }

  ///Set what the story adds to the attack strength of the player in this fight
  void SetAttackStrengthChange(const int change) { m_attack_strength_change = change; }

  void SetEscapeToChapter(const int escape_to_chapter);

  void SetFightSequentially(const bool fight_sequentially) { m_fight_sequentially = fight_sequentially; }

  ///Set the monster that is picked at random, with its index in the list it is picked from
  void SetRandomMonster(const Monster& monster, const int monster_index);

  ///Set the maximum number of rounds of the fight.
  ///If the player wins later than that, the story continues at another chapter
  void SetMaxRounds(const int max_rounds, const int too_late_chapter);

  void SetRoundsToEscape(const int rounds_to_escape);

  private:

  ///What the story adds to the attack strength of the player in this fight
  int m_attack_strength_change;

  Chapter& m_chapter;

  ///If the player escapes a monster fight, to which chapter?
  int m_escape_chapter;

  ///The index of the first monster, which is not zero if it is picked at random
  int m_first_monster_index;

  ///Is the fight sequentially (one after one) or are the monster fought both at the same time?
  bool m_fight_sequentially;

  ///The number of rounds in which the player must win, if there is a chapter for being too late
  int m_max_rounds;

  std::vector<Monster> m_monsters;

  int m_rounds_to_escape;

  ///The chapter that follows if the player wins too late, -1 if there is no hurry
  int m_too_late_chapter;

  mutable bool m_verbose;

  void DoFight(std::vector<Monster> monsters,Character& character) const;
  void DoFight(Monster monster, const int monster_index, Character& character) const;

  ///Ask a yes/no question. Returns true if the answer is yes
  bool Ask(const std::string& text, const Question& question) const;

  void DoFightTwoMonsters(std::vector<Monster> monsters,Character& character) const;

  ///Describe the situation in the fight.
  ///'other_monster' is the other monster when fighting two at the same time
  Question CreateQuestion(
    const int monster_index, const Monster& monster,
    const Monster * const other_monster, const int round
  ) const;

  ///The damage done to a monster that is hit. The player can use luck
  int GetDamageToMonster(
    const Monster& monster, Character& character, Question question
  ) const;

  ///The damage done to a player that is hit. The player can use luck
  int GetDamageToPlayer(
    const Monster& monster, Character& character, Question question
  ) const;

  ///Let the player flee from the fight, if this is possible and wanted.
  ///This costs some condition. The player can use luck.
  ///Returns true if the player has fled
  bool Escapes(Character& character, Question question) const;
};

#endif // FIGHTINGCHAPTER_H
