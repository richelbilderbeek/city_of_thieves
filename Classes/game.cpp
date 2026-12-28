#include "game.h"

#include <cassert>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <cstdlib>
#include <ctime>

#include "ai.h"
#include "character.h"
#include "terminal.h"
#include "dice.h"
#include "helper.h"
#include "chapter.h"
#include "walkthrough.h"

Game::Game(
  const int rng_seed,
  const Character& character
)
  : Game(character)
{
  if (m_verbose) { std::clog << __func__ << std::endl; }
  Dice::Get()->SetSeed(rng_seed);
}

Game::Game(const Character& character)
  :
    m_character{character},
    m_has_lost{false},
    m_has_won{false},
    m_observer{nullptr}
{

}

void Game::DoChapter()
{
  if (m_has_lost || m_has_won) return;

  DoChapter(Chapter(GetCurrentChapterNumber()));
}

void Game::DoChapter(const Chapter& chapter)
{
  if (m_has_lost || m_has_won) return;
  assert(!IsDead(m_character));

  const int chapter_number{GetCurrentChapterNumber()};
  assert(chapter.GetChapterNumber() == chapter_number);

  chapter.SetObserver(m_observer);

  chapter.Do(m_character);

  if (IsDead(m_character)) { m_has_lost = true; }
  if (chapter_number == 400)
  {
    assert(!IsDead(m_character));
    m_has_won = true;
  }
}

int Game::GetCurrentChapterNumber() const noexcept
{
  return GetCurrentChapter(m_character);
}


