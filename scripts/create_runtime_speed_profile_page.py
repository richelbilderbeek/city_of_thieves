#!/usr/bin/env python3
"""Create the 'Run-time speed profile' page, `docs/misc/runtime_speed_profile.md`.

The page shows where the game spends its time while it is played.

Adapted from Conquer Chess, at https://github.com/richelbilderbeek/conquer_chess

It reads:

- `build/profile/chapters.txt`: how long the chapters take
- `build/profile/gprof.log`: the output of `gprof`
- `build/profile/runtime_speed_profiles.csv`, if present: the history
  of the run-time speed, as on the website. Without it, the history starts anew,
  so that it only has measurements made on the same kind of computer

It writes the page and `docs/misc/runtime_speed_profiles.csv`,
which gets a new row if the run-time speed of the current commit
differs from the newest row

Usage, from the root folder:

  ./scripts/create_runtime_speed_profile.sh
"""

import csv
import hashlib
import html
import pathlib
import re
import subprocess
import sys

PROFILE_DIR = pathlib.Path('build/profile')
PAGE = pathlib.Path('docs/misc/runtime_speed_profile.md')
N_FUNCTIONS = 20
HISTORY = pathlib.Path('docs/misc/runtime_speed_profiles.csv')
PREVIOUS_HISTORY = PROFILE_DIR / 'runtime_speed_profiles.csv'
HISTORY_COLUMNS = ['Commit', 'Average chapter (ms)', 'Median chapter (ms)', 'Slowest chapter (ms)', 'Commit message']
# A commit changes the run-time speed if its average or median chapter
# differs by at least this fraction from the newest row in the history
SPEED_CHANGE = 0.1
# Functions that take less than this fraction of the time are not shown
# in the flame graph
FLAME_GRAPH_THRESHOLD = 0.005


def read_chapter_durations(text):
    """Read the average, median and slowest chapter durations, in milliseconds."""
    durations = {}
    for kind in ('Average', 'Median', 'Slowest'):
        m = re.search(rf'^{kind} chapter \(ms\): (\S+)$', text, re.M)
        if m is None:
            sys.exit(f'Cannot find the {kind.lower()} chapter duration')
        durations[kind] = float(m[1])
    return durations


def read_flat_profile(text):
    """Read the functions that take the most time from the gprof flat profile.

    Returns a list of (percentage of time, self seconds, calls, function name)
    """
    rows = []
    in_profile = False
    for line in text.split('\n'):
        if line.strip().startswith('time   seconds   seconds'):
            in_profile = True
            continue
        if in_profile:
            if not line.strip():
                break
            parts = line.split(None, 6)
            if len(parts) == 7 and parts[3].isdigit():
                rows.append((parts[0], parts[2], parts[3], parts[6]))
            elif len(parts) >= 4:
                rows.append((parts[0], parts[2], '', line.split(None, 3)[3]))
    return rows[:N_FUNCTIONS]


def create_call_graph(gprof_log):
    """Create a call graph as inline SVG, with gprof2dot and Graphviz."""
    dot = subprocess.run(
        ['gprof2dot', '--format=prof', '--node-thres=2', '--edge-thres=1', '--strip', str(gprof_log)],
        capture_output=True, text=True, check=True
    ).stdout
    svg = subprocess.run(['dot', '-Tsvg'], input=dot, capture_output=True, text=True, check=True).stdout
    svg = svg[svg.index('<svg'):]
    svg = re.sub(r'<!--.*?-->', '', svg, flags=re.S)
    svg = re.sub(r'<svg width="[^"]*" height="[^"]*"', '<svg style="max-width: 100%; height: auto; background: white;"', svg, count=1)
    return '\n'.join(line for line in svg.split('\n') if line.strip())


def read_history():
    """Read the history of the run-time speed, as a list of rows."""
    if PREVIOUS_HISTORY.exists():
        with PREVIOUS_HISTORY.open(encoding='utf-8', newline='') as file:
            reader = csv.DictReader(file)
            if reader.fieldnames == HISTORY_COLUMNS:
                return list(reader)
    return []


def is_speed_change(row, durations):
    """Determine if the durations differ enough from a row in the history."""
    for kind in ('Average', 'Median'):
        before = float(row[f'{kind} chapter (ms)'])
        if abs(durations[kind] - before) >= SPEED_CHANGE * before:
            return True
    return False


def update_history(durations):
    """Add the current commit to the history, if it changed the run-time speed."""
    rows = read_history()
    commit = subprocess.run(['git', 'rev-parse', 'HEAD'], capture_output=True, text=True, check=True).stdout.strip()
    message = subprocess.run(['git', 'log', '-1', '--format=%s'], capture_output=True, text=True, check=True).stdout.strip()
    if not rows or (rows[-1]['Commit'] != commit and is_speed_change(rows[-1], durations)):
        rows.append({
            'Commit': commit,
            'Average chapter (ms)': f'{durations["Average"]:.4f}',
            'Median chapter (ms)': f'{durations["Median"]:.4f}',
            'Slowest chapter (ms)': f'{durations["Slowest"]:.4f}',
            'Commit message': message,
        })
    with HISTORY.open('w', encoding='utf-8', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=HISTORY_COLUMNS)
        writer.writeheader()
        writer.writerows(rows)
    return rows


def simplify_name(name):
    """Remove the template arguments and parameters from a function name."""
    # The < and > of operators do not enclose template arguments
    operators = {'operator<<': 'operator\1\1', 'operator>>': 'operator\2\2',
                 'operator->': 'operator-\2'}
    text = name
    for operator, placeholder in operators.items():
        text = text.replace(operator, placeholder)
    out, depth = [], 0
    for c in text:
        if c in '<(':
            depth += 1
        elif c in '>)':
            depth = max(0, depth - 1)
        elif depth == 0:
            out.append(c)
    text = ''.join(out).replace('[abi:cxx11]', '').replace('\1', '<').replace('\2', '>')
    return re.sub(r' const$', '', text.strip()) or name


def read_call_graph(text):
    """Read the gprof call graph.

    Returns a dictionary of function index to (name, self seconds,
    children seconds, list of (child index, seconds spent in the child)),
    and the indices of the functions without a caller
    """
    graph, roots = {}, []
    body = text[text.index('index % time'):]
    body = body[:body.index('\f')] if '\f' in body else body
    for entry in body.split('-----------------------------------------------'):
        lines = [line for line in entry.split('\n') if line.strip()]
        primary = next((i for i, line in enumerate(lines) if line.startswith('[')), None)
        if primary is None:
            continue
        m = re.match(r'^\[(\d+)\]\s+\S+\s+(\S+)\s+(\S+)\s+(?:\d+(?:\+\d+)?\s+)?(.*?)\s*\[\d+\]$', lines[primary])
        if m is None:
            continue
        children = []
        for line in lines[primary + 1:]:
            c = re.match(r'^\s+(\d+\.\d+)\s+(\d+\.\d+)\s+\S+\s+.*\[(\d+)\]$', line)
            if c:
                children.append((int(c[3]), float(c[1]) + float(c[2])))
        graph[int(m[1])] = (simplify_name(m[4]), float(m[2]), float(m[3]), children)
        if '<spontaneous>' in ''.join(lines[:primary]) or primary == 0:
            roots.append(int(m[1]))
    return graph, roots


def create_flame_graph(gprof_text, width=1000, row_height=18):
    """Create a flame graph as inline SVG, from the gprof call graph.

    As gprof does, this assumes that each call to a function takes
    an equal amount of time
    """
    graph, roots = read_call_graph(gprof_text)
    roots = [r for r in roots if graph[r][1] + graph[r][2] > 0.0]
    total = sum(graph[r][1] + graph[r][2] for r in roots)
    rects = []

    def add(index, x, seconds, depth, path):
        name, self_seconds, children_seconds, children = graph[index]
        rects.append((x, seconds, depth, name))
        function_total = self_seconds + children_seconds
        for child, child_seconds in children:
            if child not in graph or child in path or function_total == 0.0:
                continue
            child_part = seconds * child_seconds / function_total
            if child_part < FLAME_GRAPH_THRESHOLD * total:
                continue
            add(child, x, child_part, depth + 1, path | {child})
            x += child_part

    x = 0.0
    for root in roots:
        seconds = graph[root][1] + graph[root][2]
        add(root, x, seconds, 0, {root})
        x += seconds
    max_depth = max(r[2] for r in rects)
    height = (max_depth + 1) * row_height
    out = [f'<svg viewBox="0 0 {width} {height}" style="max-width: 100%; height: auto; background: white;" xmlns="http://www.w3.org/2000/svg">']
    for x, seconds, depth, name in rects:
        rx, rw = width * x / total, width * seconds / total
        ry = height - (depth + 1) * row_height
        hue = int(hashlib.md5(name.encode()).hexdigest()[:2], 16) * 50 // 255
        label = f'{name} ({100.0 * seconds / total:.1f}%)'
        n_chars = int(rw / 7)
        text = label if len(label) <= n_chars else (label[:n_chars - 2] + '..' if n_chars > 3 else '')
        out.append(
            f'<g><title>{html.escape(label)}</title>'
            f'<rect x="{rx:.1f}" y="{ry}" width="{rw:.1f}" height="{row_height - 1}" fill="hsl({hue}, 85%, 60%)"/>'
            + (f'<text x="{rx + 3:.1f}" y="{ry + row_height - 5}" font-size="12" font-family="monospace">{html.escape(text)}</text>' if text else '')
            + '</g>'
        )
    out.append('</svg>')
    return '\n'.join(out)


def escape(text):
    return text.replace('|', '\\|')


def main():
    chapters_file, gprof_log = PROFILE_DIR / 'chapters.txt', PROFILE_DIR / 'gprof.log'
    for f in (chapters_file, gprof_log):
        if not f.exists():
            sys.exit(f'Cannot find {f}. Run ./scripts/create_runtime_speed_profile.sh first')
    durations = read_chapter_durations(chapters_file.read_text(encoding='utf-8'))
    gprof_text = gprof_log.read_text(encoding='utf-8')
    functions = read_flat_profile(gprof_text)
    history = update_history(durations)
    out = [
        '<!-- markdownlint-disable MD013 MD033 -->',
        '<!-- This page is created by scripts/create_runtime_speed_profile_page.py: do not edit it -->',
        '',
        '# Run-time speed profile',
        '',
        'This page shows where the game spends its time while it is played.',
        'It is created by the script that builds the website,',
        'which plays the same walkthrough, with the same dice rolls, 1000 times,',
        'without showing the text and without waiting for the player.',
        '',
        '## How long a chapter takes',
        '',
        'This is how long the game takes to read a chapter and to calculate what happens in it:',
        '',
        '| Chapter | Time (ms) |',
        '| --- | --- |',
        f'| Average | {durations["Average"]:.4f} |',
        f'| Median | {durations["Median"]:.4f} |',
        f'| Slowest | {durations["Slowest"]:.4f} |',
        '',
        '## Flame graph',
        '',
        'This flame graph shows where the time is spent:',
        'each bar is a function, with the functions it calls above it.',
        'The wider a bar, the more time is spent in that function and the functions it calls.',
        'Hover over a bar to see its full name.',
        'It is created from the call graph measured by [gprof](https://sourceware.org/binutils/docs/gprof/),',
        'which assumes that each call to a function takes an equal amount of time.',
        f'Functions that take less than {100.0 * FLAME_GRAPH_THRESHOLD}% of the time are not shown.',
        '',
        create_flame_graph(gprof_text),
        '',
        '## History',
        '',
        'This plot shows how long a chapter takes,',
        'for each commit that changed the run-time speed,',
        'from old (left) to new (right).',
        'The dashed line is the maximum time a chapter can take:',
        'the time in which the console version shows one character of text.',
        'Below that line, the player never waits for the game.',
        'The vertical axis is logarithmic, as the game is far below that line:',
        '',
        '[![How long a chapter takes per commit](runtime_speed_profiles.png)](runtime_speed_profiles.png)',
        '',
        f'A commit changed the run-time speed if its average or median chapter takes at least {100.0 * SPEED_CHANGE:.0f}% longer or shorter',
        'than at the previous commit in the history.',
        'The history is stored in [this table](runtime_speed_profiles.csv).',
        'The plot is created by',
        '[`scripts/create_runtime_speed_profile_plot.py`](https://github.com/richelbilderbeek/city_of_thieves/blob/main/scripts/create_runtime_speed_profile_plot.py).',
        '',
        '## Where the time is spent',
        '',
        f'These are the {N_FUNCTIONS} functions in which the game spends the most time,',
        'as measured by [gprof](https://sourceware.org/binutils/docs/gprof/):',
        '',
        '| % time | Self (s) | Calls | Function |',
        '| --- | --- | --- | --- |',
    ]
    for percentage, seconds, calls, name in functions:
        out.append(f'| {percentage} | {seconds} | {calls or "-"} | `{escape(simplify_name(name))}` |')
    out += [
        '',
        '## Call graph',
        '',
        'This call graph shows the functions that take at least 2% of the time,',
        'as created by [gprof2dot](https://github.com/jrfonseca/gprof2dot).',
        'Each function shows the percentage of time spent in it and in the functions it calls,',
        'the percentage of time spent in itself (in brackets) and how often it is called.',
        '',
        create_call_graph(gprof_log),
        '',
    ]
    PAGE.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print(f'Created {PAGE}')


main()
