#ifndef CHAPTER_H
#define CHAPTER_H

#include <string>
#include <vector>

#include "chaptertype.h"
#include "character.h"
#include "fightingchapter.h"
#include "luckchapter.h"
#include "optionschapter.h"
#include "pawnshopchapter.h"
#include "shopchapter.h"
#include "skillchapter.h"
#include "gamelostchapter.h"
#include "gamewonchapter.h"
#include "consequence.h"
#include "ballgamechapter.h"
#include "dicegamechapter.h"
#include "pillgamechapter.h"
#include "observer.h"

struct Chapter
{
  ///Create a chapter of the actual game
  Chapter(const int chapter_number);

  ///Create a chapter from the text of a chapter file
  Chapter(const int chapter_number, const std::string& chapter_text);
  Chapter(const Chapter&) = delete;
  Chapter& operator=(const Chapter&) = delete;

  ///Let the player do this chapter
  void Do(Character& character) const;

  ///The text displayed at the end of the chapter
  const std::string& GetByeText() const noexcept { return m_bye_text; }

  int GetChapterNumber() const noexcept { return m_chapter_number; }

  const Consequence& GetConsequence() const noexcept { return m_consequence; }

  const FightingChapter& GetFighting() const noexcept { return m_fighting_chapter; }
  FightingChapter& GetFighting() noexcept { return m_fighting_chapter; }

  const LuckChapter& GetLuck() const noexcept { return m_luck_chapter; }
  LuckChapter& GetLuck() noexcept { return m_luck_chapter; }

  int GetNextChapter() const noexcept { return m_consequence.GetNextChapter(); }

  Observer * GetObserver() const noexcept { return m_observer; }

  const OptionsChapter& GetOptions() const noexcept { return m_options_chapter; }
  OptionsChapter& GetOptions() noexcept { return m_options_chapter; }

  const PawnShopChapter& GetPawnShop() const noexcept { return m_pawn_shop_chapter; }
  PawnShopChapter& GetPawnShop() noexcept { return m_pawn_shop_chapter; }

  const ShopChapter& GetShop() const noexcept { return m_shop_chapter; }
  ShopChapter& GetShop() noexcept { return m_shop_chapter; }

  const SkillChapter& GetSkill() const noexcept { return m_skill_chapter; }
  SkillChapter& GetSkill() noexcept { return m_skill_chapter; }

  /// Get the type of chapter
  ChapterType GetType() const noexcept { return m_chapter_type; }

  Option RequestOption(const std::vector<Option>& options) const;

  void SetObserver(Observer * const observer) const noexcept { m_observer = observer; }

  ///Tell which question RequestOption will ask next
  void SetQuestion(const Question& question) const;

  void ShowText(const std::string& text) const;

  ///Is text shown? If not, there is no need to create it
  bool ShowsText() const;

  void Wait() const;

  private:

  BallGameChapter m_ball_game_chapter;

  ///The text displayed at the end of the chapter
  std::string m_bye_text;

  ///When there is no choice
  Consequence m_consequence;

  const int m_chapter_number;

  ChapterType m_chapter_type;

  DiceGameChapter m_dice_game_chapter;

  FightingChapter m_fighting_chapter;

  GameLostChapter m_game_lost_chapter;

  GameWonChapter m_game_won_chapter;

  LuckChapter m_luck_chapter;

  mutable Observer * m_observer;

  OptionsChapter m_options_chapter;

  PawnShopChapter m_pawn_shop_chapter;

  PillGameChapter m_pill_game_chapter;

  ShopChapter m_shop_chapter;

  SkillChapter m_skill_chapter;

  std::string m_text;

  ///Add the options to show the inventory, eat a provision and drink a potion
  static void AddRestOptions(std::vector<Option>& options, const Character& character);

  ///Show the inventory, eat a provision or drink a potion.
  ///Returns false if the option is something else
  bool DoRestOption(const Option& option, Character& character) const;

  ///Parse a keyword of the story, such as 'option', and what follows it
  void ParseKeyword(std::string keyword, std::stringstream& s);
  void ParseAttackStrength(std::stringstream& s);
  void ParseBye(std::stringstream& s);
  void ParseChange(std::stringstream& s);
  void ParseEscape(std::stringstream& s);
  void ParseFightBoth(std::stringstream& s);
  void ParseGoto(std::stringstream& s);
  void ParseLuck(std::stringstream& s);
  void ParseMaxRounds(std::stringstream& s);
  void ParseNoLuck(std::stringstream& s);
  void ParseNoSkill(std::stringstream& s);
  void ParseOption(std::stringstream& s);
  void ParseRandomMonsters(std::stringstream& s);
  void ParseSellItems(std::stringstream& s);
  void ParseShopItems(std::stringstream& s);
  void ParseSingleMonster(std::stringstream& s);
  void ParseSkill(std::stringstream& s);

  ///Let the player eat and drink at the start of a chapter without options,
  ///if this restores or increases anything
  void Rest(Character& character) const;
};

/// Summarize a normal chapter in a few words
std::string SummarizeChapter(const int chapter_number);

#endif // CHAPTER_H
