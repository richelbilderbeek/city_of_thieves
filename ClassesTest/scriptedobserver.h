#ifndef SCRIPTEDOBSERVER_H
#define SCRIPTEDOBSERVER_H

#include <algorithm>
#include <random>
#include <string>
#include <vector>

#include "observer.h"
#include "option.h"

/// An Observer that follows a script of option texts.
/// When the next scripted text is not among the options,
/// it picks a random option
struct ScriptedObserver : Observer
{
  explicit ScriptedObserver(const std::vector<std::string>& script, const int seed = 42)
    : m_script{script}, m_index{0}, m_rng(seed), m_n_character_changes{0}, m_text{}
  {
  }
  void CharacterChanged(const Character&) override { ++m_n_character_changes; }
  int GetNumberOfCharsPerLine() const noexcept override { return 80; }
  void ShowText(const std::string& text) override { m_text += text; }
  void Wait() override {}
  Option RequestOption(const std::vector<Option>& options) override
  {
    if (m_index < m_script.size())
    {
      const auto iter = std::find_if(
        std::begin(options), std::end(options),
        [this](const Option& option) { return option.GetText() == m_script[m_index]; }
      );
      if (iter != std::end(options))
      {
        ++m_index;
        return *iter;
      }
    }
    std::uniform_int_distribution<int> d(0, static_cast<int>(options.size()) - 1);
    return options[d(m_rng)];
  }
  std::vector<std::string> m_script;
  std::size_t m_index;
  std::mt19937 m_rng;
  int m_n_character_changes;
  std::string m_text; ///All text shown
};

#endif // SCRIPTEDOBSERVER_H
