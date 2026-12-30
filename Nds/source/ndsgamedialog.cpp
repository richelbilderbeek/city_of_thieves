#include "ndsgamedialog.h"

#include <cassert>
#include <sstream>
#include <iostream>
#include <stdexcept>

#include <stdio.h>

#include <nds.h>
#include <maxmod9.h>
#include "soundbank.h"
#include "soundbank_bin.h"

#include "ndsgamedialog.h"
#include "helper.h"
#include "chapter.h"
#include "menudialog.h"
#include "helper.h"
#include "dice.h"
#include "ZanbarBoneBackground.h"

NdsGameDialog::NdsGameDialog(const int /* argc */, char* /* argv */[])
  : m_key_pressed{-1},
    m_options{},
    m_screen_bottom{}
{
  consoleDemoInit();
  consoleDebugInit(DebugDevice_CONSOLE);

  videoSetMode(MODE_FB0);
  vramSetBankA(VRAM_A_LCD);

  mmInitDefaultMem((mm_addr)soundbank_bin);

  consoleInit(&m_screen_bottom, 3,BgType_Text4bpp, BgSize_T_256x256, 31, 0, false, true);

  consoleSelect(&m_screen_bottom);

  ZanbarBoneBackground().Draw(VRAM_A,0,0);
}

void NdsGameDialog::CharacterChanged(const Character& /* character */)
{
  //Keep showing Zanbar Bone's head
}

std::string NdsGameDialog::IntToKey(const int i) const
{
  switch (i)
  {
    case 0: return "^";
    case 1: return ">";
    case 2: return "V";
    case 3: return "<";
    case 4: return "X";
    case 5: return "A";
    case 6: return "B";
    case 7: return "Y";
    case 8: return "L";
    case 9: return "R";
    case 10: return "T";
    case 11: return "E";
    default: return " ";
  }
}

Option NdsGameDialog::RequestOption(const std::vector<Option>& options)
{
  swiWaitForVBlank();

  m_options = options;
  std::vector<int> valid_indices;
  const int n_options{static_cast<int>(options.size())};
  for (int i=0; i!=n_options; ++i)
  {
    valid_indices.push_back(i);
    std::stringstream text;
    text << "[" << IntToKey(i) << "] " << options[i].GetText() << '\n';
    ShowText(text.str());
  }
  if (n_options == 1) { return options[0]; }

  while(1)
  {
    ProcessEvents();

    if (m_key_pressed != -1)
    {
      int key_pressed = m_key_pressed;
      if (key_pressed >= 0 && key_pressed < static_cast<int>(options.size()))
      {
        m_key_pressed = -1;
        return options[key_pressed];
      }
      else
      {
        m_key_pressed = -1;
      }
    }
  }
}

void NdsGameDialog::ShowText(const std::string& text)
{
  consoleSelect(&m_screen_bottom);

  // From https://en.wikipedia.org/wiki/Words_per_minute#Reading_and_comprehension:
  // the number of characters per minute tends to be around 1000 for all the tested languages
  // Human:
  double wait_character_msec{2500.0};

  const std::string lines = Helper().StrToLines(text,GetNumberOfCharsPerLine());
  for (const char c: lines)
  {
    scanKeys(); //Don't forget!
    const int keys_down = keysDown();
    if (keys_down) { wait_character_msec = 0.0; }

    Helper().Cout(c);
    Helper().Wait(wait_character_msec);
  }
}

void NdsGameDialog::Start()
{
  mmLoad(MOD_MY_MUSIC); //Causes a freeze
  mmStart(MOD_MY_MUSIC,MM_PLAY_LOOP);

  Dice::Get()->SetSeed(42);
  MenuDialog menu;
  menu.SetObserver(this);
  menu.Execute();
}

void NdsGameDialog::ProcessEvents()
{
  scanKeys(); //Don't forget!
  const int keys_down = keysDown();
  if (keys_down)
  {
    if (     keys_down & KEY_UP    ) { m_key_pressed =  0; }
    else if (keys_down & KEY_RIGHT ) { m_key_pressed =  1; }
    else if (keys_down & KEY_DOWN  ) { m_key_pressed =  2; }
    else if (keys_down & KEY_LEFT  ) { m_key_pressed =  3; }
    else if (keys_down & KEY_X     ) { m_key_pressed =  4; }
    else if (keys_down & KEY_A     ) { m_key_pressed =  5; }
    else if (keys_down & KEY_B     ) { m_key_pressed =  6; }
    else if (keys_down & KEY_Y     ) { m_key_pressed =  7; }
    else if (keys_down & KEY_L     ) { m_key_pressed =  8; }
    else if (keys_down & KEY_R     ) { m_key_pressed =  9; }
    else if (keys_down & KEY_START ) { m_key_pressed = 10; }
    else if (keys_down & KEY_SELECT) { m_key_pressed = 11; }
  }

  swiWaitForVBlank();
}

void NdsGameDialog::Wait()
{
  const double n_secs{1.0};
  const int n{static_cast<int>(n_secs * 200.0)};
  for (int i=0; i!=n; ++i)
  {
    swiWaitForVBlank();
    scanKeys(); //Don't forget!
    if (keysDown()) break;
  }
}
