#ifndef OBSERVER_H
#define OBSERVER_H

#include <vector>
#include "option.h"

struct Character;

/// The kinds of choices a player can make
enum class QuestionType
{
  other,
  chapter, ///At the start of a chapter: pick an option, eat, drink or go on
  use_luck_after_hit, ///The player has hit a monster
  use_luck_after_being_hit, ///The player is hit by a monster
  escape, ///Escape from a fight
  use_luck_when_escaping, ///The player is wounded when escaping
  shop, ///Buy an item or leave
  pawn_shop, ///Sell an item or leave
  dice_game ///Play a round or stop
};

/// The choice a player is about to make,
/// with the situation in the fight, if there is one
struct Question
{
  QuestionType type{QuestionType::other};

  ///The index of the monster that is fought, -1 if there is none
  int monster_index{-1};

  ///The condition of that monster, before it is changed by this choice
  int monster_condition{-1};

  ///The condition of the other monster when fighting two monsters at the same
  ///time, 0 if it has just been defeated, -1 if there is no other monster
  int other_monster_condition{-1};

  ///The number of rounds until the player can escape, 0 if this is possible now,
  ///-1 if the player cannot escape
  int n_rounds_until_escape{-1};

  ///The number of rounds, including this one, in which the player can still win
  ///in time, 0 if it is too late, -1 if there is no hurry
  int n_rounds_left_in_time{-1};

  ///The number of rounds that can still be played in the dice game,
  ///-1 when not playing it
  int n_dice_rounds_left{-1};
};

struct Observer
{
  virtual ~Observer() {}

  /// Tell which question RequestOption will ask next
  virtual void SetQuestion(const Question&) {}

  /// Is text shown? If not, there is no need to create it
  virtual bool ShowsText() const noexcept { return true; }

  /// Slot that is called when a character is changed
  virtual void CharacterChanged(const Character& character) = 0;

  /// Get the number of character for the terminal/NDS
  virtual int GetNumberOfCharsPerLine() const noexcept = 0;

  /// Show text in the way of a terminal/NDS
  virtual void ShowText(const std::string& text) = 0;

  /// Wait in the way of a terminal/NDS
  virtual void Wait() = 0;

  /// Wait in the way of a terminal/NDS
  virtual Option RequestOption(const std::vector<Option>& options) = 0;
};

/// Get the default number of characters per line,
/// which is 80 on a terminal and 31 on an NDS
int GetDefaultNumberOfCharsPerLine() noexcept;

#endif // OBSERVER_H
