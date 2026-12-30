<!-- markdownlint-disable MD013 MD033 -->
<!-- This page is created by scripts/create_runtime_speed_profile_page.py: do not edit it -->

# Run-time speed profile

This page shows where the game spends its time while it is played.
It is created by the script that builds the website,
which plays the same walkthrough, with the same dice rolls, 1000 times,
without showing the text and without waiting for the player.

## How long a chapter takes

This is how long the game takes to read a chapter and to calculate what happens in it:

| Chapter | Time (ms) |
| --- | --- |
| Average | 0.0125 |
| Median | 0.0100 |
| Slowest | 0.0644 |

## Flame graph

This flame graph shows where the time is spent:
each bar is a function, with the functions it calls above it.
The wider a bar, the more time is spent in that function and the functions it calls.
Hover over a bar to see its full name.
It is created from the call graph measured by [gprof](https://sourceware.org/binutils/docs/gprof/),
which assumes that each call to a function takes an equal amount of time.
Functions that take less than 0.5% of the time are not shown.

<svg viewBox="0 0 1000 216" style="max-width: 100%; height: auto; background: white;" xmlns="http://www.w3.org/2000/svg">
<g><title>main (53.4%)</title><rect x="0.0" y="198" width="533.8" height="17" fill="hsl(49, 85%, 60%)"/><text x="3.0" y="211" font-size="12" font-family="monospace">main (53.4%)</text></g>
<g><title>MeasureChapterDurations (53.4%)</title><rect x="0.0" y="180" width="533.8" height="17" fill="hsl(43, 85%, 60%)"/><text x="3.0" y="193" font-size="12" font-family="monospace">MeasureChapterDurations (53.4%)</text></g>
<g><title>Game::DoChapter (53.4%)</title><rect x="0.0" y="162" width="533.8" height="17" fill="hsl(42, 85%, 60%)"/><text x="3.0" y="175" font-size="12" font-family="monospace">Game::DoChapter (53.4%)</text></g>
<g><title>Chapter::Chapter (36.1%)</title><rect x="0.0" y="144" width="360.9" height="17" fill="hsl(4, 85%, 60%)"/><text x="3.0" y="157" font-size="12" font-family="monospace">Chapter::Chapter (36.1%)</text></g>
<g><title>Chapter::Chapter (25.6%)</title><rect x="0.0" y="126" width="255.6" height="17" fill="hsl(4, 85%, 60%)"/><text x="3.0" y="139" font-size="12" font-family="monospace">Chapter::Chapter (25.6%)</text></g>
<g><title>Chapter::ParseOption (14.3%)</title><rect x="0.0" y="108" width="142.9" height="17" fill="hsl(30, 85%, 60%)"/><text x="3.0" y="121" font-size="12" font-family="monospace">Chapter::ParseOpti..</text></g>
<g><title>Helper::ReadText (7.5%)</title><rect x="0.0" y="90" width="75.2" height="17" fill="hsl(23, 85%, 60%)"/><text x="3.0" y="103" font-size="12" font-family="monospace">Helper::..</text></g>
<g><title>void std::shuffle (2.3%)</title><rect x="75.2" y="90" width="22.6" height="17" fill="hsl(14, 85%, 60%)"/></g>
<g><title>unsigned long std::uniform_int_distribution::operator (2.3%)</title><rect x="75.2" y="72" width="22.6" height="17" fill="hsl(40, 85%, 60%)"/></g>
<g><title>std::mersenne_twister_engine::operator (2.3%)</title><rect x="75.2" y="54" width="22.6" height="17" fill="hsl(8, 85%, 60%)"/></g>
<g><title>std::mersenne_twister_engine::_M_gen_rand (2.3%)</title><rect x="75.2" y="36" width="22.6" height="17" fill="hsl(24, 85%, 60%)"/></g>
<g><title>OptionsChapter::AddOption (1.5%)</title><rect x="97.7" y="90" width="15.0" height="17" fill="hsl(8, 85%, 60%)"/></g>
<g><title>void std::vector::_M_realloc_insert (1.5%)</title><rect x="97.7" y="72" width="15.0" height="17" fill="hsl(41, 85%, 60%)"/></g>
<g><title>Option::Option (1.5%)</title><rect x="97.7" y="54" width="15.0" height="17" fill="hsl(10, 85%, 60%)"/></g>
<g><title>ParseCondition (1.5%)</title><rect x="112.8" y="90" width="15.0" height="17" fill="hsl(36, 85%, 60%)"/></g>
<g><title>IsItem (0.8%)</title><rect x="112.8" y="72" width="7.5" height="17" fill="hsl(6, 85%, 60%)"/></g>
<g><title>ToItem (0.8%)</title><rect x="120.3" y="72" width="7.5" height="17" fill="hsl(35, 85%, 60%)"/></g>
<g><title>CreateItemBimap (0.5%)</title><rect x="120.3" y="54" width="5.0" height="17" fill="hsl(17, 85%, 60%)"/></g>
<g><title>void std::__cxx11::basic_string::_M_construct (0.5%)</title><rect x="120.3" y="36" width="5.0" height="17" fill="hsl(46, 85%, 60%)"/></g>
<g><title>::ReadConsequenceWithGoto (0.8%)</title><rect x="127.8" y="90" width="7.5" height="17" fill="hsl(0, 85%, 60%)"/></g>
<g><title>::ReadGoto (0.8%)</title><rect x="127.8" y="72" width="7.5" height="17" fill="hsl(20, 85%, 60%)"/></g>
<g><title>OptionsChapter::OptionsChapter (4.5%)</title><rect x="142.9" y="108" width="45.1" height="17" fill="hsl(0, 85%, 60%)"/><text x="145.9" y="121" font-size="12" font-family="monospace">Opti..</text></g>
<g><title>Helper::ReadText (4.5%)</title><rect x="188.0" y="108" width="45.1" height="17" fill="hsl(23, 85%, 60%)"/><text x="191.0" y="121" font-size="12" font-family="monospace">Help..</text></g>
<g><title>ReadChapterType (1.5%)</title><rect x="233.1" y="108" width="15.0" height="17" fill="hsl(47, 85%, 60%)"/></g>
<g><title>ToChapterType (1.5%)</title><rect x="233.1" y="90" width="15.0" height="17" fill="hsl(18, 85%, 60%)"/></g>
<g><title>CreateChapterTypeBimap (1.5%)</title><rect x="233.1" y="72" width="15.0" height="17" fill="hsl(12, 85%, 60%)"/></g>
<g><title>void std::__cxx11::basic_string::_M_construct (0.8%)</title><rect x="233.1" y="54" width="7.5" height="17" fill="hsl(46, 85%, 60%)"/></g>
<g><title>Chapter::ParseChange (0.8%)</title><rect x="248.1" y="108" width="7.5" height="17" fill="hsl(40, 85%, 60%)"/></g>
<g><title>ParseConsequence (0.8%)</title><rect x="248.1" y="90" width="7.5" height="17" fill="hsl(35, 85%, 60%)"/></g>
<g><title>ToItem (0.8%)</title><rect x="248.1" y="72" width="7.5" height="17" fill="hsl(35, 85%, 60%)"/></g>
<g><title>CreateItemBimap (0.5%)</title><rect x="248.1" y="54" width="5.0" height="17" fill="hsl(17, 85%, 60%)"/></g>
<g><title>void std::__cxx11::basic_string::_M_construct (0.5%)</title><rect x="248.1" y="36" width="5.0" height="17" fill="hsl(46, 85%, 60%)"/></g>
<g><title>GetFile (10.5%)</title><rect x="255.6" y="126" width="105.3" height="17" fill="hsl(31, 85%, 60%)"/><text x="258.6" y="139" font-size="12" font-family="monospace">GetFile (10.5%)</text></g>
<g><title>bool std::operator== (9.8%)</title><rect x="255.6" y="108" width="97.7" height="17" fill="hsl(37, 85%, 60%)"/><text x="258.6" y="121" font-size="12" font-family="monospace">bool std::o..</text></g>
<g><title>Game::DoChapter (17.3%)</title><rect x="360.9" y="144" width="172.9" height="17" fill="hsl(42, 85%, 60%)"/><text x="363.9" y="157" font-size="12" font-family="monospace">Game::DoChapter (17.3%)</text></g>
<g><title>Chapter::Do (17.3%)</title><rect x="360.9" y="126" width="172.9" height="17" fill="hsl(45, 85%, 60%)"/><text x="363.9" y="139" font-size="12" font-family="monospace">Chapter::Do (17.3%)</text></g>
<g><title>FightingChapter::Do (6.8%)</title><rect x="360.9" y="108" width="67.7" height="17" fill="hsl(35, 85%, 60%)"/><text x="363.9" y="121" font-size="12" font-family="monospace">Fightin..</text></g>
<g><title>FightingChapter::DoFight (6.8%)</title><rect x="360.9" y="90" width="67.7" height="17" fill="hsl(28, 85%, 60%)"/><text x="363.9" y="103" font-size="12" font-family="monospace">Fightin..</text></g>
<g><title>FightingChapter::DoFight (6.8%)</title><rect x="360.9" y="72" width="67.7" height="17" fill="hsl(28, 85%, 60%)"/><text x="363.9" y="85" font-size="12" font-family="monospace">Fightin..</text></g>
<g><title>Character::CalcAttackStrength (3.8%)</title><rect x="360.9" y="54" width="37.6" height="17" fill="hsl(8, 85%, 60%)"/><text x="363.9" y="67" font-size="12" font-family="monospace">Cha..</text></g>
<g><title>int std::uniform_int_distribution::operator (1.5%)</title><rect x="360.9" y="36" width="15.0" height="17" fill="hsl(25, 85%, 60%)"/></g>
<g><title>std::mersenne_twister_engine::operator (1.5%)</title><rect x="360.9" y="18" width="15.0" height="17" fill="hsl(8, 85%, 60%)"/></g>
<g><title>std::mersenne_twister_engine::_M_gen_rand (1.5%)</title><rect x="360.9" y="0" width="15.0" height="17" fill="hsl(24, 85%, 60%)"/></g>
<g><title>Character::GetSkill (0.8%)</title><rect x="375.9" y="36" width="7.5" height="17" fill="hsl(38, 85%, 60%)"/></g>
<g><title>Monster::CalcAttackStrength (1.5%)</title><rect x="398.5" y="54" width="15.0" height="17" fill="hsl(17, 85%, 60%)"/></g>
<g><title>int std::uniform_int_distribution::operator (1.5%)</title><rect x="398.5" y="36" width="15.0" height="17" fill="hsl(25, 85%, 60%)"/></g>
<g><title>std::mersenne_twister_engine::operator (1.5%)</title><rect x="398.5" y="18" width="15.0" height="17" fill="hsl(8, 85%, 60%)"/></g>
<g><title>std::mersenne_twister_engine::_M_gen_rand (1.5%)</title><rect x="398.5" y="0" width="15.0" height="17" fill="hsl(24, 85%, 60%)"/></g>
<g><title>Character::GetSkill (0.8%)</title><rect x="413.5" y="54" width="7.5" height="17" fill="hsl(38, 85%, 60%)"/></g>
<g><title>Chapter::AddRestOptions (2.3%)</title><rect x="428.6" y="108" width="22.6" height="17" fill="hsl(31, 85%, 60%)"/></g>
<g><title>Character::HasPotion (1.1%)</title><rect x="428.6" y="90" width="11.3" height="17" fill="hsl(38, 85%, 60%)"/></g>
<g><title>Option&amp; std::vector::emplace_back (1.1%)</title><rect x="439.8" y="90" width="11.3" height="17" fill="hsl(27, 85%, 60%)"/></g>
<g><title>void std::vector::_M_realloc_insert (0.6%)</title><rect x="439.8" y="72" width="5.6" height="17" fill="hsl(41, 85%, 60%)"/></g>
<g><title>Chapter::Rest (1.5%)</title><rect x="451.1" y="108" width="15.0" height="17" fill="hsl(16, 85%, 60%)"/></g>
<g><title>Chapter::AddRestOptions (0.8%)</title><rect x="451.1" y="90" width="7.5" height="17" fill="hsl(31, 85%, 60%)"/></g>
<g><title>Walkthrough::RequestOption (0.8%)</title><rect x="458.6" y="90" width="7.5" height="17" fill="hsl(29, 85%, 60%)"/></g>
<g><title>Walkthrough::RequestOption (1.5%)</title><rect x="466.2" y="108" width="15.0" height="17" fill="hsl(29, 85%, 60%)"/></g>
<g><title>Option::Option (0.5%)</title><rect x="466.2" y="90" width="5.0" height="17" fill="hsl(10, 85%, 60%)"/></g>
<g><title>OptionsChapter::GetValidOptions (1.5%)</title><rect x="481.2" y="108" width="15.0" height="17" fill="hsl(30, 85%, 60%)"/></g>
<g><title>void std::vector::_M_realloc_insert (1.5%)</title><rect x="481.2" y="90" width="15.0" height="17" fill="hsl(41, 85%, 60%)"/></g>
<g><title>Option::Option (1.5%)</title><rect x="481.2" y="72" width="15.0" height="17" fill="hsl(10, 85%, 60%)"/></g>
<g><title>PawnShopChapter::Do (1.5%)</title><rect x="496.2" y="108" width="15.0" height="17" fill="hsl(12, 85%, 60%)"/></g>
<g><title>Consequence::Apply (0.8%)</title><rect x="511.3" y="108" width="7.5" height="17" fill="hsl(9, 85%, 60%)"/></g>
<g><title>Chapter::DoRestOption (0.8%)</title><rect x="518.8" y="108" width="7.5" height="17" fill="hsl(35, 85%, 60%)"/></g>
<g><title>ShopChapter::Do (0.8%)</title><rect x="526.3" y="108" width="7.5" height="17" fill="hsl(48, 85%, 60%)"/></g>
<g><title>std::basic_istream&amp; std::operator&gt;&gt; (16.5%)</title><rect x="533.8" y="198" width="165.4" height="17" fill="hsl(43, 85%, 60%)"/><text x="536.8" y="211" font-size="12" font-family="monospace">std::basic_istream&amp; s..</text></g>
<g><title>std::istream::sentry::sentry (15.8%)</title><rect x="699.2" y="198" width="157.9" height="17" fill="hsl(18, 85%, 60%)"/><text x="702.2" y="211" font-size="12" font-family="monospace">std::istream::sentry..</text></g>
<g><title>operator new (2.3%)</title><rect x="857.1" y="198" width="22.6" height="17" fill="hsl(20, 85%, 60%)"/></g>
<g><title>std::__cxx11::basic_stringbuf::overflow (1.5%)</title><rect x="879.7" y="198" width="15.0" height="17" fill="hsl(48, 85%, 60%)"/></g>
<g><title>std::basic_istream&amp; std::operator&gt;&gt; (1.5%)</title><rect x="894.7" y="198" width="15.0" height="17" fill="hsl(43, 85%, 60%)"/></g>
<g><title>_init (1.5%)</title><rect x="909.8" y="198" width="15.0" height="17" fill="hsl(10, 85%, 60%)"/></g>
<g><title>std::ostreambuf_iterator std::num_put::_M_insert_int (0.8%)</title><rect x="924.8" y="198" width="7.5" height="17" fill="hsl(16, 85%, 60%)"/></g>
<g><title>std::istream::operator&gt;&gt; (0.8%)</title><rect x="932.3" y="198" width="7.5" height="17" fill="hsl(22, 85%, 60%)"/></g>
<g><title>std::ostream::sentry::sentry (0.8%)</title><rect x="939.8" y="198" width="7.5" height="17" fill="hsl(42, 85%, 60%)"/></g>
<g><title>std::__numpunct_cache::_M_cache (0.8%)</title><rect x="947.4" y="198" width="7.5" height="17" fill="hsl(21, 85%, 60%)"/></g>
<g><title>std::locale::_S_initialize (0.8%)</title><rect x="954.9" y="198" width="7.5" height="17" fill="hsl(7, 85%, 60%)"/></g>
<g><title>std::__cxx11::basic_string::reserve (0.8%)</title><rect x="962.4" y="198" width="7.5" height="17" fill="hsl(36, 85%, 60%)"/></g>
<g><title>std::__cxx11::basic_string::_M_create (0.8%)</title><rect x="969.9" y="198" width="7.5" height="17" fill="hsl(0, 85%, 60%)"/></g>
<g><title>std::__cxx11::basic_string::_M_mutate (0.8%)</title><rect x="977.4" y="198" width="7.5" height="17" fill="hsl(18, 85%, 60%)"/></g>
<g><title>std::basic_ostream&amp; std::__ostream_insert (0.8%)</title><rect x="985.0" y="198" width="7.5" height="17" fill="hsl(45, 85%, 60%)"/></g>
<g><title>operator delete (0.8%)</title><rect x="992.5" y="198" width="7.5" height="17" fill="hsl(24, 85%, 60%)"/></g>
</svg>

## History

This plot shows how long a chapter takes,
for each commit that changed the run-time speed,
from old (left) to new (right).
The dashed line is the maximum time a chapter can take:
the time in which the console version shows one character of text.
Below that line, the player never waits for the game.
The vertical axis is logarithmic, as the game is far below that line:

[![How long a chapter takes per commit](runtime_speed_profiles.png)](runtime_speed_profiles.png)

A commit changed the run-time speed if its average or median chapter takes at least 10% longer or shorter
than at the previous commit in the history.
The history is stored in [this table](runtime_speed_profiles.csv).
The plot is created by
[`scripts/create_runtime_speed_profile_plot.py`](https://github.com/richelbilderbeek/city_of_thieves/blob/main/scripts/create_runtime_speed_profile_plot.py).

## Where the time is spent

These are the 20 functions in which the game spends the most time,
as measured by [gprof](https://sourceware.org/binutils/docs/gprof/):

| % time | Self (s) | Calls | Function |
| --- | --- | --- | --- |
| 16.54 | 0.22 | - | `std::basic_istream& std::operator>>` |
| 15.79 | 0.21 | - | `std::istream::sentry::sentry` |
| 12.03 | 0.16 | 317000 | `Helper::ReadText` |
| 9.77 | 0.13 | 21685001 | `bool std::operator==` |
| 4.51 | 0.06 | 116000 | `OptionsChapter::OptionsChapter` |
| 4.51 | 0.06 | 84000 | `std::mersenne_twister_engine::_M_gen_rand` |
| 3.76 | 0.05 | 11965012 | `void std::__cxx11::basic_string::_M_construct` |
| 3.76 | 0.05 | 496000 | `Option::Option` |
| 2.26 | 0.03 | - | `operator new` |
| 1.50 | 0.02 | 121000 | `Walkthrough::RequestOption` |
| 1.50 | 0.02 | 115000 | `Character::HasPotion` |
| 1.50 | 0.02 | 76000 | `Character::GetSkill` |
| 1.50 | 0.02 | 37000 | `Character::CalcAttackStrength` |
| 1.50 | 0.02 | 10000 | `FightingChapter::DoFight` |
| 1.50 | 0.02 | - | `std::__cxx11::basic_stringbuf::overflow` |
| 1.50 | 0.02 | - | `std::basic_istream& std::operator>>` |
| 1.50 | 0.02 | - | `_init` |
| 0.75 | 0.01 | 345000 | `Option& std::vector::emplace_back` |
| 0.75 | 0.01 | 223000 | `void std::vector::_M_realloc_insert` |
| 0.75 | 0.01 | 200000 | `Consequence::Apply` |

## Call graph

This call graph shows the functions that take at least 2% of the time,
as created by [gprof2dot](https://github.com/jrfonseca/gprof2dot).
Each function shows the percentage of time spent in it and in the functions it calls,
the percentage of time spent in itself (in brackets) and how often it is called.

<svg style="max-width: 100%; height: auto; background: white;"
 viewBox="0.00 0.00 1127.00 1072.00" xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink">
<g id="graph0" class="graph" transform="scale(1 1) rotate(0) translate(4 1068)">
<title>%3</title>
<g id="a_graph0"><a xlink:title=" ">
<polygon fill="white" stroke="transparent" points="-4,4 -4,-1068 1123,-1068 1123,4 -4,4"/>
</a>
</g>
<g id="node1" class="node">
<title>1</title>
<polygon fill="#21ba09" stroke="#21ba09" points="472.5,-1058.5 422.5,-1058.5 422.5,-1017.5 472.5,-1017.5 472.5,-1058.5"/>
<text text-anchor="middle" x="447.5" y="-1046.5" font-family="Arial" font-size="10.00" fill="#ffffff">main</text>
<text text-anchor="middle" x="447.5" y="-1035.5" font-family="Arial" font-size="10.00" fill="#ffffff">53.38%</text>
<text text-anchor="middle" x="447.5" y="-1024.5" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
</g>
<g id="node2" class="node">
<title>3</title>
<polygon fill="#21ba09" stroke="#21ba09" points="513,-972 382,-972 382,-920 513,-920 513,-972"/>
<text text-anchor="middle" x="447.5" y="-960" font-family="Arial" font-size="10.00" fill="#ffffff">MeasureChapterDurations</text>
<text text-anchor="middle" x="447.5" y="-949" font-family="Arial" font-size="10.00" fill="#ffffff">53.38%</text>
<text text-anchor="middle" x="447.5" y="-938" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="447.5" y="-927" font-family="Arial" font-size="10.00" fill="#ffffff">1×</text>
</g>
<g id="edge1" class="edge">
<title>1&#45;&gt;3</title>
<path fill="none" stroke="#21ba09" stroke-width="2.14" d="M447.5,-1017.47C447.5,-1006.51 447.5,-992.55 447.5,-979.94"/>
<polygon fill="#21ba09" stroke="#21ba09" stroke-width="2.14" points="450.06,-979.61 447.5,-972.31 444.95,-979.61 450.06,-979.61"/>
<text text-anchor="middle" x="464.5" y="-995" font-family="Arial" font-size="10.00" fill="#21ba09">53.38%</text>
<text text-anchor="middle" x="464.5" y="-984" font-family="Arial" font-size="10.00" fill="#21ba09">1×</text>
</g>
<g id="node3" class="node">
<title>2</title>
<polygon fill="#21ba09" stroke="#21ba09" points="495.5,-880 399.5,-880 399.5,-828 495.5,-828 495.5,-880"/>
<text text-anchor="middle" x="447.5" y="-868" font-family="Arial" font-size="10.00" fill="#ffffff">Game::DoChapter</text>
<text text-anchor="middle" x="447.5" y="-857" font-family="Arial" font-size="10.00" fill="#ffffff">53.38%</text>
<text text-anchor="middle" x="447.5" y="-846" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="447.5" y="-835" font-family="Arial" font-size="10.00" fill="#ffffff">116000×</text>
</g>
<g id="edge4" class="edge">
<title>3&#45;&gt;2</title>
<path fill="none" stroke="#21ba09" stroke-width="2.14" d="M447.5,-919.93C447.5,-909.97 447.5,-898.37 447.5,-887.76"/>
<polygon fill="#21ba09" stroke="#21ba09" stroke-width="2.14" points="450.06,-887.55 447.5,-880.25 444.95,-887.55 450.06,-887.55"/>
<text text-anchor="middle" x="466.5" y="-903" font-family="Arial" font-size="10.00" fill="#21ba09">53.38%</text>
<text text-anchor="middle" x="466.5" y="-892" font-family="Arial" font-size="10.00" fill="#21ba09">116000×</text>
</g>
<g id="node4" class="node">
<title>4</title>
<polygon fill="#0ba35d" stroke="#0ba35d" points="442.5,-788 350.5,-788 350.5,-736 442.5,-736 442.5,-788"/>
<text text-anchor="middle" x="396.5" y="-776" font-family="Arial" font-size="10.00" fill="#ffffff">Chapter::Chapter</text>
<text text-anchor="middle" x="396.5" y="-765" font-family="Arial" font-size="10.00" fill="#ffffff">36.44%</text>
<text text-anchor="middle" x="396.5" y="-754" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="396.5" y="-743" font-family="Arial" font-size="10.00" fill="#ffffff">116000×</text>
</g>
<g id="edge2" class="edge">
<title>2&#45;&gt;4</title>
<path fill="none" stroke="#0ba35d" stroke-width="1.46" d="M433.29,-827.93C427.27,-817.29 420.18,-804.79 413.85,-793.61"/>
<polygon fill="#0ba35d" stroke="#0ba35d" stroke-width="1.46" points="415.59,-792.43 410.81,-788.25 411.94,-794.5 415.59,-792.43"/>
<text text-anchor="middle" x="447.5" y="-811" font-family="Arial" font-size="10.00" fill="#0ba35d">36.44%</text>
<text text-anchor="middle" x="447.5" y="-800" font-family="Arial" font-size="10.00" fill="#0ba35d">116000×</text>
</g>
<g id="node5" class="node">
<title>6</title>
<polygon fill="#0c6189" stroke="#0c6189" points="549.5,-788 453.5,-788 453.5,-736 549.5,-736 549.5,-788"/>
<text text-anchor="middle" x="501.5" y="-776" font-family="Arial" font-size="10.00" fill="#ffffff">Game::DoChapter</text>
<text text-anchor="middle" x="501.5" y="-765" font-family="Arial" font-size="10.00" fill="#ffffff">16.95%</text>
<text text-anchor="middle" x="501.5" y="-754" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="501.5" y="-743" font-family="Arial" font-size="10.00" fill="#ffffff">116000×</text>
</g>
<g id="edge3" class="edge">
<title>2&#45;&gt;6</title>
<path fill="none" stroke="#0c6189" stroke-width="0.68" d="M463.15,-827.78C464.97,-824.83 466.78,-821.85 468.5,-819 473.81,-810.21 479.51,-800.59 484.66,-791.84"/>
<polygon fill="#0c6189" stroke="#0c6189" stroke-width="0.68" points="485.98,-792.42 486.83,-788.16 483.51,-790.96 485.98,-792.42"/>
<text text-anchor="middle" x="500.5" y="-811" font-family="Arial" font-size="10.00" fill="#0c6189">16.95%</text>
<text text-anchor="middle" x="500.5" y="-800" font-family="Arial" font-size="10.00" fill="#0c6189">116000×</text>
</g>
<g id="node6" class="node">
<title>5</title>
<polygon fill="#0c9590" stroke="#0c9590" points="238.5,-696 146.5,-696 146.5,-644 238.5,-644 238.5,-696"/>
<text text-anchor="middle" x="192.5" y="-684" font-family="Arial" font-size="10.00" fill="#ffffff">Chapter::Chapter</text>
<text text-anchor="middle" x="192.5" y="-673" font-family="Arial" font-size="10.00" fill="#ffffff">25.91%</text>
<text text-anchor="middle" x="192.5" y="-662" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="192.5" y="-651" font-family="Arial" font-size="10.00" fill="#ffffff">116000×</text>
</g>
<g id="edge5" class="edge">
<title>4&#45;&gt;5</title>
<path fill="none" stroke="#0c9590" stroke-width="1.04" d="M350.46,-740.69C318.65,-726.66 276.33,-707.98 243.49,-693.5"/>
<polygon fill="#0c9590" stroke="#0c9590" stroke-width="1.04" points="244.11,-691.82 238.72,-691.39 242.67,-695.08 244.11,-691.82"/>
<text text-anchor="middle" x="338.5" y="-719" font-family="Arial" font-size="10.00" fill="#0c9590">25.91%</text>
<text text-anchor="middle" x="338.5" y="-708" font-family="Arial" font-size="10.00" fill="#0c9590">116000×</text>
</g>
<g id="node7" class="node">
<title>12</title>
<polygon fill="#0d3d80" stroke="#0d3d80" points="423.5,-696 369.5,-696 369.5,-644 423.5,-644 423.5,-696"/>
<text text-anchor="middle" x="396.5" y="-684" font-family="Arial" font-size="10.00" fill="#ffffff">GetFile</text>
<text text-anchor="middle" x="396.5" y="-673" font-family="Arial" font-size="10.00" fill="#ffffff">10.53%</text>
<text text-anchor="middle" x="396.5" y="-662" font-family="Arial" font-size="10.00" fill="#ffffff">(0.75%)</text>
<text text-anchor="middle" x="396.5" y="-651" font-family="Arial" font-size="10.00" fill="#ffffff">116000×</text>
</g>
<g id="edge6" class="edge">
<title>4&#45;&gt;12</title>
<path fill="none" stroke="#0d3d80" stroke-width="0.5" d="M396.5,-735.93C396.5,-724.71 396.5,-711.42 396.5,-699.8"/>
<polygon fill="#0d3d80" stroke="#0d3d80" stroke-width="0.5" points="397.73,-699.75 396.5,-696.25 395.28,-699.75 397.73,-699.75"/>
<text text-anchor="middle" x="415.5" y="-719" font-family="Arial" font-size="10.00" fill="#0d3d80">10.53%</text>
<text text-anchor="middle" x="415.5" y="-708" font-family="Arial" font-size="10.00" fill="#0d3d80">116000×</text>
</g>
<g id="node11" class="node">
<title>7</title>
<polygon fill="#0c6189" stroke="#0c6189" points="638.5,-696 568.5,-696 568.5,-644 638.5,-644 638.5,-696"/>
<text text-anchor="middle" x="603.5" y="-684" font-family="Arial" font-size="10.00" fill="#ffffff">Chapter::Do</text>
<text text-anchor="middle" x="603.5" y="-673" font-family="Arial" font-size="10.00" fill="#ffffff">16.95%</text>
<text text-anchor="middle" x="603.5" y="-662" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="603.5" y="-651" font-family="Arial" font-size="10.00" fill="#ffffff">116000×</text>
</g>
<g id="edge10" class="edge">
<title>6&#45;&gt;7</title>
<path fill="none" stroke="#0c6189" stroke-width="0.68" d="M529.91,-735.93C542.85,-724.52 558.21,-710.96 571.54,-699.2"/>
<polygon fill="#0c6189" stroke="#0c6189" stroke-width="0.68" points="572.76,-700.04 574.89,-696.25 570.86,-697.88 572.76,-700.04"/>
<text text-anchor="middle" x="584.5" y="-719" font-family="Arial" font-size="10.00" fill="#0c6189">16.95%</text>
<text text-anchor="middle" x="584.5" y="-708" font-family="Arial" font-size="10.00" fill="#0c6189">116000×</text>
</g>
<g id="node8" class="node">
<title>10</title>
<polygon fill="#0c5185" stroke="#0c5185" points="111,-604 0,-604 0,-552 111,-552 111,-604"/>
<text text-anchor="middle" x="55.5" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">Chapter::ParseOption</text>
<text text-anchor="middle" x="55.5" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">14.11%</text>
<text text-anchor="middle" x="55.5" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(0.75%)</text>
<text text-anchor="middle" x="55.5" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">190000×</text>
</g>
<g id="edge7" class="edge">
<title>5&#45;&gt;10</title>
<path fill="none" stroke="#0c5185" stroke-width="0.56" d="M146.32,-662.72C125.56,-657.96 101.88,-649.61 84.5,-635 75.99,-627.85 69.67,-617.56 65.14,-607.75"/>
<polygon fill="#0c5185" stroke="#0c5185" stroke-width="0.56" points="66.31,-607.1 63.55,-604.16 63.87,-608.18 66.31,-607.1"/>
<text text-anchor="middle" x="103.5" y="-627" font-family="Arial" font-size="10.00" fill="#0c5185">14.11%</text>
<text text-anchor="middle" x="103.5" y="-616" font-family="Arial" font-size="10.00" fill="#0c5185">190000×</text>
</g>
<g id="node9" class="node">
<title>11</title>
<polygon fill="#0d4582" stroke="#0d4582" points="139,-512 46,-512 46,-460 139,-460 139,-512"/>
<text text-anchor="middle" x="92.5" y="-500" font-family="Arial" font-size="10.00" fill="#ffffff">Helper::ReadText</text>
<text text-anchor="middle" x="92.5" y="-489" font-family="Arial" font-size="10.00" fill="#ffffff">12.03%</text>
<text text-anchor="middle" x="92.5" y="-478" font-family="Arial" font-size="10.00" fill="#ffffff">(12.03%)</text>
<text text-anchor="middle" x="92.5" y="-467" font-family="Arial" font-size="10.00" fill="#ffffff">317000×</text>
</g>
<g id="edge8" class="edge">
<title>5&#45;&gt;11</title>
<path fill="none" stroke="#0d2078" stroke-width="0.5" d="M163.44,-643.75C152.41,-632.64 140.78,-618.76 133.5,-604 116.93,-570.38 133.64,-555.29 118.5,-521 117.67,-519.13 116.73,-517.27 115.69,-515.44"/>
<polygon fill="#0d2078" stroke="#0d2078" stroke-width="0.5" points="116.59,-514.55 113.74,-512.18 114.49,-515.81 116.59,-514.55"/>
<text text-anchor="middle" x="152.5" y="-581" font-family="Arial" font-size="10.00" fill="#0d2078">4.40%</text>
<text text-anchor="middle" x="152.5" y="-570" font-family="Arial" font-size="10.00" fill="#0d2078">116000×</text>
</g>
<g id="node10" class="node">
<title>18</title>
<polygon fill="#0d2079" stroke="#0d2079" points="335,-604 176,-604 176,-552 335,-552 335,-604"/>
<text text-anchor="middle" x="255.5" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">OptionsChapter::OptionsChapter</text>
<text text-anchor="middle" x="255.5" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">4.51%</text>
<text text-anchor="middle" x="255.5" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(4.51%)</text>
<text text-anchor="middle" x="255.5" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">116000×</text>
</g>
<g id="edge9" class="edge">
<title>5&#45;&gt;18</title>
<path fill="none" stroke="#0d2079" stroke-width="0.5" d="M210.05,-643.93C218.04,-632.52 227.53,-618.96 235.76,-607.2"/>
<polygon fill="#0d2079" stroke="#0d2079" stroke-width="0.5" points="236.82,-607.82 237.83,-604.25 234.82,-606.41 236.82,-607.82"/>
<text text-anchor="middle" x="250.5" y="-627" font-family="Arial" font-size="10.00" fill="#0d2079">4.51%</text>
<text text-anchor="middle" x="250.5" y="-616" font-family="Arial" font-size="10.00" fill="#0d2079">116000×</text>
</g>
<g id="node17" class="node">
<title>13</title>
<polygon fill="#0d397f" stroke="#0d397f" points="448.5,-604 344.5,-604 344.5,-552 448.5,-552 448.5,-604"/>
<text text-anchor="middle" x="396.5" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">bool std::operator==</text>
<text text-anchor="middle" x="396.5" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">9.77%</text>
<text text-anchor="middle" x="396.5" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(9.77%)</text>
<text text-anchor="middle" x="396.5" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">21685001×</text>
</g>
<g id="edge15" class="edge">
<title>12&#45;&gt;13</title>
<path fill="none" stroke="#0d397f" stroke-width="0.5" d="M396.5,-643.93C396.5,-632.71 396.5,-619.42 396.5,-607.8"/>
<polygon fill="#0d397f" stroke="#0d397f" stroke-width="0.5" points="397.73,-607.75 396.5,-604.25 395.28,-607.75 397.73,-607.75"/>
<text text-anchor="middle" x="421" y="-627" font-family="Arial" font-size="10.00" fill="#0d397f">9.77%</text>
<text text-anchor="middle" x="421" y="-616" font-family="Arial" font-size="10.00" fill="#0d397f">21685000×</text>
</g>
<g id="edge14" class="edge">
<title>10&#45;&gt;11</title>
<path fill="none" stroke="#0d2d7c" stroke-width="0.5" d="M65.81,-551.93C70.46,-540.61 75.98,-527.19 80.78,-515.5"/>
<polygon fill="#0d2d7c" stroke="#0d2d7c" stroke-width="0.5" points="81.92,-515.95 82.12,-512.25 79.66,-515.02 81.92,-515.95"/>
<text text-anchor="middle" x="97.5" y="-535" font-family="Arial" font-size="10.00" fill="#0d2d7c">7.21%</text>
<text text-anchor="middle" x="97.5" y="-524" font-family="Arial" font-size="10.00" fill="#0d2d7c">190000×</text>
</g>
<g id="node12" class="node">
<title>14</title>
<polygon fill="#0d2b7b" stroke="#0d2b7b" points="561.5,-604 457.5,-604 457.5,-552 561.5,-552 561.5,-604"/>
<text text-anchor="middle" x="509.5" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">FightingChapter::Do</text>
<text text-anchor="middle" x="509.5" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">6.80%</text>
<text text-anchor="middle" x="509.5" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="509.5" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">5000×</text>
</g>
<g id="edge11" class="edge">
<title>7&#45;&gt;14</title>
<path fill="none" stroke="#0d2b7b" stroke-width="0.5" d="M577.32,-643.93C565.3,-632.42 551,-618.73 538.64,-606.9"/>
<polygon fill="#0d2b7b" stroke="#0d2b7b" stroke-width="0.5" points="539.25,-605.78 535.87,-604.25 537.55,-607.55 539.25,-605.78"/>
<text text-anchor="middle" x="582.5" y="-627" font-family="Arial" font-size="10.00" fill="#0d2b7b">6.80%</text>
<text text-anchor="middle" x="582.5" y="-616" font-family="Arial" font-size="10.00" fill="#0d2b7b">5000×</text>
</g>
<g id="node13" class="node">
<title>23</title>
<polygon fill="#0d1a77" stroke="#0d1a77" points="700,-604 571,-604 571,-552 700,-552 700,-604"/>
<text text-anchor="middle" x="635.5" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">Chapter::AddRestOptions</text>
<text text-anchor="middle" x="635.5" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">3.10%</text>
<text text-anchor="middle" x="635.5" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="635.5" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">115000×</text>
</g>
<g id="edge12" class="edge">
<title>7&#45;&gt;23</title>
<path fill="none" stroke="#0d1676" stroke-width="0.5" d="M612.41,-643.93C616.4,-632.71 621.13,-619.42 625.26,-607.8"/>
<polygon fill="#0d1676" stroke="#0d1676" stroke-width="0.5" points="626.5,-607.96 626.52,-604.25 624.2,-607.14 626.5,-607.96"/>
<text text-anchor="middle" x="640" y="-627" font-family="Arial" font-size="10.00" fill="#0d1676">2.23%</text>
<text text-anchor="middle" x="640" y="-616" font-family="Arial" font-size="10.00" fill="#0d1676">83000×</text>
</g>
<g id="node14" class="node">
<title>26</title>
<polygon fill="#0d1776" stroke="#0d1776" points="851.5,-604 709.5,-604 709.5,-552 851.5,-552 851.5,-604"/>
<text text-anchor="middle" x="780.5" y="-592" font-family="Arial" font-size="10.00" fill="#ffffff">Walkthrough::RequestOption</text>
<text text-anchor="middle" x="780.5" y="-581" font-family="Arial" font-size="10.00" fill="#ffffff">2.49%</text>
<text text-anchor="middle" x="780.5" y="-570" font-family="Arial" font-size="10.00" fill="#ffffff">(1.50%)</text>
<text text-anchor="middle" x="780.5" y="-559" font-family="Arial" font-size="10.00" fill="#ffffff">121000×</text>
</g>
<g id="edge13" class="edge">
<title>7&#45;&gt;26</title>
<path fill="none" stroke="#0d1475" stroke-width="0.5" d="M638.89,-651C664.29,-638.09 698.95,-620.46 727.62,-605.89"/>
<polygon fill="#0d1475" stroke="#0d1475" stroke-width="0.5" points="728.53,-606.8 731.09,-604.12 727.42,-604.62 728.53,-606.8"/>
<text text-anchor="middle" x="730" y="-627" font-family="Arial" font-size="10.00" fill="#0d1475">1.71%</text>
<text text-anchor="middle" x="730" y="-616" font-family="Arial" font-size="10.00" fill="#0d1475">83000×</text>
</g>
<g id="node18" class="node">
<title>15</title>
<polygon fill="#0d2b7b" stroke="#0d2b7b" points="572.5,-512 446.5,-512 446.5,-460 572.5,-460 572.5,-512"/>
<text text-anchor="middle" x="509.5" y="-500" font-family="Arial" font-size="10.00" fill="#ffffff">FightingChapter::DoFight</text>
<text text-anchor="middle" x="509.5" y="-489" font-family="Arial" font-size="10.00" fill="#ffffff">6.79%</text>
<text text-anchor="middle" x="509.5" y="-478" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="509.5" y="-467" font-family="Arial" font-size="10.00" fill="#ffffff">5000×</text>
</g>
<g id="edge16" class="edge">
<title>14&#45;&gt;15</title>
<path fill="none" stroke="#0d2b7b" stroke-width="0.5" d="M509.5,-551.93C509.5,-540.71 509.5,-527.42 509.5,-515.8"/>
<polygon fill="#0d2b7b" stroke="#0d2b7b" stroke-width="0.5" points="510.73,-515.75 509.5,-512.25 508.28,-515.75 510.73,-515.75"/>
<text text-anchor="middle" x="523.5" y="-535" font-family="Arial" font-size="10.00" fill="#0d2b7b">6.79%</text>
<text text-anchor="middle" x="523.5" y="-524" font-family="Arial" font-size="10.00" fill="#0d2b7b">5000×</text>
</g>
<g id="node15" class="node">
<title>8</title>
<polygon fill="#0c5e88" stroke="#0c5e88" points="655,-1058.5 482,-1058.5 482,-1017.5 655,-1017.5 655,-1058.5"/>
<text text-anchor="middle" x="568.5" y="-1046.5" font-family="Arial" font-size="10.00" fill="#ffffff">std::basic_istream&amp; std::operator&gt;&gt;</text>
<text text-anchor="middle" x="568.5" y="-1035.5" font-family="Arial" font-size="10.00" fill="#ffffff">16.54%</text>
<text text-anchor="middle" x="568.5" y="-1024.5" font-family="Arial" font-size="10.00" fill="#ffffff">(16.54%)</text>
</g>
<g id="node16" class="node">
<title>9</title>
<polygon fill="#0c5a87" stroke="#0c5a87" points="798.5,-1058.5 664.5,-1058.5 664.5,-1017.5 798.5,-1017.5 798.5,-1058.5"/>
<text text-anchor="middle" x="731.5" y="-1046.5" font-family="Arial" font-size="10.00" fill="#ffffff">std::istream::sentry::sentry</text>
<text text-anchor="middle" x="731.5" y="-1035.5" font-family="Arial" font-size="10.00" fill="#ffffff">15.79%</text>
<text text-anchor="middle" x="731.5" y="-1024.5" font-family="Arial" font-size="10.00" fill="#ffffff">(15.79%)</text>
</g>
<g id="node19" class="node">
<title>16</title>
<polygon fill="#0d2b7b" stroke="#0d2b7b" points="572.5,-420 446.5,-420 446.5,-368 572.5,-368 572.5,-420"/>
<text text-anchor="middle" x="509.5" y="-408" font-family="Arial" font-size="10.00" fill="#ffffff">FightingChapter::DoFight</text>
<text text-anchor="middle" x="509.5" y="-397" font-family="Arial" font-size="10.00" fill="#ffffff">6.79%</text>
<text text-anchor="middle" x="509.5" y="-386" font-family="Arial" font-size="10.00" fill="#ffffff">(1.50%)</text>
<text text-anchor="middle" x="509.5" y="-375" font-family="Arial" font-size="10.00" fill="#ffffff">10000×</text>
</g>
<g id="edge17" class="edge">
<title>15&#45;&gt;16</title>
<path fill="none" stroke="#0d2b7b" stroke-width="0.5" d="M509.5,-459.93C509.5,-448.71 509.5,-435.42 509.5,-423.8"/>
<polygon fill="#0d2b7b" stroke="#0d2b7b" stroke-width="0.5" points="510.73,-423.75 509.5,-420.25 508.28,-423.75 510.73,-423.75"/>
<text text-anchor="middle" x="526" y="-443" font-family="Arial" font-size="10.00" fill="#0d2b7b">6.79%</text>
<text text-anchor="middle" x="526" y="-432" font-family="Arial" font-size="10.00" fill="#0d2b7b">10000×</text>
</g>
<g id="node20" class="node">
<title>22</title>
<polygon fill="#0d1b77" stroke="#0d1b77" points="585,-328 434,-328 434,-276 585,-276 585,-328"/>
<text text-anchor="middle" x="509.5" y="-316" font-family="Arial" font-size="10.00" fill="#ffffff">Character::CalcAttackStrength</text>
<text text-anchor="middle" x="509.5" y="-305" font-family="Arial" font-size="10.00" fill="#ffffff">3.39%</text>
<text text-anchor="middle" x="509.5" y="-294" font-family="Arial" font-size="10.00" fill="#ffffff">(1.50%)</text>
<text text-anchor="middle" x="509.5" y="-283" font-family="Arial" font-size="10.00" fill="#ffffff">37000×</text>
</g>
<g id="edge18" class="edge">
<title>16&#45;&gt;22</title>
<path fill="none" stroke="#0d1b77" stroke-width="0.5" d="M509.5,-367.93C509.5,-356.71 509.5,-343.42 509.5,-331.8"/>
<polygon fill="#0d1b77" stroke="#0d1b77" stroke-width="0.5" points="510.73,-331.75 509.5,-328.25 508.28,-331.75 510.73,-331.75"/>
<text text-anchor="middle" x="526" y="-351" font-family="Arial" font-size="10.00" fill="#0d1b77">3.39%</text>
<text text-anchor="middle" x="526" y="-340" font-family="Arial" font-size="10.00" fill="#0d1b77">37000×</text>
</g>
<g id="node25" class="node">
<title>27</title>
<polygon fill="#0d1776" stroke="#0d1776" points="605,-236 414,-236 414,-184 605,-184 605,-236"/>
<text text-anchor="middle" x="509.5" y="-224" font-family="Arial" font-size="10.00" fill="#ffffff">int std::uniform_int_distribution::operator</text>
<text text-anchor="middle" x="509.5" y="-213" font-family="Arial" font-size="10.00" fill="#ffffff">2.47%</text>
<text text-anchor="middle" x="509.5" y="-202" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="509.5" y="-191" font-family="Arial" font-size="10.00" fill="#ffffff">158000×</text>
</g>
<g id="edge20" class="edge">
<title>22&#45;&gt;27</title>
<path fill="none" stroke="#0d1274" stroke-width="0.5" d="M509.5,-275.93C509.5,-264.71 509.5,-251.42 509.5,-239.8"/>
<polygon fill="#0d1274" stroke="#0d1274" stroke-width="0.5" points="510.73,-239.75 509.5,-236.25 508.28,-239.75 510.73,-239.75"/>
<text text-anchor="middle" x="526" y="-259" font-family="Arial" font-size="10.00" fill="#0d1274">1.16%</text>
<text text-anchor="middle" x="526" y="-248" font-family="Arial" font-size="10.00" fill="#0d1274">74000×</text>
</g>
<g id="node21" class="node">
<title>17</title>
<polygon fill="#0d2079" stroke="#0d2079" points="716.5,-144 528.5,-144 528.5,-92 716.5,-92 716.5,-144"/>
<text text-anchor="middle" x="622.5" y="-132" font-family="Arial" font-size="10.00" fill="#ffffff">std::mersenne_twister_engine::operator</text>
<text text-anchor="middle" x="622.5" y="-121" font-family="Arial" font-size="10.00" fill="#ffffff">4.51%</text>
<text text-anchor="middle" x="622.5" y="-110" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="622.5" y="-99" font-family="Arial" font-size="10.00" fill="#ffffff">289000×</text>
</g>
<g id="node22" class="node">
<title>19</title>
<polygon fill="#0d2079" stroke="#0d2079" points="728.5,-52 516.5,-52 516.5,0 728.5,0 728.5,-52"/>
<text text-anchor="middle" x="622.5" y="-40" font-family="Arial" font-size="10.00" fill="#ffffff">std::mersenne_twister_engine::_M_gen_rand</text>
<text text-anchor="middle" x="622.5" y="-29" font-family="Arial" font-size="10.00" fill="#ffffff">4.51%</text>
<text text-anchor="middle" x="622.5" y="-18" font-family="Arial" font-size="10.00" fill="#ffffff">(4.51%)</text>
<text text-anchor="middle" x="622.5" y="-7" font-family="Arial" font-size="10.00" fill="#ffffff">84000×</text>
</g>
<g id="edge19" class="edge">
<title>17&#45;&gt;19</title>
<path fill="none" stroke="#0d2079" stroke-width="0.5" d="M622.5,-91.93C622.5,-80.71 622.5,-67.42 622.5,-55.8"/>
<polygon fill="#0d2079" stroke="#0d2079" stroke-width="0.5" points="623.73,-55.75 622.5,-52.25 621.28,-55.75 623.73,-55.75"/>
<text text-anchor="middle" x="639" y="-75" font-family="Arial" font-size="10.00" fill="#0d2079">4.51%</text>
<text text-anchor="middle" x="639" y="-64" font-family="Arial" font-size="10.00" fill="#0d2079">84000×</text>
</g>
<g id="node23" class="node">
<title>20</title>
<polygon fill="#0d1d78" stroke="#0d1d78" points="931.5,-972 851.5,-972 851.5,-920 931.5,-920 931.5,-972"/>
<text text-anchor="middle" x="891.5" y="-960" font-family="Arial" font-size="10.00" fill="#ffffff">Option::Option</text>
<text text-anchor="middle" x="891.5" y="-949" font-family="Arial" font-size="10.00" fill="#ffffff">3.92%</text>
<text text-anchor="middle" x="891.5" y="-938" font-family="Arial" font-size="10.00" fill="#ffffff">(3.76%)</text>
<text text-anchor="middle" x="891.5" y="-927" font-family="Arial" font-size="10.00" fill="#ffffff">496000×</text>
</g>
<g id="node24" class="node">
<title>21</title>
<polygon fill="#0d1d78" stroke="#0d1d78" points="1119,-880 902,-880 902,-828 1119,-828 1119,-880"/>
<text text-anchor="middle" x="1010.5" y="-868" font-family="Arial" font-size="10.00" fill="#ffffff">void std::__cxx11::basic_string::_M_construct</text>
<text text-anchor="middle" x="1010.5" y="-857" font-family="Arial" font-size="10.00" fill="#ffffff">3.76%</text>
<text text-anchor="middle" x="1010.5" y="-846" font-family="Arial" font-size="10.00" fill="#ffffff">(3.76%)</text>
<text text-anchor="middle" x="1010.5" y="-835" font-family="Arial" font-size="10.00" fill="#ffffff">11965012×</text>
</g>
<g id="edge23" class="edge">
<title>27&#45;&gt;17</title>
<path fill="none" stroke="#0d1776" stroke-width="0.5" d="M540.98,-183.93C555.55,-172.32 572.9,-158.5 587.85,-146.6"/>
<polygon fill="#0d1776" stroke="#0d1776" stroke-width="0.5" points="588.83,-147.39 590.8,-144.25 587.3,-145.47 588.83,-147.39"/>
<text text-anchor="middle" x="598.5" y="-167" font-family="Arial" font-size="10.00" fill="#0d1776">2.47%</text>
<text text-anchor="middle" x="598.5" y="-156" font-family="Arial" font-size="10.00" fill="#0d1776">158000×</text>
</g>
<g id="node26" class="node">
<title>24</title>
<polygon fill="#0d1976" stroke="#0d1976" points="975,-1064 808,-1064 808,-1012 975,-1012 975,-1064"/>
<text text-anchor="middle" x="891.5" y="-1052" font-family="Arial" font-size="10.00" fill="#ffffff">void std::vector::_M_realloc_insert</text>
<text text-anchor="middle" x="891.5" y="-1041" font-family="Arial" font-size="10.00" fill="#ffffff">2.91%</text>
<text text-anchor="middle" x="891.5" y="-1030" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="891.5" y="-1019" font-family="Arial" font-size="10.00" fill="#ffffff">368000×</text>
</g>
<g id="edge21" class="edge">
<title>24&#45;&gt;20</title>
<path fill="none" stroke="#0d1976" stroke-width="0.5" d="M891.5,-1011.93C891.5,-1000.71 891.5,-987.42 891.5,-975.8"/>
<polygon fill="#0d1976" stroke="#0d1976" stroke-width="0.5" points="892.73,-975.75 891.5,-972.25 890.28,-975.75 892.73,-975.75"/>
<text text-anchor="middle" x="910.5" y="-995" font-family="Arial" font-size="10.00" fill="#0d1976">2.91%</text>
<text text-anchor="middle" x="910.5" y="-984" font-family="Arial" font-size="10.00" fill="#0d1976">368000×</text>
</g>
<g id="node27" class="node">
<title>25</title>
<polygon fill="#0d1776" stroke="#0d1776" points="1080.5,-972 940.5,-972 940.5,-920 1080.5,-920 1080.5,-972"/>
<text text-anchor="middle" x="1010.5" y="-960" font-family="Arial" font-size="10.00" fill="#ffffff">CreateItemBimap[abi:cxx11]</text>
<text text-anchor="middle" x="1010.5" y="-949" font-family="Arial" font-size="10.00" fill="#ffffff">2.52%</text>
<text text-anchor="middle" x="1010.5" y="-938" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="1010.5" y="-927" font-family="Arial" font-size="10.00" fill="#ffffff">113000×</text>
</g>
<g id="edge22" class="edge">
<title>25&#45;&gt;21</title>
<path fill="none" stroke="#0d1776" stroke-width="0.5" d="M1010.5,-919.93C1010.5,-908.71 1010.5,-895.42 1010.5,-883.8"/>
<polygon fill="#0d1776" stroke="#0d1776" stroke-width="0.5" points="1011.73,-883.75 1010.5,-880.25 1009.28,-883.75 1011.73,-883.75"/>
<text text-anchor="middle" x="1032" y="-903" font-family="Arial" font-size="10.00" fill="#0d1776">2.52%</text>
<text text-anchor="middle" x="1032" y="-892" font-family="Arial" font-size="10.00" fill="#0d1776">8023000×</text>
</g>
<g id="node28" class="node">
<title>28</title>
<polygon fill="#0d1676" stroke="#0d1676" points="1118,-1058.5 1045,-1058.5 1045,-1017.5 1118,-1017.5 1118,-1058.5"/>
<text text-anchor="middle" x="1081.5" y="-1046.5" font-family="Arial" font-size="10.00" fill="#ffffff">operator new</text>
<text text-anchor="middle" x="1081.5" y="-1035.5" font-family="Arial" font-size="10.00" fill="#ffffff">2.26%</text>
<text text-anchor="middle" x="1081.5" y="-1024.5" font-family="Arial" font-size="10.00" fill="#ffffff">(2.26%)</text>
</g>
<g id="node29" class="node">
<title>29</title>
<polygon fill="#0d1575" stroke="#0d1575" points="855,-236 614,-236 614,-184 855,-184 855,-236"/>
<text text-anchor="middle" x="734.5" y="-224" font-family="Arial" font-size="10.00" fill="#ffffff">unsigned long std::uniform_int_distribution::operator</text>
<text text-anchor="middle" x="734.5" y="-213" font-family="Arial" font-size="10.00" fill="#ffffff">2.04%</text>
<text text-anchor="middle" x="734.5" y="-202" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="734.5" y="-191" font-family="Arial" font-size="10.00" fill="#ffffff">131000×</text>
</g>
<g id="edge24" class="edge">
<title>29&#45;&gt;17</title>
<path fill="none" stroke="#0d1575" stroke-width="0.5" d="M703.3,-183.93C688.86,-172.32 671.66,-158.5 656.85,-146.6"/>
<polygon fill="#0d1575" stroke="#0d1575" stroke-width="0.5" points="657.42,-145.49 653.92,-144.25 655.88,-147.4 657.42,-145.49"/>
<text text-anchor="middle" x="711.5" y="-167" font-family="Arial" font-size="10.00" fill="#0d1575">2.04%</text>
<text text-anchor="middle" x="711.5" y="-156" font-family="Arial" font-size="10.00" fill="#0d1575">131000×</text>
</g>
<g id="node30" class="node">
<title>30</title>
<polygon fill="#0d1575" stroke="#0d1575" points="1035.5,-1064 985.5,-1064 985.5,-1012 1035.5,-1012 1035.5,-1064"/>
<text text-anchor="middle" x="1010.5" y="-1052" font-family="Arial" font-size="10.00" fill="#ffffff">ToItem</text>
<text text-anchor="middle" x="1010.5" y="-1041" font-family="Arial" font-size="10.00" fill="#ffffff">2.01%</text>
<text text-anchor="middle" x="1010.5" y="-1030" font-family="Arial" font-size="10.00" fill="#ffffff">(0.00%)</text>
<text text-anchor="middle" x="1010.5" y="-1019" font-family="Arial" font-size="10.00" fill="#ffffff">84000×</text>
</g>
<g id="edge25" class="edge">
<title>30&#45;&gt;25</title>
<path fill="none" stroke="#0d1575" stroke-width="0.5" d="M1010.5,-1011.93C1010.5,-1000.71 1010.5,-987.42 1010.5,-975.8"/>
<polygon fill="#0d1575" stroke="#0d1575" stroke-width="0.5" points="1011.73,-975.75 1010.5,-972.25 1009.28,-975.75 1011.73,-975.75"/>
<text text-anchor="middle" x="1027" y="-995" font-family="Arial" font-size="10.00" fill="#0d1575">1.87%</text>
<text text-anchor="middle" x="1027" y="-984" font-family="Arial" font-size="10.00" fill="#0d1575">84000×</text>
</g>
</g>
</svg>

