#ifndef MENUDIALOG_H
#define MENUDIALOG_H

#include "option.h"

struct Observer;

struct MenuDialog
{
  MenuDialog();

  void Execute();

  /// Set the maximum number of games the AI may play to solve the game
  void SetMaxNumberOfSolveGames(const int n) { m_max_n_solve_games = n; }
  void SetObserver(Observer * const observer) { m_observer = observer; }
  void ShowAbout();
  void ShowIntroduction();
  void ShowManual();
  void ShowTeaser();
  void ShowHints();

  private:

  int m_max_n_solve_games;
  Observer * m_observer;

  static const bool m_verbose{false};

  Character CreateCharacter() const noexcept;

  std::string GetAboutText() const noexcept { return "About"; }
  std::string GetCreateGraphText() const noexcept { return "Create graph"; }
  std::string GetHintsText() const noexcept { return "Hints"; }
  std::string GetIntroductionText() const noexcept { return "Introduction"; }
  std::string GetManualText() const noexcept { return "Manual"; }
  std::vector<Option> GetMenuOptions() const noexcept;
  std::string GetQuitText() const noexcept { return "Quit"; }
  std::string GetSolveGameText() const noexcept { return "Solve game"; }
  std::string GetStartGameText() const noexcept { return "Start game"; }
  std::string GetTeaserText() const noexcept { return "Teaser"; }

  Option RequestOption(const std::vector<Option>& valid_inputs) const;
  void ShowText(const std::string& text) const;

  void StartGame();
};

#endif // MENUDIALOG_H
