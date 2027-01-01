# Requirements

<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

These are the requirements of City of Thieves.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.
This file is used to communicate about the game:
add, change or remove requirements here.
Requirements that are no longer needed are removed.

The requirements follow the book, which is considered canon,
except for [its known errors](#14-errors-in-the-book).
After that, these follow the manual and the story.

After adding a test or moving code, run `./scripts/update_requirement_proof.py`
to update the links to the proof.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R1.1 | All requirements are kept in [`docs/requirements.md`](https://github.com/richelbilderbeek/city_of_thieves/blob/main/docs/requirements.md), in a table for each section | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L140) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L141) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L181) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L182) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L184) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L185) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L218) |
| R1.2.1 | Each requirement that is done is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L220) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L143) |
| R1.4 | When a requirement mentions another section, such as [the battles](#10-battles), it links to that section | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L246) |

## 2. Goal

What the game is.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R2.1 | The game is a text adventure game after the gamebook City of Thieves by Ian Livingstone | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L277) |
| R2.2 | The game uses the original text of the book, with permission | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L278) |
| R2.3 | The game can be won: there is a route from the first chapter to the last | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L109) |
| R2.4 | On that route, any player should be able to win fairly easily, no matter how weak the initial dice rolls | To do | [1](https://github.com/richelbilderbeek/city_of_thieves/issues/34) |
| R2.5 | The website helps users install, play and understand the game | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L287) |

## 3. Versions

Where the game can be played.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R3.1 | There is a console version | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L521) |
| R3.2 | There is a desktop version, which starts at full screen | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L522) |
| R3.3 | It is possible to quit the console version by pressing Ctrl+D or Ctrl+C. On Windows, this is Ctrl+Z followed by Enter, or Ctrl+C | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L598) |
| R3.4 | City of Thieves has two online playable versions: (1) the console version, (2) the desktop version. Both can be played in a browser, without installing anything | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L523) |
| R3.5 | All versions use the same game code and the same story | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L525) |
| R3.6 | Text is wrapped at 80 characters per line. The online console version wraps at the width of the screen instead, if that is narrower | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L616) |
| R3.7 | Text on the console appears character by character, except in the online console version, where it is shown at once | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L632) |
| R3.8 | The desktop version always shows the condition, skill, luck, gold, provisions and items of the player | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L643) |
| R3.9 | The desktop version plays background music in a loop | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L645) |
| R3.10 | The desktop version is closed by pressing Escape, except online | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L646) |
| R3.11 | The website describes all items and all status effects. The swords and the armour have their own sections | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L548) |
| R3.12 | The online console version can also be played at [itch.io](https://richelbilderbeek.itch.io/city-of-thieves). A CI script uploads each new version to there | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L666) |
| R3.13 | Each version of the game at itch.io has a devlog, both [there](https://richelbilderbeek.itch.io/city-of-thieves/devlog) and on [this website](devlogs/README.md) | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L679) |
| R3.14 | The website, the online console version and the page at itch.io have the same theme: green text on a black screen | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L705) |
| R3.15 | The downloads are the latest version, or the website shows which version these are | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L722) |
| R3.16 | The game provides a Singularity container for its console version, so that it can be played on HPC clusters. It is hosted on the GitHub Container Registry | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L734) |
| R3.17 | When the text of the story is displayed, this is slowed down to reading speed, with the goal to increase immersion. The exception is the online console version | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L785) |
| R3.18 | The game provides a [Docker container](https://hub.docker.com/r/richelbilderbeek314/city_of_thieves) for its console version, so that it can be played everywhere | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L758) |
| R3.19 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/city_of_thieves/issues/47) |

## 4. Main menu

The menu shown when starting the game.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R4.1 | The menu has the options to start the game, show the teaser, show the introduction, show the manual, show the hints, show the about text and quit | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L117) |
| R4.2 | Debug versions also have the options to create a graph of all chapters and to let an AI solve the game | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L119) |
| R4.3 | When a game has ended, the player goes back to the main menu | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L131) |
| R4.4 | The about text shows the version, the author and the original author | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L666) |
| R4.5 | Each new game has different dice rolls, except in debug versions | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L798) |

## 5. Choosing

How the player makes choices.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R5.1 | The player chooses by the number of an option, where the first option is number zero | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L60) |
| R5.2 | Input that is not a number, or not the number of an option, is rejected with a message, after which the player can try again | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L61) |
| R5.3 | If there is only one option, it is chosen automatically | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L77) |
| R5.4 | Only options that the player can choose are shown, for example depending on gold, items or monsters fought | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L141) |

## 6. Character creation

How a game starts.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R6.1 | The initial skill is 3 plus one dice roll | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L213) |
| R6.2 | The player's initial condition is 12 plus the sum of two dice rolls. This is written down in the start of the book, which is considered canon | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L214) |
| R6.3 | The initial luck is 6 plus one dice roll | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L215) |
| R6.4 | The player sees how difficult the game will be with this character, as a percentage | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L216) |
| R6.5 | The player can reject a character as often as wanted, after which a new character is rolled | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L217) |
| R6.6 | The player picks one of three potions: stamina, dexterity or luck | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L248) |
| R6.7 | The player chooses whether to use auto combat | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L132) |
| R6.8 | The player starts with a shield, Carralif's sword, 30 gold pieces and 10 provisions. The sword is a gift from Carralif (page 24 of the book), the shield is not (page 15 of the book) | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L518) |

## 7. Skill, condition and luck

The three scores of the player.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R7.1 | The base skill, condition and base luck never exceed their initial values | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L256) |
| R7.2 | Equipment adds to the base skill | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L270) |
| R7.3 | Only the best shield and the best sword count, unless a shield is cursed: then the cursed shield is used, which adds no skill. As the initial shield adds 1 skill, replacing it by the cursed shield costs 1 skill | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L478) |
| R7.4 | To test your luck, two dice are rolled. The player is lucky if the sum is equal to or less than the luck score | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L269) |
| R7.5 | Each time luck is tested, the base luck decreases by one | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L281) |
| R7.6 | To test your skill, two dice are rolled. The test succeeds if the sum is equal to or less than the skill score. This is written in chapters [18](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/18.txt), [168](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/168.txt) and [190](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/190.txt) of the book | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L495) |
| R7.7 | The player is dead when the condition is zero | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L293) |
| R7.8 | The shields add this much skill: the cursed shield 0, the initial shield 1, the magnificent shield 2 and the unicorn shield 3. Each shield is better than the one before, to match the effect in the book when a shield replaces another | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L565) |
| R7.9 | The magnificent shield and the unicorn shield also add 1 to the attack strength (chapters [340](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/340.txt) and [374](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/374.txt) of the book) | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L567) |
| R7.10 | This equipment adds to the skill: Carralif's sword 2 (with this and the initial shield, the initial skill is 6 plus one dice roll, as in the book), the ordinary sword 1 (chapter [126](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/126.txt) of the book, where exchanging Carralif's sword for it costs 1 skill) and the chainmail coat 2 (chapter [46](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/46.txt) of the book) | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L578) |
| R7.11 | This equipment also changes the scores: the magic elven boots add 1 skill, the cursed white silk glove costs 2 skill, the golden scorpion brooch adds 2 luck and the copper scorpion brooch costs 1 luck | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L303) |

## 8. Provisions and potions

How the player recovers.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R8.1 | Eating a provision restores 4 condition points | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L325) |
| R8.2 | Drinking the dexterity potion restores the base skill to its initial value | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L335) |
| R8.3 | Drinking the stamina potion restores the condition to its initial value | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L336) |
| R8.4 | Drinking the luck potion increases the initial luck by one, then restores the base luck to that value | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L337) |
| R8.5 | A potion can be used once | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L339) |
| R8.6 | The player can eat and drink at any time, except in a battle: at the start of each chapter, before going on with the story or before the battle starts. When there is no option, the player is only asked to do so if it restores or increases anything | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L615) |
| R8.7 | The manual uses the same names for the potions as the game | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L809) |

## 9. Inventory

What the player carries.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R9.1 | The player can view the inventory whenever there is a choice between options in the story | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L362) |
| R9.2 | The inventory shows the scores, gold, provisions, items and monsters fought | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L373) |
| R9.3 | The inventory shows which equipment is used and its effect on skill | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L128) |
| R9.4 | The inventory does not show that the copper scorpion brooch decreases luck | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L391) |
| R9.5 | An item can be carried only once | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L402) |
| R9.6 | Gold and provisions never become negative | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L801) |
| R9.7 | When the player loses a random item, any item can be lost, including the sword. Events in the story cannot be lost | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L636) |

## 10. Battles

How the player fights.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R10.1 | The attack strength of the player and of a monster is the skill plus two dice rolls. A magic helmet and the better shields add to that of the player | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L422) |
| R10.2 | The one with the highest attack strength wounds the other. If these are equal, nobody is wounded | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L444) |
| R10.3 | A wound costs a monster 2 condition points, and costs the player the attack damage of the monster, which is usually 2 | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L446) |
| R10.4 | After each wound, the player can use luck, unless auto combat is used | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L596) |
| R10.5 | Using luck after wounding a monster: with luck the monster loses 2 extra condition points, without luck 1 less | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L311) |
| R10.6 | Using luck after being wounded: with luck the player loses 1 condition point less, without luck 1 more | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L339) |
| R10.7 | The player is not asked to use luck when it cannot change the outcome of the battle | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L742) |
| R10.8 | The player can only escape when the story allows it. Escaping costs 2 condition points. The player can use luck on this wound: with luck it costs 1 point less, without luck 1 more. The player is only asked to escape if it can be survived | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L765) |
| R10.9 | Multiple monsters are fought one after another, or at the same time. In the latter case, all monsters attack in each round, yet the player can wound only one | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L471) |
| R10.10 | A monster with a fiery breath does 2 extra damage per round, with a chance of one half | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L493) |
| R10.11 | The silver scorpion brooch restores 1 condition point after each battle, yet does not resurrect the player | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L509) |
| R10.12 | The game keeps track of how many monsters are fought | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L526) |
| R10.13 | The story can have a maximum number of rounds for a fight. When the player wins later than that, the story continues at another chapter. For example, a fight of more than six rounds in chapter [10](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/10.txt) attracts more guards | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L543) |

## 11. Shops and games

Where the player spends and wins gold.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R11.1 | A shop only offers items that the player can afford and does not have yet | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L403) |
| R11.2 | A pawn shop only offers to buy items that the player has | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L627) |
| R11.3 | The player can always leave a shop | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L404) |
| R11.4 | Ball game: the player and the man take turns in rolling a die. Whoever first rolls a one, pays the other 5 gold pieces | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L443) |
| R11.5 | Dice game: the player and three dwarves each roll two dice. The player wins 6 gold pieces with the highest total and loses 2 gold pieces if any dwarf has a higher total. It can be played at most four times | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L412) |
| R11.6 | Pill game: the player dies with a chance of one in six, else gets 20 gold pieces | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L642) |

## 12. Story

How the story is told.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R12.1 | Each chapter of the story is in its own text file, in the `Files` folder | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L824) |
| R12.2 | A chapter can be visited only once, except for a few that are allowed to be revisited | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L660) |
| R12.3 | The story can change the skill, condition, luck, gold, provisions, items and arrows of the player | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L718) |
| R12.4 | Each arrow that hits the player costs 3 condition points, of which 2 are restored when it is removed | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L741) |
| R12.5 | To slay Zanbar Bone, the player needs the tattoo, lotus flower, black pearls, hag's hair and silver arrow | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L754) |
| R12.6 | The game is won at chapter [400](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/400.txt) | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L771) |
| R12.7 | The game is lost when the player dies | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L369) |
| R12.8 | Differences with the book are described in the manual | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L879) |
| R12.9 | When the pirate surprises the player (chapter [152](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/152.txt) of the book), 2 points are deducted from the attack strength of the player during each attack round, whatever sword the player has | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L598) |
| R12.10 | The places that can be visited more than once are the fourth and fifth floor of Zanbar Bone's tower, the sewers and the pirate ship. No street can be visited twice | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L838) |
| R12.11 | Each chapter of the story can be reached | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L868) |

## 13. Technical

Requirements about the code.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R13.1 | The game is written in C++ | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L885) |
| R13.2 | All code of the game is covered by tests, i.e. code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L886) |
| R13.3 | Games with the same random number generator seed give the same results | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/simulation_test.cpp#L122) |
| R13.4 | A CI script checks that the game can be built and that its tests pass | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L887) |
| R13.5 | CI scripts check the Markdown style, the spelling, the links and the Bash style | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L888) |
| R13.6 | A CI script deploys the website, including the online versions of the game | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L889) |
| R13.7 | The game is developed using Test-Driven Development: write a minimal test first, commit, confirm that the code is broken, fix the code, confirm that the code works again, then commit and push | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L914) |
| R13.8 | All requirements that can be tested by code, are tested by code | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L222) |
| R13.9 | The game has a DOI | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L936) |
| R13.10 | The game needs a DOI, because it is used in a scientific paper | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L947) |
| R13.11 | All files in [`docs/misc`](https://github.com/richelbilderbeek/city_of_thieves/tree/main/docs/misc), except `README.md`, have a snake_case filename | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L502) |
| R13.12 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L513) |

## 14. Errors in the book

Errors in the book, of which most were found by
[the readers of a wiki](https://fightingfantasy.fandom.com/wiki/City_of_Thieves_%28book%29#Errors).
These requirements overrule the book,
unless the book itself proves these wrong.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R14.1 | The bite of the serpent queen costs 4 condition and 1 skill when it comes as a surprise, before the fight. In the fight, a wound costs the usual 2 condition. The wiki calls this an error, but both are correct: an unprepared player gets more damage | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L532) |
| R14.2 | The player starts with a shield, as written at page 15 of the book. The wiki incorrectly states that this is not the case | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L920) |
| R14.3 | The magnificent shield increases the attack strength by 1, as written in chapter [340](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/340.txt) of the book. The skill it adds is that of [R7.8](#7-skill-condition-and-luck) | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L785) |
| R14.4 | The lowest possible initial luck is 7. The player starts with 10 provisions. The pre-generated characters that some editions have, which break this rule, are not used | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L219) |
| R14.5 | The player can eat provisions without being instructed to by the story | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L798) |
| R14.6 | The player starts with one dose of the chosen potion, not two | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L340) |
| R14.7 | The player does not start with a lantern | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/rules_test.cpp#L808) |
| R14.8 | The city Salamonis is spelled as such, where the map in one edition has 'Salamons' | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L926) |
| R14.9 | The key that the innkeeper gives in the introduction is called a room key, as it is not the iron key that can be used later | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/edge_cases_test.cpp#L556) |

## 15. Simulation

How the game plays by itself, for
[the article](https://richelbilderbeek.github.io/article_city_of_thieves/).

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R15.1 | The console version can play by itself, using choices from a file. This is described at [the page about the simulation](misc/simulation.md) | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L955) |
| R15.2 | The simulation can read the chapter files from any folder | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/simulation_test.cpp#L175) |
| R15.3 | The simulation plays a given number of games for each character in a file | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/simulation_test.cpp#L134) |
| R15.4 | The simulation makes each choice using a strategy file. If a situation is not in that file, it stops with an error: it never guesses | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/simulation_test.cpp#L149) |
| R15.5 | The simulation uses the same code for the rules as the normal game | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L956) |
| R15.6 | The simulation sets the seed of the random number generator per character, so that the results are reproducible | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/simulation_test.cpp#L123) |
| R15.7 | The simulation does not show text and does not wait | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/simulation_test.cpp#L112) |
| R15.8 | The simulation saves the number of games played and won per character to a file | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/simulation_test.cpp#L135) |
| R15.9 | The fraction of games won in the example games of the article matches the calculated chance to win | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/simulation_test.cpp#L89) |
| R15.10 | The actual game cannot be simulated until the article is written, as its author must not know the results before that | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/simulation_test.cpp#L206) |
| R15.11 | The simulation supports all features of the game: shops, the pawn shop, the ball, dice and pill games, fighting two monsters at once, fights with a maximum number of rounds, fights with a changed attack strength, random monsters, random changes and options that depend on the monsters fought | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/simulation_test.cpp#L213) |
| R15.12 | If a file or argument is incorrect, the simulation stops with an error | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/simulation_test.cpp#L284) |

## 16. Run-time speed profile

How fast the game calculates its chapters,
after [the same requirements of Conquer Chess](https://richelbilderbeek.github.io/conquer_chess/requirements/#r5-runtime-speed-profile).

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R16.1 | The website has a [page called 'Run-time speed profile'](misc/runtime_speed_profile.md), which shows where the game spends its time while it is played | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L298) |
| R16.2 | The page shows this by showing (1) how long the current version takes to calculate a chapter, (2) a flame graph for the current version, (3) a per-commit history of how long a chapter takes | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L300) |
| R16.3 | How long a chapter takes is shown for the current version: the time for the average, median and slowest chapter. This is without the time that the text is shown and that the player thinks | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L316) |
| R16.4 | The page links to a table that is stored as a CSV file, called `runtime_speed_profiles.csv`. The table shows the commits that changed the run-time speed. The column names are 'Commit', 'Average chapter (ms)', 'Median chapter (ms)', 'Slowest chapter (ms)' and 'Commit message' | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L335) |
| R16.5 | The page is updated by the CI script that builds the website, whenever the code changes | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L350) |
| R16.6 | The table is displayed as a time plot, where each commit is a timepoint. The commit numbers are not visible. On the vertical axis it shows the time in milliseconds. Each of the three times (average, median and slowest) is shown by a differently colored line. The plot is created by [a script](https://github.com/richelbilderbeek/city_of_thieves/blob/main/scripts/create_runtime_speed_profile_plot.py) | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L361) |
| R16.7 | The page also shows a call graph | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L303) |
| R16.8 | The vertical axis of the plot goes up to the maximum time the calculation of a chapter can take, which is the 50 milliseconds in which one character of text is shown, so that the player never waits for it. This maximum is shown as a horizontal dashed line | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L365) |
| R16.9 | The profile is made by playing the route of the walkthrough, always with the same dice rolls, so that it does not give away how likely it is to win the game | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L319) |

## 17. Overview and solution

How to get an overview of the game and how to win it.

| ID | Requirement | Status | Proof |
| --- | --- | --- | --- |
| R17.1 | The game provides a [page called 'Solution'](misc/solution.md) that provides at least 1 solution | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L382) |
| R17.2 | The game provides an overview of all the chapters as a graph, which is also displayed [on the website](misc/graph.md) | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/helper_test.cpp#L77) |
| R17.3 | The game tests for a solution to work and finish the game | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L390) |
| R17.4 | The same solution is shown at [the website](misc/solution.md) | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L391) |
| R17.5 | Whenever the website mentions a chapter (e.g. '[201](https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/201.txt)'), it provides a direct link to the text file of that chapter (e.g. `Files/201.txt`). A chapter that has been removed has no link | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L404) |
| R17.6 | The website has a page under 'Misc' called ['Encounters'](misc/encounters.md) that shows all chapters with their encounters, including the names and statuses of the monsters | Done | [1](https://github.com/richelbilderbeek/city_of_thieves/blob/main/ClassesTest/requirements_test.cpp#L457) |

<!-- markdownlint-enable MD013 -->
