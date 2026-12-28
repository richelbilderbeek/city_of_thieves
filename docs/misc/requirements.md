# Requirements

<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

These are the requirements of City of Thieves.
These are a draft, extracted from the website's content and the game's code.
The 'Source' column links to where a requirement was found.
Where the sources disagree, see [Contradictions](#contradictions).

## R1. Requirements

The requirements of these requirements.

ID|Requirement|Source
---|---|---
R1.1|These requirements are not followed yet: they are a draft|Richel Bilderbeek

## R2. Goal

What the game is.

ID|Requirement|Source
---|---|---
R2.1|The game is a text adventure game after the gamebook City of Thieves by Ian Livingstone|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/docs/README.md#L3)
R2.2|The game uses the original text of the book, with permission|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/About.txt#L8)
R2.3|The game can be won: there is a route from the first chapter to the last|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Hints.txt#L1), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/ClassesTest/walkthrough_test.cpp#L8)
R2.4|On that route, any player should be able to win fairly easily, no matter how weak the initial dice rolls|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Hints.txt#L5)
R2.5|The website helps users install, play and understand the game|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/docs/CONTRIBUTING.md#L5)

## R3. Versions

Where the game can be played.

ID|Requirement|Source
---|---|---
R3.1|There is a console version|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Console/main.cpp#L7)
R3.2|There is a desktop version, which starts at full screen|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Desktop/qtmain.cpp#L12)
R3.3|There is a Nintendo DS version|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Makefile#L9)
R3.4|There is an online version, which is the console version playable in a browser, without installing anything|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/docs/play.md#L4)
R3.5|All versions use the same game code and the same story|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/observer.h#L9)
R3.6|Text is wrapped at 80 characters per line, or at 32 characters per line on the Nintendo DS|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/observer.cpp#L6)
R3.7|Text on the console appears character by character, except in the online version, where it is shown at once|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/terminal.cpp#L34), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/terminal.cpp#L41)
R3.8|The desktop version always shows the condition, skill, luck, gold, provisions and items of the player|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/QtClasses/qtgamedialog.cpp#L101)
R3.9|The desktop version plays background music in a loop|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/QtClasses/qtgamedialog.cpp#L43)
R3.10|The desktop version is closed by pressing Escape|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/QtClasses/qtgamedialog.cpp#L76)

## R4. Main menu

The menu shown when starting the game.

ID|Requirement|Source
---|---|---
R4.1|The menu has the options to start the game, show the teaser, show the introduction, show the manual, show the hints, show the about text and quit|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/menudialog.cpp#L118)
R4.2|Debug versions also have the options to create a graph of all chapters and to let an AI solve the game|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/menudialog.cpp#L128)
R4.3|When a game has ended, the player goes back to the main menu|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/menudialog.cpp#L207)
R4.4|The about text shows the version, the author and the original author|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/About.txt#L2)

## R5. Choosing

How the player makes choices.

ID|Requirement|Source
---|---|---
R5.1|The player chooses by the number of an option, where the first option is number zero|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/terminal.cpp#L78)
R5.2|Input that is not a number, or not the number of an option, is rejected with a message, after which the player can try again|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/terminal.cpp#L112), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/ClassesTest/edge_cases_test.cpp#L56)
R5.3|If there is only one option, it is chosen automatically|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/terminal.cpp#L91), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/ClassesTest/edge_cases_test.cpp#L69)
R5.4|Only options that the player can choose are shown, for example depending on gold, items or monsters fought|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/condition.cpp#L55)

## R6. Character creation

How a game starts.

ID|Requirement|Source
---|---|---
R6.1|The initial skill is 3 plus one dice roll|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/menudialog.cpp#L43), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L7)
R6.2|The player's initial condition is 12 plus the sum of two dice rolls. This is written down in the start of the book, which is considered canon|Richel Bilderbeek, [1](https://github.com/richelbilderbeek/city_of_thieves/blob/fcf7c1ff77ef7f866b9ead90789874305c048e99/Files/Manual.txt#L9), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/fcf7c1ff77ef7f866b9ead90789874305c048e99/Classes/menudialog.cpp#L44), [3](https://github.com/richelbilderbeek/city_of_thieves/blob/fcf7c1ff77ef7f866b9ead90789874305c048e99/ClassesTest/menudialog_play_test.cpp#L113)
R6.3|The initial luck is 6 plus one dice roll|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/menudialog.cpp#L45), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L11)
R6.4|The player sees how difficult the game will be with this character, as a percentage|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/menudialog.cpp#L56)
R6.5|The player can reject a character as often as wanted, after which a new character is rolled|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/menudialog.cpp#L58)
R6.6|The player picks one of three potions: stamina, dexterity or luck|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/option.cpp#L34)
R6.7|The player chooses whether to use auto combat|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/menudialog.cpp#L77)
R6.8|The player starts with a shield, Carralif's sword, 30 gold pieces and 10 provisions. The sword is a gift from Carralif (page 24 of the book), the shield is not (page 15 of the book)|Richel Bilderbeek, [1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L50), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L57), [3](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L60)

## R7. Skill, condition and luck

The three scores of the player.

ID|Requirement|Source
---|---|---
R7.1|The base skill, condition and base luck never exceed their initial values|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L13), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L116)
R7.2|Equipment adds to the base skill|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L60), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L226)
R7.3|Only the best shield and the best sword count, unless a shield is cursed: then the cursed shield is used, which adds no skill. As the initial shield adds 1 skill, replacing it by the cursed shield costs 1 skill|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L60), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L88)
R7.4|To test your luck, two dice are rolled. The player is lucky if the sum is equal to or less than the luck score|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L42)
R7.5|Each time luck is tested, the base luck decreases by one|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L44), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L464)
R7.6|To test your skill, two dice are rolled. The test succeeds if the sum is equal to or less than the skill score. This is written in chapters 18, 168 and 190 of the book|[Issue 26](https://github.com/richelbilderbeek/city_of_thieves/issues/26), [1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L448)
R7.7|The player is dead when the condition is zero|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L307)
R7.8|The shields add this much skill: the cursed shield 0, the initial shield 1, the magnificent shield 2 and the unicorn shield 3. Each shield is better than the one before, to match the effect in the book when a shield replaces another|Richel Bilderbeek
R7.9|The magnificent shield and the unicorn shield also add 1 to the attack strength|Richel Bilderbeek (chapter 340 of the book), [1](https://github.com/richelbilderbeek/city_of_thieves/blob/ac4e849ccee0a74df5c00c371f2d1dc35e09873f/Files/374.txt)

## R8. Provisions and potions

How the player recovers.

ID|Requirement|Source
---|---|---
R8.1|Eating a provision restores 4 condition points|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L66), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/chapter.cpp#L339)
R8.2|Drinking the dexterity potion restores the base skill to its initial value|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L190)
R8.3|Drinking the stamina potion restores the condition to its initial value|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L195), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/ClassesTest/edge_cases_test.cpp#L107)
R8.4|Drinking the luck potion increases the initial luck by one, then restores the base luck to that value|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L201)
R8.5|A potion can be used once|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L84), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L203)
R8.6|The player can eat and drink at any time, except in a battle: at the start of each chapter, before going on with the story or before the battle starts. When there is no option, the player is only asked to do so if it restores or increases anything|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L66)

## R9. Inventory

What the player carries.

ID|Requirement|Source
---|---|---
R9.1|The player can view the inventory whenever there is a choice between options in the story|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/chapter.cpp#L317)
R9.2|The inventory shows the scores, gold, provisions, items and monsters fought|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L352)
R9.3|The inventory shows which equipment is used and its effect on skill|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L371), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/ClassesTest/edge_cases_test.cpp#L119)
R9.4|The inventory does not show that the copper scorpion brooch decreases luck|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L412)
R9.5|An item can be carried only once|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L79)
R9.6|Gold and provisions never become negative|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L133), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L146)
R9.7|When the player loses a random item, any item can be lost, including the sword|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L100), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/consequence.cpp#L180)

## R10. Battles

How the player fights.

ID|Requirement|Source
---|---|---
R10.1|The attack strength of the player and of a monster is the skill plus two dice rolls. A magic helmet and the better shields add to that of the player|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L25), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L85)
R10.2|The one with the highest attack strength wounds the other. If these are equal, nobody is wounded|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L27), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/fightingchapter.cpp#L155)
R10.3|A wound costs a monster 2 condition points, and costs the player the attack damage of the monster, which is usually 2|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/fightingchapter.cpp#L258), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/monster.cpp#L55)
R10.4|After each wound, the player can use luck, unless auto combat is used|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L48), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/fightingchapter.cpp#L132)
R10.5|Using luck after wounding a monster: with luck the monster loses 2 extra condition points, without luck 1 less|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L50)
R10.6|Using luck after being wounded: with luck the player loses 1 condition point less, without luck 1 more|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L52)
R10.7|The player is not asked to use luck when it cannot change the outcome of the battle|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/docs/NEWS.md#L29), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/fightingchapter.cpp#L259)
R10.8|The player can only escape when the story allows it. Escaping costs 2 condition points. The player can use luck on this wound: with luck it costs 1 point less, without luck 1 more|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L34), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/fightingchapter.cpp#L205)
R10.9|Multiple monsters are fought one after another, or at the same time. In the latter case, all monsters attack in each round, yet the player can wound only one|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L36), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/fightingchapter.cpp#L64)
R10.10|A monster with a fiery breath does 2 extra damage per round, with a chance of one half|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/fightingchapter.cpp#L320), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/ClassesTest/edge_cases_test.cpp#L222)
R10.11|The silver scorpion brooch restores 1 condition point after each battle, yet does not resurrect the player|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/fightingchapter.cpp#L39), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/docs/NEWS.md#L42)

## R11. Shops and games

Where the player spends and wins gold.

ID|Requirement|Source
---|---|---
R11.1|A shop only offers items that the player can afford and does not have yet|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/shopchapter.cpp#L32)
R11.2|A pawn shop only offers to buy items that the player has|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/pawnshopchapter.cpp#L33)
R11.3|The player can always leave a shop|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/shopchapter.cpp#L28)
R11.4|Ball game: the player and the man take turns in rolling a die. Whoever first rolls a one, pays the other 5 gold pieces|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/378.txt#L1), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/ballgamechapter.cpp#L18)
R11.5|Dice game: the player and three dwarves each roll two dice. The player wins 6 gold pieces with the highest total and loses 2 gold pieces if any dwarf has a higher total. It can be played at most four times|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/206.txt#L1), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/dicegamechapter.cpp#L30)
R11.6|Pill game: the player dies with a chance of one in six, else gets 20 gold pieces|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/223.txt#L4), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/pillgamechapter.cpp#L17)

## R12. Story

How the story is told.

ID|Requirement|Source
---|---|---
R12.1|Each chapter of the story is in its own text file, in the `Files` folder|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/docs/faq.md#L13)
R12.2|A chapter can be visited only once, except for a few that are allowed to be revisited|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L98), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/character.cpp#L334)
R12.3|The story can change the skill, condition, luck, gold, provisions, items and arrows of the player|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/consequence.cpp#L57)
R12.4|Each arrow that hits the player costs 3 condition points|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/consequence.cpp#L77)
R12.5|To slay Zanbar Bone, the player needs the tattoo, lotus flower, black pearls, hag's hair and silver arrow|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/condition.cpp#L72)
R12.6|The game is won at chapter 400|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/game.cpp#L47)
R12.7|The game is lost when the player dies|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Classes/game.cpp#L46)
R12.8|Differences with the book are described in the manual|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Files/Manual.txt#L88)

## R13. Technical

Requirements about the code.

ID|Requirement|Source
---|---|---
R13.1|The game is written in C++|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/Makefile#L31)
R13.2|All code of the game is covered by tests, i.e. code coverage is 100%|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/.github/workflows/check_build.yaml#L30)
R13.3|Games with the same random number generator seed give the same results|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/ClassesTest/game_test.cpp#L30)
R13.4|A CI script checks that the game can be built and that its tests pass|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/.github/workflows/check_build.yaml#L21)
R13.5|CI scripts check the Markdown style, the spelling, the links and the Bash style|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/.github/workflows/check_markdown.yaml#L2), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/.github/workflows/check_spelling.yaml#L2), [3](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/.github/workflows/check_links.yaml#L10), [4](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/.github/workflows/check_bash_style.yaml#L1)
R13.6|A CI script deploys the website, including the online version of the game|[1](https://github.com/richelbilderbeek/city_of_thieves/blob/d06f7bb2a6397fba38cbd02b91083df6bab7add3/.github/workflows/create_zensical_website.yaml#L18)
R13.7|The game is developed using Test-Driven Development: write a minimal test first, commit, confirm that the code is broken, fix the code, confirm that the code works again, then commit and push|Richel Bilderbeek
R13.8|All requirements that can be tested by code, are tested by code|Richel Bilderbeek
R13.9|The in-code tests of requirements refer to the requirement number and description in a docstring, e.g. `/// R1.2: title`|Richel Bilderbeek

## R14. Errors in the book

Errors in the book that were found by human readers.
These requirements overrule the book,
unless the book itself proves these wrong.

ID|Requirement|Source
---|---|---
R14.1|The bite of the serpent queen costs 4 condition and 1 skill when it comes as a surprise, before the fight. In the fight, a wound costs the usual 2 condition. The wiki calls this an error, but both are correct: an unprepared player gets more damage|Richel Bilderbeek, [Wiki](https://fightingfantasy.fandom.com/wiki/City_of_Thieves_%28book%29#Errors), [1](https://github.com/richelbilderbeek/city_of_thieves/blob/0ada62d5388ac350b2096efb32f83cae6e1b373b/Files/79.txt#L3), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/0ada62d5388ac350b2096efb32f83cae6e1b373b/Files/249.txt#L3), [3](https://github.com/richelbilderbeek/city_of_thieves/blob/0ada62d5388ac350b2096efb32f83cae6e1b373b/Files/253.txt#L3)
R14.2|The player starts with a shield, as written at page 15 of the book. The wiki incorrectly states that this is not the case|Richel Bilderbeek
R14.3|The magnificent shield increases the attack strength by 1, as written in chapter 340 of the book. The skill it adds is that of [R7.8](#r7-skill-condition-and-luck)|Richel Bilderbeek, [Wiki](https://fightingfantasy.fandom.com/wiki/City_of_Thieves_%28book%29#Errors), [1](https://github.com/richelbilderbeek/city_of_thieves/blob/0ada62d5388ac350b2096efb32f83cae6e1b373b/Files/340.txt#L1)
R14.4|The lowest possible initial luck is 7. The player starts with 10 provisions. The pre-generated characters that some editions have, which break this rule, are not used|[Wiki](https://fightingfantasy.fandom.com/wiki/City_of_Thieves_%28book%29#Errors), [1](https://github.com/richelbilderbeek/city_of_thieves/blob/0ada62d5388ac350b2096efb32f83cae6e1b373b/Classes/menudialog.cpp#L45), [2](https://github.com/richelbilderbeek/city_of_thieves/blob/0ada62d5388ac350b2096efb32f83cae6e1b373b/Classes/character.cpp#L57)
R14.5|The player can eat provisions without being instructed to by the story|[Wiki](https://fightingfantasy.fandom.com/wiki/City_of_Thieves_%28book%29#Errors)
R14.6|The player starts with one dose of the chosen potion, not two|[Wiki](https://fightingfantasy.fandom.com/wiki/City_of_Thieves_%28book%29#Errors), [1](https://github.com/richelbilderbeek/city_of_thieves/blob/0ada62d5388ac350b2096efb32f83cae6e1b373b/Classes/character.cpp#L67)
R14.7|The player does not start with a lantern|[Wiki](https://fightingfantasy.fandom.com/wiki/City_of_Thieves_%28book%29#Errors), [1](https://github.com/richelbilderbeek/city_of_thieves/blob/0ada62d5388ac350b2096efb32f83cae6e1b373b/Classes/character.cpp#L60)
R14.8|The city Salamonis is spelled as such, where the map in one edition has 'Salamons'|[Wiki](https://fightingfantasy.fandom.com/wiki/City_of_Thieves_%28book%29#Errors)
R14.9|The key that the innkeeper gives in the introduction is called a room key, as it is not the iron key that can be used later|[Wiki](https://fightingfantasy.fandom.com/wiki/City_of_Thieves_%28book%29#Errors)

## R15. Simulation

How the game plays by itself, for the article.

ID|Requirement|Source
---|---|---
R15.1|The console version can play by itself, using choices from a file. This is described at [the page about the simulation](simulation.md)|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)
R15.2|The simulation can read the chapter files from any folder|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)
R15.3|The simulation plays a given number of games for each character in a file|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)
R15.4|The simulation makes each choice using a strategy file. If a situation is not in that file, it stops with an error: it never guesses|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)
R15.5|The simulation uses the same code for the rules as the normal game|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)
R15.6|The simulation sets the seed of the random number generator per character, so that the results are reproducible|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)
R15.7|The simulation does not show text and does not wait|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)
R15.8|The simulation saves the number of games played and won per character to a file|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)
R15.9|The fraction of games won in the example games of the article matches the calculated chance to win|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)
R15.10|The actual game cannot be simulated until the article is written, as its author must not know the results before that|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)
R15.11|If a chapter uses a feature that cannot be simulated yet, the simulation stops with an error|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)
R15.12|If a file or argument is incorrect, the simulation stops with an error|[Issue 28](https://github.com/richelbilderbeek/city_of_thieves/issues/28)

## Contradictions

Places where the sources disagree are listed here.
The requirements above follow the book, which is considered canon,
except for [its known errors](#r14-errors-in-the-book).
After that, these follow the manual and the story, not the code.

There are currently no known contradictions.

<!-- markdownlint-enable MD013 -->
