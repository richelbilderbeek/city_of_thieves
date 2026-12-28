# Simulation

<!-- markdownlint-disable MD013 --><!-- Tables and commands cannot be split up over lines, hence will break 80 characters per line -->

The console version of the game can play by itself,
using choices from a file. This is used by
[the article](https://richelbilderbeek.github.io/article_city_of_thieves/),
to check the calculated chance to win the game.

The actual game cannot be simulated yet,
as the author of the article must not know the results before
the article is written.
After that, set `is_article_written` in `Classes/simulation.cpp` to `true`.

## Usage

```bash
./Console/CityOfThievesConsole --simulate [chapter folder] [characters.csv] [strategy.csv] [number of games] [results.csv]
```

For example, from the root folder, after running `make console`:

```bash
./Console/CityOfThievesConsole --simulate ClassesTest/example_games/two_fights ClassesTest/example_games/two_fights/characters.csv ClassesTest/example_games/two_fights/strategy.csv 100000 results.csv
```

If something is wrong, the program shows an error and stops with exit code 1.
In that case, the results file is incomplete.

To use multiple processors, split up the characters file
and start the program once for each of these files.
This does not change the results, as each character has its own seed.

## Files

All files are comma-separated.

- Characters: `condition,skill,luck,potion,seed`
- Strategy: `question,chapter,monster_index,monster_condition,other_monster_condition,n_rounds_until_escape,n_rounds_left_in_time,n_dice_rounds_left,condition,initial_condition,skill,initial_skill,luck,initial_luck,gold,provisions,n_arrows,potion,items,monsters_fought,choice`
- Results: `condition,skill,luck,potion,n_games,n_games_won`

Column                   |Description
-------------------------|--------------------------------------------------------------
`question`               |The kind of choice, see below
`monster_index`          |The index of the monster that is fought, starting at 0. For a random monster, this is its index in the list it is picked from. Empty when not in a fight
`monster_condition`      |The condition of that monster, before the choice has an effect. Empty when not in a fight
`other_monster_condition`|When fighting two monsters at once: the condition of the other monster, 0 if it has just been defeated. Empty otherwise
`n_rounds_until_escape`  |The number of rounds until the player can escape, 0 if this is possible now. Empty when not in a fight or if the player cannot escape
`n_rounds_left_in_time`  |The number of rounds, including the current one, in which the player can still win in time, 0 if it is too late. Empty when not in a fight or if the fight has no maximum number of rounds
`n_dice_rounds_left`     |The number of rounds that can still be played in the dice game. Empty when not playing it
`condition`              |The condition of the player, before the choice has an effect
`skill`, `luck`          |The base values, i.e. without that of the equipment
`n_arrows`               |The number of arrows that stick in the player
`potion`                 |`health`, `skill`, `luck` or `none`
`items`                  |The names of all items and events, except for the potion, separated by spaces, in any order
`monsters_fought`        |The names of the monsters that have been defeated, separated by spaces, in any order. Only those that an option in any chapter depends on
`seed`                   |The seed of the random number generator, which is set once per character

Question                  |Asked when                               |Choices
--------------------------|-----------------------------------------|--------------------------------------------
`chapter`                 |At the start of a chapter                |`eat`, `drink`, `go_on` (if there are no options) or the chapter number of an option
`use_luck_after_hit`      |The player has hit a monster             |`yes`, `no`
`use_luck_after_being_hit`|The player is hit by a monster           |`yes`, `no`
`escape`                  |A round has ended                        |`yes`, `no`
`use_luck_when_escaping`  |The player is wounded when fleeing       |`yes`, `no`
`shop`                    |At the start and after buying something  |`leave` or the name of the item to buy
`pawn_shop`               |At the start and after selling something |`leave` or the name of the item to sell
`dice_game`               |Before each round                        |`yes`, `no`

If multiple options go to the same chapter, add what is given up,
such as `141 lantern` or `434 provisions`.

A question is only asked if it has a use:

- `chapter`, in a chapter without options: when eating restores condition
  or when drinking the potion restores or increases anything
- `use_luck_after_hit`: when the monster survives a normal hit
- `use_luck_after_being_hit`: when the player survives when lucky
- `escape`: when the story allows it and the player survives when lucky
- `shop` and `pawn_shop`: when there is something to buy or sell
- `dice_game`: when the player has at least 2 gold pieces

When fighting two monsters at once, the first monster has index 0.
Only this one can be hit. After it is defeated, the second monster
is fought like any other, with an empty `other_monster_condition`.

## Tests

The simulation is tested on:

- The four example games of the article. For the best choices, the fraction of
  games won matches the chance to win that is calculated for the article
- Two small made-up games, in `ClassesTest/made_up_games`, that have all
  features of the actual game. The best choices and the chance to win
  are calculated by a separate script,
  `scripts/calculate_made_up_games.py`

<!-- markdownlint-enable MD013 -->
