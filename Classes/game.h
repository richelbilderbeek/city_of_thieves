#ifndef GAME_H
#define GAME_H

#include "character.h"
#include "option.h"

struct Chapter;
struct Observer;

struct Game
{
  Game(
    const int rng_seed,
    const Character& character
  );
  ///Create a game that continues with the current state of the dice
  explicit Game(const Character& character);

  Game(const Game& game) = delete;
  Game& operator=(const Game& game) = delete;

  ///Do the current chapter of the actual game
  void DoChapter();

  ///Do a chapter, which must have the current chapter number
  void DoChapter(const Chapter& chapter);

  const Character& GetCharacter() const noexcept { return m_character; }
  bool HasLost() const noexcept { return m_has_lost; }
  bool HasWon() const noexcept { return m_has_won; }
  int GetCurrentChapterNumber() const noexcept;

  void SetObserver(Observer * const observer) const { m_observer = observer; }

  private:
  Character m_character;
  bool m_has_lost;
  bool m_has_won;

  mutable Observer * m_observer;

  static const bool m_verbose{false};

};

#endif // GAME_H
