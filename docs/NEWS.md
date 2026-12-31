# NEWS

## 2026-12-31: Version 1.12

- Add [#37](https://github.com/richelbilderbeek/city_of_thieves/issues/37):
  the game has a [DOI](https://doi.org/10.5281/zenodo.25760370)
- Fix [#38](https://github.com/richelbilderbeek/city_of_thieves/issues/38):
  the website mentions that the game originated with a Dutch version
- Add [#39](https://github.com/richelbilderbeek/city_of_thieves/issues/39):
  the website mentions the scientific paper that uses the game
- Fix: characters that only differ in their initial luck are different
- Split the code that reads a chapter into one function per keyword
- Remove code that was never used
- Add [#40](https://github.com/richelbilderbeek/city_of_thieves/issues/40):
  the website shows a [run-time speed profile](misc/runtime_speed_profile.md)
- Add [#41](https://github.com/richelbilderbeek/city_of_thieves/issues/41):
  the website shows [a solution](misc/solution.md)
  and [a graph of all chapters](misc/graph.md)
- Each chapter that the website mentions links to the text file of that chapter
- The website shows [all encounters](misc/encounters.md)
- Fix 15 typos in the story
- Remove files that were not used
- Add [a Docker image](download.md#docker-image) with the latest console version
- OCLint checks the code: the build fails if it finds a problem
- Add [#42](https://github.com/richelbilderbeek/city_of_thieves/issues/42):
  the console version can be quit by pressing Ctrl+D
- Do [#43](https://github.com/richelbilderbeek/city_of_thieves/issues/43):
  the article is moved to
  [its own repository](https://github.com/richelbilderbeek/article_city_of_thieves_by_team_spoiler)
- Do [#44](https://github.com/richelbilderbeek/city_of_thieves/issues/44):
  remove the Nintendo DS version, as it is no longer maintained

## 2026-12-29: Version 1.11

- Fix: when fighting two monsters at once, being lucky does more damage
  to the first monster, instead of less
- Fix [#25](https://github.com/richelbilderbeek/city_of_thieves/issues/25):
  a lucky hit does 2 extra points of damage, instead of 1
- Fix: in the dice game, everyone rolls two dice, instead of one
- Fix: the cursed shield adds no skill, instead of taking 1 away.
  Replacing the initial shield by it hence costs 1 skill
- Fix [#26](https://github.com/richelbilderbeek/city_of_thieves/issues/26):
  when testing skill, a dice roll equal to the skill score succeeds
- Add [#28](https://github.com/richelbilderbeek/city_of_thieves/issues/28):
  the console version can play by itself, using choices from a file.
  See [the documentation](misc/simulation.md)
- Website: describe [all items and status effects](misc/items.md)
- Fix [#6](https://github.com/richelbilderbeek/city_of_thieves/issues/6):
  when the fight at the gate lasts more than six rounds,
  more guards are attracted, as in the book
- Add [#29](https://github.com/richelbilderbeek/city_of_thieves/issues/29):
  the desktop version can be played online too
- Add [#33](https://github.com/richelbilderbeek/city_of_thieves/issues/33):
  the online console version is also at
  [itch.io](https://richelbilderbeek.itch.io/city-of-thieves)
- The online console version has the same theme as the website
- Fix: the desktop version stops when pressing Escape,
  instead of running invisibly
- Fix: the desktop version uses less processor time
- Fix [#30](https://github.com/richelbilderbeek/city_of_thieves/issues/30):
  when the pirate surprises the player, this costs 2 attack strength,
  also when the player has an ordinary sword
- The inventory shows how many monsters are fought
- Fix: monsters with the same name can be fought more than once
- Fix: can always walk back to the stairs on the fourth floor of the tower
- Can eat, drink and see the inventory at the start of each chapter
- Can use luck when escaping from a fight
- Fix: removing an arrow restores 2 condition
- Fix: events in the story cannot be lost as if these are items
- Fix: no questions are asked to a dead player when fighting two monsters
- Fix: can escape with 2 condition, as luck can save the player
- Fix: can use luck when this saves the player from a wound of 4
- Fix: auto combat does not ask to use luck when fighting two monsters at once
- Fix: can eat, drink and see the inventory when the story has only one option
- Fix: when losing two random items, these are truly random
- About: update the version
- Introduction: the innkeeper gives a room key, instead of an iron key
- Manual: describe how to test your skill
- Fix: the penalty for being unlucky when testing luck is applied
- Fix: the first characters differ each time the game is started
- Fix: the initial condition is 12 plus the sum of two dice rolls,
  as in the book
- Fix: when testing luck, a dice roll equal to the luck score is lucky
- The online console version wraps its text at the width of the screen,
  so that it can be read on a phone
- Website: add [devlogs](devlogs/README.md)
- Fix: the mirror and the ring of ice can each be used once
  against the spirit stalker, instead of again and again
- Manual: use the same names for the potions as the game
- Remove chapter 402, as it could not be reached
- Fix [#35](https://github.com/richelbilderbeek/city_of_thieves/issues/35):
  backing out of the room of the zombies leads to chapter
  [277](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/277.txt),
  as in the book
- Website: show the versions of the downloads
- Website: remove the download for Windows, as it did not exist anymore
- Add a Singularity container with the latest console version,
  hosted on the GitHub Container Registry
- Add [CITATION.cff](https://github.com/richelbilderbeek/city_of_thieves/blob/main/CITATION.cff),
  which describes how to cite the game

## 2026-10-31: Version 1.10

- Added Zensical website
- Remove changelog in game
- Fix [#16](https://github.com/richelbilderbeek/city_of_thieves/issues/16):
   Using luck to prevent damage upon player decrease the damage inflicted

## 2022-06-20: Version 1.9

- Graph now shows locations' descriptions and monster statistics
- Added list of items and their usefulness
- Fix minor typos

## 2020-06-20: Version 1.8

- Can `make console`, `make desktop` and `make nds`

## 201?-??-??: Version 1.7

- Added autofight, thanks Jeroen Niemendal

## 2015-08-06: Version 1.6

- A dead lizardine does not spew fire anymore
- If enemy has condition of 2 or lower, query to use luck is removed
- If player has condition of 1, query to use luck is removed
- A monster is killed, query to escape is removed
- Text of 'Changelog.txt' looked weird, due to bug in StrToLines function
- NDS version shows head of Zanbar Bone in top screen

## 2015-08-04: Version 1.5

- Can increase speed of text in NDS and desktop version

## 2015-08-04: Version 1.4

- Works on Nintendo DS hardware
- Silver scorpion brooch does not resurrect character
- Does not leak files anymore

## 2015-07-29: Version 1.3

- Actually pay for many things
- Updated walkthrough class (as it suddenly has to pay more often)
- Give AI a reward when reaching Zanbar Bone's forest

## 2015-07-27: Version 1.2

- Can buy gold flower from miss Pipe for two provisions
- Can buy gold flower from miss Pipe for two provisions,
  when really still having two provisions
- Gold flower is really put in the inventory
- When giving the silver scorpion brooch to the serpent queen,
  the silver scorpion brooch is given,
  instead of the silver insect bracelet
- Changed all fonts to monospace
- Desktop version: show items in list
- Can only encounter the mummy once
- Do not show the bye text, nor apply the consequence when
  dead (thanks to Carmen IJsebaart)
- Can create graph (in debug mode)
- Graph shows vital items in double circle
- Chainmail coat only adds two skill points once

## 2015-07-26: Version 1.1

- Chainmail coat should really cost 20 gold pieces,
  instead of being free (thanks to Carmen IJsebaart)
- When the silver scorpion brooch is put on your leather tunic,
  it is really added to the inventory (thanks to Carmen IJsebaart)
- Create zip file with correct structure (thanks to Greg Fivash)

## 2015-07-26: Version 1.0

- First release

