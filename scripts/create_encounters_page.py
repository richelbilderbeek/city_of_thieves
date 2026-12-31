#!/usr/bin/env python3
"""Create the page with all encounters, `docs/misc/encounters.md`.

It reads the monsters from the text files of the chapters, in `Files`.

Usage, from the root folder:

  ./scripts/create_encounters_page.py
"""

import pathlib
import re

FILES_URL = 'https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files'

INTRO = '''# Encounters

!!! warning "Spoilers"

    This page shows which monsters you can meet, and where.

These are all chapters in which you fight, with the monsters in them:

- Skill: is added to the two dice that the monster rolls in each round.
  The higher, the more often it wounds you
- Condition: how much a monster can take.
  Each wound you give costs it 2 condition
- Damage: how much condition you lose when the monster wounds you

Monsters in the same chapter are fought one by one, except when noted.

<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

| Chapter | Monster | Skill | Condition | Damage | Notes |
| --- | --- | --- | --- | --- | --- |
'''

OUTRO = '''
<!-- markdownlint-enable MD013 -->

This page is created by
[a script](https://github.com/richelbilderbeek/city_of_thieves/blob/main/scripts/create_encounters_page.py)
from the text files of the chapters.
'''


def link(chapter):
    """Link to the text file of a chapter."""
    return f'[{chapter}]({FILES_URL}/{chapter}.txt)'


def get_fight_notes(text):
    """Describe the special rules of the whole fight."""
    notes = []
    if re.search(r'^fight_both\b', text, re.M):
        notes.append('These are fought at the same time')
    if match := re.search(r'^escape (\d+) (\d+)', text, re.M):
        when = f'after {match[1]} rounds' if int(match[1]) else 'at any time'
        notes.append(f'You can escape {when}, to chapter {link(match[2])}')
    if match := re.search(r'^max_rounds (\d+) (\d+)', text, re.M):
        notes.append(f'Win within {match[1]} rounds, or continue at chapter {link(match[2])}')
    if match := re.search(r'^attack_strength -(\d+)', text, re.M):
        notes.append(f'You have {match[1]} less attack strength')
    return notes


def main():
    """Create the page."""
    rows = []
    for path in sorted(pathlib.Path('Files').glob('[0-9]*.txt'), key=lambda p: int(p.stem)):
        text = path.read_text(encoding='utf-8')
        monsters = re.findall(r'^ *[Mm]onster (\S+) (\d+) (\d+) (\d+)(\+fire)?', text, re.M)
        is_random = re.search(r'^random_monsters', text, re.M)
        for i, (name, skill, condition, damage, fire) in enumerate(monsters):
            notes = get_fight_notes(text) if i == 0 else []
            if is_random:
                notes.append(f'You meet only one of these: this one when rolling a {i + 1}')
            if fire:
                notes.append('Breathes fire: 2 extra damage per round, with a chance of one half')
            name = name.replace('_', ' ')
            rows.append(
                f'| {link(path.stem)} | {name[0].upper()}{name[1:]} | {skill} | {condition} '
                f'| {damage} | {". ".join(notes) or "-"} |\n'
            )
    pathlib.Path('docs/misc/encounters.md').write_text(
        INTRO + ''.join(rows) + OUTRO, encoding='utf-8'
    )


if __name__ == '__main__':
    main()
