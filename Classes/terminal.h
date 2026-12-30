#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdexcept>
#include <string>
#include <vector>

#include "option.h"
#include "observer.h"
struct Chapter;
struct Game;

/// Thrown when input is requested, yet the player has ended the input,
/// by pressing Ctrl+D (or, on Windows, Ctrl+Z followed by Enter)
struct InputEnded final : public std::runtime_error
{
  InputEnded() : std::runtime_error("The input has ended") {}
};

///Shows the Game
struct Terminal final : public Observer
{
  Terminal();

  void ConnectTo(const Chapter& chapter);

  int GetNumberOfCharsPerLine() const noexcept override;

  void SetAutoPlay(const bool auto_play) { m_auto_play = auto_play; }
  void SetSilent(const bool silent) { m_silent = silent; }

  /// When input is requested, this slot is called.
  /// Throws InputEnded if there is no more input
  int SlotRequestInput(const std::vector<int>& valid_inputs);

  void CharacterChanged(const Character& character) override;
  Option RequestOption(const std::vector<Option>& valid_inputs) override;
  void ShowText(const std::string& text) override;
  void Wait() override;

  private:

  bool m_auto_play;

  bool m_silent;

  ///Waiting time between characters in seconds
  double m_wait_character_secs;

  ///Waiting time to increase the suspense
  double m_wait_suspense;
};

#endif // TERMINAL_H
