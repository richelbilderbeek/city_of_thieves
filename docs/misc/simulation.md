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
- Strategy: `question,chapter,monster_index,monster_condition,n_rounds_until_escape,condition,initial_condition,skill,initial_skill,luck,initial_luck,gold,provisions,potion,items,choice`
- Results: `condition,skill,luck,potion,n_games,n_games_won`

Column                 |Description
-----------------------|--------------------------------------------------------------
`question`             |The kind of choice, see below
`monster_index`        |The index of the monster that is fought, starting at 0. Empty when not in a fight
`monster_condition`    |The condition of that monster, before the choice has an effect. Empty when not in a fight
`n_rounds_until_escape`|The number of rounds until the player can escape, 0 if this is possible now. Empty when not in a fight or if the player cannot escape
`condition`            |The condition of the player, before the choice has an effect
`skill`, `luck`        |The base values, i.e. without that of the equipment
`potion`               |`health`, `skill`, `luck` or `none`
`items`                |The names of all items and events, except for the potion, separated by spaces, in any order
`seed`                 |The seed of the random number generator, which is set once per character

Question                  |Asked when                        |Choices
--------------------------|----------------------------------|--------------------------------------------
`chapter`                 |At the start of a chapter         |`eat`, `drink`, `go_on` (if there are no options) or the chapter number of an option
`use_luck_after_hit`      |The player has hit a monster      |`yes`, `no`
`use_luck_after_being_hit`|The player is hit by a monster    |`yes`, `no`
`escape`                  |A round has ended                 |`yes`, `no`
`use_luck_when_escaping`  |The player is wounded when fleeing|`yes`, `no`

A question is only asked if it has a use:

- `chapter`, in a chapter without options: when eating restores condition
  or when drinking the potion restores or increases anything
- `use_luck_after_hit`: when the monster survives a normal hit
- `use_luck_after_being_hit`: when the player survives when lucky
- `escape`: when the story allows it and the player has more than 2 condition

## Features that cannot be simulated yet

The simulation stops with an error if a chapter has one of these features:

- Shops, the pawn shop and the dice game
- Fighting two monsters at once
- Random monsters and random changes

It also stops with an error if two options that can be picked
go to the same chapter, as the choice is then unclear.

The monsters that have been fought and the number of arrows
are not in the strategy file.

<!-- markdownlint-enable MD013 -->
