#include "terminal.h"

#include <algorithm>
#include <cassert>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>

#include "chapter.h"
#include "game.h"
#include "getfile.h"
#include "helper.h"

#ifdef __EMSCRIPTEN__
#include <cstdlib>
#include <emscripten.h>

// Wait until the player submits a line on the web page (see Web/game.html)
EM_ASYNC_JS(char*, web_read_line, (), {
  const line = await Module.readLine();
  const size = lengthBytesUTF8(line) + 1;
  const ptr = _malloc(size);
  stringToUTF8(line, ptr, size);
  return ptr;
});
#endif

Terminal::Terminal()
  :
    m_auto_play{false},
    m_silent{false},
#if defined(__EMSCRIPTEN__)
    // On the web, text is shown at once: per-character timers are too slow
    m_wait_character_msec{0.0},
    m_wait_suspense{0.5}
#elif !defined(NDEBUG)
    m_wait_character_msec{0.0},
    m_wait_suspense{0.0}
#else
    m_wait_character_msec{0.05},
    m_wait_suspense{0.5}
#endif
{
  if (m_verbose) { std::clog << __func__ << std::endl; }
}

void Terminal::ConnectTo(const Chapter& chapter)
{
  chapter.SetObserver(this);
}

void Terminal::CharacterChanged(const Character& /* character */)
{
  #ifndef NDEBUG
  ShowText("Character has changed\n");
  #endif
}

int Terminal::GetNumberOfCharsPerLine() const noexcept
{
  #ifdef __EMSCRIPTEN__
  // The web page wraps the text at the width of the screen
  return 2000000000;
  #else
  return GetDefaultNumberOfCharsPerLine();
  #endif
}

Option Terminal::RequestOption(const std::vector<Option>& options)
{
  assert(!options.empty());
  const int n_options{static_cast<int>(options.size())};

  while (1)
  {
    std::vector<int> valid_indices;
    for (int i=0; i!=n_options; ++i)
    {
      valid_indices.push_back(i);
      assert(options[i].GetText().back() != '\n');
      std::stringstream text;
      text << "[" << i << "] " << options[i].GetText() << '\n';
      ShowText(text.str());
    }
    if (m_auto_play && n_options > 1)
    {
      //Pick the second option, unless that is to show the inventory,
      //as that does not bring the game further
      const bool is_inventory{
        options[1].GetConsequence().GetType() == ConsequenceType::show_inventory
      };
      return options[is_inventory ? 0 : 1];
    }
    const int chosen_index{SlotRequestInput(valid_indices)};
    assert(chosen_index >= 0);
    assert(chosen_index < n_options);
    return options[chosen_index];
  }
}

int Terminal::SlotRequestInput(const std::vector<int>& valid_inputs)
{
  assert(!valid_inputs.empty());
  if (valid_inputs.size() == 1) { return valid_inputs[0]; }
  while (1)
  {
    std::string s;
    #ifdef __EMSCRIPTEN__
    {
      char * const line{web_read_line()};
      s = line;
      std::free(line);
    }
    #else
    std::getline(std::cin,s);
    #endif
    if (!Helper().IsInt(s))
    {
      ShowText("Please enter an integer\n");
      continue;
    }
    const int i{Helper().ToInt(s)};
    const auto iter = std::find(std::begin(valid_inputs),std::end(valid_inputs),i);
    if (iter == std::end(valid_inputs))
    {
      std::stringstream t;
      std::copy(std::begin(valid_inputs),std::end(valid_inputs),std::ostream_iterator<int>(t,", "));
      std::string u{t.str()};
      u.pop_back(); u.pop_back(); //Pop the tailing comma and space
      ShowText("Please enter a valid input: " + u + "\n");
      continue;
    }
    return *iter;
  }
}

void Terminal::ShowText(const std::string& text)
{
  if (m_verbose) { std::clog << "Terminal::ShowText: showing " << text << std::endl; }
  if (m_silent) return;

  const std::string lines = Helper().StrToLines(text,GetNumberOfCharsPerLine());
  for (const char c: lines)
  {
    Helper().Cout(c); // Flushes on NDS
    Helper().Wait(m_wait_character_msec);
  }
}

void Terminal::Wait()
{
  Helper().Wait(m_wait_suspense);
}

