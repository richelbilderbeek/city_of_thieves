#!/usr/bin/env python3
"""Calculate the best choices and the chance to win of the made-up games.

These small games test if the computer game can play by itself.
This calculation does not use any code of the computer game, so that an error
in the rules is detected. The games are described here in Python,
instead of read from their chapter files.

It does not calculate anything about the actual game.

Usage, from the root folder:

  ./scripts/calculate_made_up_games.py
"""

import pathlib
import sys
from collections import namedtuple
from functools import lru_cache
from itertools import product

sys.setrecursionlimit(100000)

State = namedtuple(
    "State", "condition skill luck initial_luck gold provisions arrows potion items fought")
INITIAL_CONDITION, INITIAL_SKILL, INITIAL_LUCK = 14, 4, 7
START = State(INITIAL_CONDITION, INITIAL_SKILL, INITIAL_LUCK, INITIAL_LUCK, 30, 10, 0, "health",
              frozenset({"shield", "carralifs_sword"}), frozenset())
HEADER = ("question,chapter,monster_index,monster_condition,other_monster_condition,"
          "n_rounds_until_escape,n_rounds_left_in_time,n_dice_rounds_left,condition,"
          "initial_condition,skill,initial_skill,luck,initial_luck,gold,provisions,n_arrows,potion,items,"
          "monsters_fought,choice")
DIE = range(1, 7)
TWO_DICE = [a + b for a, b in product(DIE, DIE)]


@lru_cache(None)
def chance_of_at_most(score):
    return sum(dice <= score for dice in TWO_DICE) / 36


def lucky(state):
    return chance_of_at_most(state.luck)


def total_skill(state):
    return state.skill + ("shield" in state.items) + 2 * ("carralifs_sword" in state.items)


def wound(state, points):
    return state._replace(condition=min(INITIAL_CONDITION, state.condition - points))


def tested(state):
    return state._replace(luck=state.luck - 1)


@lru_cache(None)
def attack_chances(skill, monster_skill):
    """The chances that the player wins, loses or has an equal attack strength"""
    outcomes = [skill + a - monster_skill - b for a, b in product(TWO_DICE, TWO_DICE)]
    n = len(outcomes)
    return (sum(x > 0 for x in outcomes) / n, sum(x < 0 for x in outcomes) / n,
            sum(x == 0 for x in outcomes) / n)


class Game:
    """A game, of which the methods return the chance to win.

    First, the best choice in each situation is determined.
    After that, the game is followed again when making only the best choices,
    to know in which situations the player can get."""

    def __init__(self):
        self.choices = {}
        self.rows = {}
        self.memory = {}
        self.follow_best_choices = False

    def solve(self):
        """Get the chance to win and the best choice in each situation that can occur"""
        chance = self.enter(1, START)
        self.memory = {}
        self.follow_best_choices = True
        assert abs(self.enter(1, START) - chance) < 1e-9
        return chance, self.rows

    def choose(self, question, chapter, state, options, fight=("",) * 5, dice=""):
        """The chance to win with the best choice. The first is preferred when equal.
        The options are pairs of a name and a function that returns the chance to win"""
        index, condition, other, rounds, in_time = fight
        items = sorted(state.items)
        key = (question, chapter, index, condition, other, rounds, in_time, dice,
               state.condition, INITIAL_CONDITION, state.skill, INITIAL_SKILL, state.luck,
               state.initial_luck, state.gold, state.provisions, state.arrows,
               state.potion or "none", " ".join(items), " ".join(sorted(state.fought)))
        if self.follow_best_choices:
            self.rows[key] = self.choices[key]
            return dict(options)[self.choices[key]]()
        values = [(name, get_chance()) for name, get_chance in options]
        best = max(value for _, value in values)
        self.choices[key] = next(name for name, value in values if value >= best - 1e-12)
        return best

    def enter(self, chapter, state):
        """Start a chapter: the player can rest first"""
        if state.condition <= 0:
            return 0.0
        key = (chapter, state)
        if key not in self.memory:
            self.memory[key] = self.start(chapter, state)
        return self.memory[key]

    def start(self, chapter, state):
        if chapter == 400:
            return 1.0
        if chapter in self.lost:
            return 0.0
        options = self.options(chapter, state)
        is_hurt = state.condition < INITIAL_CONDITION
        rests = []
        if state.provisions > 0 and is_hurt:
            rests.append(("eat", lambda: self.enter(chapter, wound(
                state._replace(provisions=state.provisions - 1), -4))))
        if state.potion == "health" and is_hurt:
            rests.append(("drink", lambda: self.enter(chapter, state._replace(
                potion=None, condition=INITIAL_CONDITION))))
        if options is None:
            def go_on():
                return getattr(self, f"chapter_{chapter}")(state)
            if not rests:
                return go_on()
            options = [("go_on", go_on)]
        return self.choose("chapter", chapter, state, options + rests)

    def options(self, chapter, state):
        return None

    # Fights

    # What the story adds to the attack strength of the player, per chapter
    attack_strength_changes = {}

    def get_attack(self, chapter, state):
        """The attack strength of the player, without the dice"""
        return total_skill(state) + self.attack_strength_changes.get(chapter, 0)

    def hit_monster(self, chapter, state, monster_condition, fight, after):
        """The player hits a monster"""
        def normal():
            return after(state, monster_condition - 2)

        def with_luck():
            chance = lucky(state)
            return (chance * after(tested(state), monster_condition - 4)
                    + (1 - chance) * after(tested(state), monster_condition - 1))
        if monster_condition <= 2:
            return normal()
        return self.choose("use_luck_after_hit", chapter, state,
                           [("no", normal), ("yes", with_luck)], fight)

    def be_hit(self, chapter, state, damage, fight, after):
        """The player is hit by a monster"""
        half = damage // 2

        def normal():
            return after(wound(state, damage))

        def with_luck():
            chance = lucky(state)
            return (chance * after(wound(tested(state), damage - half))
                    + (1 - chance) * after(wound(tested(state), damage + half)))
        if state.condition <= damage - half:
            return normal()
        return self.choose("use_luck_after_being_hit", chapter, state,
                           [("no", normal), ("yes", with_luck)], fight)

    def end_round(self, chapter, state, escape_to, fight, stay):
        """The player may escape"""
        if escape_to is None or fight[3] != 0 or state.condition <= 1:
            return stay()

        def with_luck():
            chance = lucky(state)
            return (chance * self.enter(escape_to, wound(tested(state), 1))
                    + (1 - chance) * self.enter(escape_to, wound(tested(state), 3)))

        def leave():
            return self.choose("use_luck_when_escaping", chapter, state, [
                ("no", lambda: self.enter(escape_to, wound(state, 2))),
                ("yes", with_luck)], fight)
        return self.choose("escape", chapter, state, [("no", stay), ("yes", leave)], fight)

    def fight_one(self, chapter, state, index, monster, condition, until, escape, win,
                  in_time="", win_too_late=None):
        """A fight, from the start of a round. 'until' is the number of rounds
        until the player can escape, at the end of this round.
        'in_time' is the number of rounds, including this one, to win in time"""
        key = ("one", chapter, state, index, condition, until, in_time)
        if key in self.memory:
            return self.memory[key]
        _, monster_skill, damage, has_fire = monster
        rounds = until if escape is not None else ""

        def next_round(after, monster_left, value):
            """The value of the next round, where 'value' is that of this round"""
            left = max(0, until - 1)
            next_in_time = "" if in_time == "" else max(0, in_time - 1)
            if (after, monster_left, left, next_in_time) == (state, condition, until, in_time):
                return value
            return self.fight_one(chapter, after, index, monster, monster_left, left, escape, win,
                                  next_in_time, win_too_late)

        def after_round(after, monster_left, value):
            if after.condition <= 0:
                return 0.0
            if monster_left <= 0:
                return win_too_late(after) if in_time == 0 else win(after)

            def end(now):
                if now.condition <= 0:
                    return 0.0
                return self.end_round(chapter, now, escape, (index, monster_left, "", rounds, in_time),
                                      lambda: next_round(now, monster_left, value))
            if has_fire:
                return 0.5 * end(after) + 0.5 * end(wound(after, 2))
            return end(after)

        hits, is_hit, equal = attack_chances(self.get_attack(chapter, state), monster_skill)
        fight = (index, condition, "", rounds, in_time)
        value = 0.0
        for _ in range(10000):
            new = (hits * self.hit_monster(chapter, state, condition, fight,
                                           lambda s, m: after_round(s, m, value))
                   + is_hit * self.be_hit(chapter, state, damage, fight,
                                          lambda s: after_round(s, condition, value))
                   + equal * after_round(state, condition, value))
            if abs(new - value) < 1e-15:
                break
            value = new
        self.memory[key] = value
        return value

    def fight_two(self, chapter, state, monsters, condition, until, escape, win):
        """Fight two monsters at once: only the first can be wounded"""
        key = ("two", chapter, state, condition, until)
        if key in self.memory:
            return self.memory[key]
        first, second = monsters

        def next_round(after, left, value):
            if left <= 0:
                return self.fight_one(chapter, after, 1, second[1:], second[0],
                                      max(0, self.escape_after - 1), escape, win)
            next_until = max(0, until - 1)
            if (after, left, next_until) == (state, condition, until):
                return value
            return self.fight_two(chapter, after, monsters, left, next_until, escape, win)

        def second_attacks(now, left, value):
            if now.condition <= 0:
                return 0.0
            shown = max(0, left)

            def end(after):
                if after.condition <= 0:
                    return 0.0
                return self.end_round(chapter, after, escape, (0, shown, second[0], until, ""),
                                      lambda: next_round(after, left, value))
            _, is_hit, _ = attack_chances(self.get_attack(chapter, now), second[2])
            return (is_hit * self.be_hit(chapter, now, second[3], (1, second[0], shown, until, ""), end)
                    + (1 - is_hit) * end(now))

        hits, is_hit, equal = attack_chances(self.get_attack(chapter, state), first[2])
        fight = (0, condition, second[0], until, "")
        value = 0.0
        for _ in range(10000):
            new = (hits * self.hit_monster(chapter, state, condition, fight,
                                           lambda s, m: second_attacks(s, m, value))
                   + is_hit * self.be_hit(chapter, state, first[3], fight,
                                          lambda s: second_attacks(s, condition, value))
                   + equal * second_attacks(state, condition, value))
            if abs(new - value) < 1e-15:
                break
            value = new
        self.memory[key] = value
        return value


class Fights(Game):
    lost = ()
    escape_after = 2
    attack_strength_changes = {2: -2}

    def options(self, chapter, state):
        if chapter != 3:
            return None
        if "ape" in state.fought:
            return [("4", lambda: self.enter(4, state))]
        return [("5", lambda: self.enter(5, state))]

    def chapter_1(self, state):
        state = state._replace(provisions=state.provisions - 8)
        return sum(self.enter(2, wound(state._replace(arrows=n), 3 * n)) for n in DIE) / 6

    def chapter_2(self, state):
        monsters = [("rat", 3, 2), ("snake", 4, 3), ("wolf", 5, 3),
                    ("boar", 5, 4), ("ape", 6, 3), ("troll", 7, 4)]

        def fight(index, name, skill, condition):
            def win(after):
                # Only the ape matters in the rest of the story
                return self.enter(3, after._replace(fought=frozenset({name} & {"ape"})))
            return self.fight_one(2, state, index, (name, skill, 2, False), condition, 0, None, win)
        return sum(fight(i, *monster) for i, monster in enumerate(monsters)) / 6

    def chapter_4(self, state):
        return self.enter(5, wound(state._replace(arrows=0), -2 * state.arrows))

    def chapter_5(self, state):
        # The condition, name, skill and damage of each monster
        monsters = ((5, "first_dog", 5, 2, False), (4, "second_dog", 6, 4, False))
        return self.fight_two(5, state, monsters, 5, 1, 6, lambda s: self.enter(7, s))

    def chapter_6(self, state):
        chance = lucky(state)
        return (chance * self.enter(7, tested(state))
                + (1 - chance) * self.enter(7, wound(tested(state), 2)))

    def chapter_7(self, state):
        return self.fight_one(7, state, 0, ("dragon", 6, 2, True), 6, 0, None,
                              lambda s: self.enter(400, s), 5, lambda s: self.enter(8, s))

    def chapter_8(self, state):
        return self.enter(400, wound(state, 4))


class ShopsAndGames(Game):
    lost = (10,)

    def options(self, chapter, state):
        if chapter != 8:
            return None
        options = [("10", lambda: 0.0)]
        if state.gold >= 34:
            options.append(("400", lambda: 1.0))
        given = [item for item in ("lantern", "shield") if item in state.items]
        for item in given:
            name = "9" if len(given) == 1 else f"9 {item}"
            options.append((name, lambda item=item: self.enter(
                9, state._replace(items=state.items - {item}))))
        return options

    def chapter_1(self, state):
        prices = {"lantern": 3, "mirror": 5}
        for_sale = [i for i in prices if i not in state.items and prices[i] <= state.gold]
        if not for_sale:
            return self.enter(2, state)
        return self.choose("shop", 1, state, [("leave", lambda: self.enter(2, state))] + [
            (i, lambda i=i: self.chapter_1(state._replace(
                items=state.items | {i}, gold=state.gold - prices[i]))) for i in for_sale])

    def chapter_2(self, state):
        lose = self.enter(3, state._replace(gold=max(0, state.gold - 5)))
        win = self.enter(3, state._replace(gold=state.gold + 5))
        return 6 / 11 * lose + 5 / 11 * win

    @lru_cache(None)
    def dice_chances(self):
        ways = {total: TWO_DICE.count(total) / 36 for total in set(TWO_DICE)}
        win = sum(p * sum(q for d, q in ways.items() if d < y) ** 3 for y, p in ways.items())
        no_loss = sum(p * sum(q for d, q in ways.items() if d <= y) ** 3 for y, p in ways.items())
        return win, 1 - no_loss

    def chapter_3(self, state, rounds_left=4):
        def stop():
            return self.enter(4, state)

        def play():
            win, lose = self.dice_chances()
            return sum(
                p * self.chapter_3(state._replace(gold=state.gold + change), rounds_left - 1)
                for p, change in ((win, 6), (lose, -2), (1 - win - lose, 0)))
        if state.gold < 2 or rounds_left == 0:
            return stop()
        return self.choose("dice_game", 3, state, [("no", stop), ("yes", play)], dice=rounds_left)

    def chapter_4(self, state):
        return 5 / 6 * self.enter(5, state._replace(items=state.items | {"garlic"}))

    @staticmethod
    def lose_item(state, item):
        if item == "potion":
            return state._replace(potion=None)
        return state._replace(items=state.items - {item})

    def lose_random_item(self, state, then):
        items = sorted(state.items) + (["potion"] if state.potion else [])
        if not items:
            return then(state)
        return sum(then(self.lose_item(state, item)) for item in items) / len(items)

    def chapter_5(self, state):
        lose_gold = self.enter(6, state._replace(gold=max(0, state.gold - 1)))
        if not state.items and not state.potion:
            return lose_gold
        return 0.5 * lose_gold + 0.5 * self.lose_random_item(state, lambda s: self.enter(6, s))

    def chapter_6(self, state):
        return self.lose_random_item(wound(state, 5), lambda s: self.lose_random_item(
            s, lambda s2: self.enter(7, s2)))

    def chapter_7(self, state):
        prices = {"mirror": 8, "garlic": 2}
        for_sale = [item for item in prices if item in state.items]
        if not for_sale:
            return self.enter(8, state)
        return self.choose("pawn_shop", 7, state, [("leave", lambda: self.enter(8, state))] + [
            (i, lambda i=i: self.chapter_7(state._replace(
                items=state.items - {i}, gold=state.gold + prices[i]))) for i in for_sale])

    def chapter_9(self, state):
        return chance_of_at_most(total_skill(state))


def main():
    for name, game in (("fights", Fights()), ("shops_and_games", ShopsAndGames())):
        folder = pathlib.Path("ClassesTest/made_up_games") / name
        chance, choices = game.solve()
        rows = [",".join(map(str, key + (choice,))) for key, choice in choices.items()]
        (folder / "strategy.csv").write_text("\n".join([HEADER] + sorted(rows)) + "\n")
        (folder / "chance_to_win.txt").write_text(f"{chance:.12f}\n")
        print(f"{name}: {chance:.6f}, {len(rows)} situations")


if __name__ == "__main__":
    main()
