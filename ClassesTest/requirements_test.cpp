#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "getfile.h"
#include "observer.h"
#include "speedprofile.h"
#include "terminal.h"

// Boost.Test does not play well with -Weffc++
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include <boost/test/unit_test.hpp>

// Tests the requirements about the requirements and about the files of the repository.
// Must be run from the root folder

namespace {

const std::string repository{"https://github.com/richelbilderbeek/city_of_thieves/"};

struct Requirement
{
  std::string number;
  std::string text;
  std::string status;
  std::string proof;
};

std::string Read(const std::string& filename)
{
  std::ifstream file(filename);
  BOOST_REQUIRE_MESSAGE(file.is_open(), "Cannot read " + filename);
  std::stringstream s;
  s << file.rdbuf();
  return s.str();
}

std::vector<std::string> ReadLines(const std::string& filename)
{
  std::stringstream s(Read(filename));
  std::vector<std::string> lines;
  std::string line;
  while (std::getline(s, line)) { lines.push_back(line); }
  return lines;
}

bool Contains(const std::string& text, const std::string& what)
{
  return text.find(what) != std::string::npos;
}

bool StartsWith(const std::string& text, const std::string& what)
{
  return text.compare(0, what.size(), what) == 0;
}

/// Get all matches of the first group of a regular expression
std::vector<std::string> FindAll(const std::string& text, const std::string& regex)
{
  const std::regex r(regex);
  std::vector<std::string> v;
  for (auto i = std::sregex_iterator(std::begin(text), std::end(text), r);
    i != std::sregex_iterator(); ++i) { v.push_back((*i)[1]); }
  return v;
}

std::vector<Requirement> ReadRequirements()
{
  const std::regex row(R"(\| (R[0-9.]+) \| (.*) \| (.*) \| (.*) \|)");
  std::vector<Requirement> requirements;
  for (const auto& line: ReadLines("docs/requirements.md"))
  {
    std::smatch m;
    if (std::regex_match(line, m, row)) { requirements.push_back( { m[1], m[2], m[3], m[4] } ); }
    else { BOOST_CHECK_MESSAGE(!StartsWith(line, "| R"), "Incorrect row: " + line); }
  }
  BOOST_REQUIRE(requirements.size() > 100);
  return requirements;
}

/// The numbers of all requirements that are tested
std::multiset<std::string> FindTestedRequirements()
{
  std::multiset<std::string> numbers;
  for (const auto& file: std::filesystem::directory_iterator("ClassesTest"))
  {
    if (file.path().extension() != ".cpp") { continue; }
    for (const auto& line: ReadLines(file.path().string()))
    {
      if (!StartsWith(line, "/// Tests R")) { continue; }
      numbers.insert(line.substr(10, line.find(':') - 10));
    }
  }
  return numbers;
}

/// To which chapters does each chapter lead?
std::map<int, std::set<int>> ReadChapterLinks()
{
  std::map<int, std::set<int>> leads_to;
  for (int i = 1; i != 450; ++i)
  {
    const std::string filename{"Files/" + std::to_string(i) + ".txt"};
    if (!std::filesystem::exists(filename)) { continue; }
    leads_to[i] = {};
    const std::string regex{"(?:goto|Next_chapter|escape \\d+|max_rounds \\d+)\\s+(\\d+)"};
    for (const auto& s: FindAll(Read(filename), regex)) { leads_to[i].insert(std::stoi(s)); }
  }
  return leads_to;
}

/// Get all chapters that can be reached from a chapter
std::set<int> GetReachable(const std::map<int, std::set<int>>& leads_to, const int from)
{
  std::set<int> reached;
  std::vector<int> todo{from};
  while (!todo.empty())
  {
    const auto links = leads_to.find(todo.back());
    todo.pop_back();
    if (links == std::end(leads_to)) { continue; }
    for (const int next: links->second)
    {
      if (reached.insert(next).second) { todo.push_back(next); }
    }
  }
  return reached;
}

} //~namespace

/// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
/// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its
/// text), 'Status' and 'Proof'
/// Tests R1.3: The section headings are numbered successively, starting at 1, such as
/// '1. Requirements'. The requirements of a section start with the number of their section
BOOST_AUTO_TEST_CASE(sections_and_requirements_are_numbered)
{
  int n_sections{0};
  int n_tables{0};
  std::vector<int> previous;
  for (const auto& line: ReadLines("docs/requirements.md"))
  {
    if (StartsWith(line, "## "))
    {
      ++n_sections;
      BOOST_CHECK_MESSAGE(StartsWith(line, "## " + std::to_string(n_sections) + ". "), line);
      previous = { n_sections, 0 };
    }
    if (StartsWith(line, "| ID "))
    {
      ++n_tables;
      BOOST_CHECK_EQUAL(line, "| ID | Requirement | Status | Proof |");
    }
    if (!StartsWith(line, "| R")) { continue; }
    std::vector<int> number;
    for (const auto& s: FindAll(line.substr(0, line.find(" | ")), "([0-9]+)"))
    {
      number.push_back(std::stoi(s));
    }
    // The next requirement or the next part of a requirement
    std::vector<int> next_requirement{ previous[0], previous[1] + 1 };
    std::vector<int> next_part(previous);
    if (next_part.size() == 2) { next_part.push_back(0); }
    ++next_part.back();
    BOOST_CHECK_MESSAGE(number == next_requirement || number == next_part, line);
    previous = number;
  }
  BOOST_CHECK(n_sections > 10);
  BOOST_CHECK_EQUAL(n_tables, n_sections);
}

/// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
/// Tests R1.1.3: The 'Proof' column links to one or more pieces of proof that the requirement is
/// done: a test in the code, a screenshot or a GitHub issue that has been closed with success
/// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
/// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
BOOST_AUTO_TEST_CASE(each_requirement_has_a_status_and_proof)
{
  const std::string code{repository + "blob/main/"};
  const std::string issues{repository + "issues/"};
  for (const auto& r: ReadRequirements())
  {
    BOOST_CHECK_MESSAGE(r.status == "Done" || r.status == "To do", r.number + ": " + r.status);
    const auto links = FindAll(r.proof, R"(\[[0-9]+\]\(([^)]*)\))");
    BOOST_REQUIRE_MESSAGE(!links.empty(), r.number + " has no proof");
    std::string expected_proof;
    for (std::size_t i = 0; i != links.size(); ++i)
    {
      expected_proof += (i == 0 ? "[" : ", [") + std::to_string(i + 1) + "](" + links[i] + ")";
    }
    BOOST_CHECK_EQUAL(r.proof, expected_proof);
    if (r.status == "To do")
    {
      BOOST_CHECK_MESSAGE(StartsWith(links[0], issues), r.number);
      continue;
    }
    // The first proof is the test, the others can also be a screenshot or an issue
    BOOST_REQUIRE_MESSAGE(StartsWith(links[0], code), r.number);
    const auto i = links[0].find("#L");
    const auto lines = ReadLines(links[0].substr(code.size(), i - code.size()));
    const auto line = static_cast<std::size_t>(std::stoi(links[0].substr(i + 2)));
    BOOST_CHECK_MESSAGE(
      line <= lines.size() && StartsWith(lines[line - 1], "/// Tests " + r.number + ": "),
      r.number + " does not link to its test: run scripts/update_requirement_proof.py"
    );
  }
}

/// Tests R1.2: Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in
/// the section (and `Ra.b.c` for a part of a requirement)
/// Tests R1.2.1: Each requirement that is done is tested by one minimal test, of which the
/// documentation says which requirement it tests, such as `/// Tests R1.2: ...`
/// Tests R13.8: All requirements that can be tested by code, are tested by code
BOOST_AUTO_TEST_CASE(each_requirement_is_tested_once)
{
  const std::regex format("R[0-9]+(\\.[0-9]+){1,2}");
  auto tested = FindTestedRequirements();
  std::set<std::string> numbers;
  for (const auto& r: ReadRequirements())
  {
    BOOST_CHECK_MESSAGE(std::regex_match(r.number, format), r.number);
    BOOST_CHECK_MESSAGE(numbers.insert(r.number).second, r.number + " is not unique");
    if (r.status == "Done")
    {
      BOOST_CHECK_MESSAGE(
        tested.count(r.number) == 1,
        r.number + " is tested " + std::to_string(tested.count(r.number)) + " times"
      );
    }
  }
  for (const auto& number: tested)
  {
    BOOST_CHECK_MESSAGE(numbers.count(number) == 1, number + " is tested, but does not exist");
  }
}

/// Tests R1.4: When a requirement mentions another section, such as the battles, it links to that
/// section
BOOST_AUTO_TEST_CASE(links_to_sections_are_correct)
{
  std::set<std::string> sections;
  for (const auto& line: ReadLines("docs/requirements.md"))
  {
    if (!StartsWith(line, "## ")) { continue; }
    std::string section;
    for (const char c: line.substr(3))
    {
      if (c == ' ') { section += '-'; }
      else if (std::isalnum(c)) { section += static_cast<char>(std::tolower(c)); }
    }
    sections.insert(section);
  }
  for (const auto& r: ReadRequirements())
  {
    for (const auto& section: FindAll(r.text, R"(\(#([^)]*)\))"))
    {
      BOOST_CHECK_MESSAGE(sections.count(section) == 1, r.number + " links to " + section);
    }
    // Another requirement is mentioned with a link, except in the section on requirements
    if (StartsWith(r.number, "R1.")) { continue; }
    for (const auto& number: FindAll(r.text, "(.R[0-9]+\\.[0-9]+)"))
    {
      BOOST_CHECK_MESSAGE(number[0] == '[', r.number + " mentions " + number);
    }
  }
}

/// Tests R2.1: The game is a text adventure game after the gamebook City of Thieves by Ian Livingstone
/// Tests R2.2: The game uses the original text of the book, with permission
BOOST_AUTO_TEST_CASE(about_mentions_the_book)
{
  const std::string about{GetFile("About")};
  BOOST_CHECK(Contains(about, "gamebook 'City Of Thieves' by Ian Livingstone"));
  BOOST_CHECK(Contains(about, "The original text is by Ian Livingstone"));
  BOOST_CHECK(Contains(about, "for cordially allowing us to use the text of the book"));
}

/// Tests R2.5: The website helps users install, play and understand the game
BOOST_AUTO_TEST_CASE(website_helps_users)
{
  const std::string navigation{Read("zensical.toml")};
  for (const std::string page: { "download.md", "play.md", "faq.md", "misc/items.md" })
  {
    BOOST_CHECK(!Read("docs/" + page).empty());
    BOOST_CHECK(Contains(navigation, page));
  }
}

/// Tests R16.1: The website has a page called 'Run-time speed profile', which shows where the game
/// spends its time while it is played
/// Tests R16.2: The page shows this by showing (1) how long the current version takes to calculate
/// a chapter, (2) a flame graph for the current version, (3) a per-commit history of how long a
/// chapter takes
/// Tests R16.7: The page also shows a call graph
BOOST_AUTO_TEST_CASE(website_has_a_runtime_speed_profile)
{
  BOOST_CHECK(Contains(Read("zensical.toml"), "misc/runtime_speed_profile.md"));
  const std::string page{Read("docs/misc/runtime_speed_profile.md")};
  BOOST_CHECK(Contains(page, "# Run-time speed profile\n"));
  BOOST_CHECK(Contains(page, "\n## How long a chapter takes\n"));
  BOOST_CHECK(Contains(page, "\n## Flame graph\n"));
  BOOST_CHECK(Contains(page, "\n## History\n"));
  BOOST_CHECK(Contains(page, "\n## Call graph\n"));
  BOOST_CHECK(Contains(page, "<svg "));
}

/// Tests R16.3: How long a chapter takes is shown for the current version: the time for the
/// average, median and slowest chapter. This is without the time that the text is shown and that
/// the player thinks
/// Tests R16.9: The profile is made by playing the route of the walkthrough, always with the same
/// dice rolls, so that it does not give away how likely it is to win the game
BOOST_AUTO_TEST_CASE(runtime_speed_profile_shows_how_long_a_chapter_takes)
{
  const auto durations = MeasureChapterDurations(3);
  const auto chapters = GetWalkthroughForProfile().Run().GetChapters();
  BOOST_CHECK_EQUAL(durations.size(), chapters.size());
  for (const double duration: durations) { BOOST_CHECK(duration >= 0.0); }
  BOOST_CHECK_EQUAL(
    SummarizeChapterDurations( { 5.0, 1.0, 3.0 } ),
    "Average chapter (ms): 3\nMedian chapter (ms): 3\nSlowest chapter (ms): 5\n"
  );
  // The same dice rolls result in the same route
  BOOST_CHECK(chapters == GetWalkthroughForProfile().Run().GetChapters());
}

/// Tests R16.4: The page links to a table that is stored as a CSV file, called
/// `runtime_speed_profiles.csv`. The table shows the commits that changed the run-time speed. The
/// column names are 'Commit', 'Average chapter (ms)', 'Median chapter (ms)', 'Slowest chapter (ms)'
/// and 'Commit message'
BOOST_AUTO_TEST_CASE(runtime_speed_profile_has_a_history)
{
  const std::string page{Read("docs/misc/runtime_speed_profile.md")};
  BOOST_CHECK(Contains(page, "(runtime_speed_profiles.csv)"));
  const auto lines = ReadLines("docs/misc/runtime_speed_profiles.csv");
  BOOST_REQUIRE(lines.size() >= 2);
  BOOST_CHECK(StartsWith(lines[0],
    "Commit,Average chapter (ms),Median chapter (ms),Slowest chapter (ms),Commit message"
  ));
}

/// Tests R16.5: The page is updated by the CI script that builds the website, whenever the code
/// changes
BOOST_AUTO_TEST_CASE(runtime_speed_profile_is_updated_by_ci)
{
  const std::string build{Read(".github/workflows/check_online_versions.yaml")};
  const auto profile = build.find("./scripts/create_runtime_speed_profile.sh");
  BOOST_REQUIRE(profile != std::string::npos);
  BOOST_CHECK(profile < build.find("zensical build"));
  BOOST_CHECK(Contains(Read(".github/workflows/create_zensical_website.yaml"), "- 'Classes/**'"));
}

/// Tests R16.6: The table is displayed as a time plot, where each commit is a timepoint. The commit
/// numbers are not visible. On the vertical axis it shows the time in milliseconds. Each of the
/// three times (average, median and slowest) is shown by a differently colored line. The plot is
/// created by a script
/// Tests R16.8: The vertical axis of the plot goes up to the maximum time the calculation of a
/// chapter can take, which is the 50 milliseconds in which one character of text is shown, so that
/// the player never waits for it. This maximum is shown as a horizontal dashed line
BOOST_AUTO_TEST_CASE(runtime_speed_profile_has_a_plot)
{
  BOOST_CHECK(Contains(Read("docs/misc/runtime_speed_profile.md"), "(runtime_speed_profiles.png)"));
  BOOST_CHECK(std::filesystem::exists("docs/misc/runtime_speed_profiles.png"));
  const std::string script{Read("scripts/create_runtime_speed_profile_plot.py")};
  BOOST_CHECK(Contains(script, "\"Average chapter (ms)\""));
  BOOST_CHECK(Contains(script, "\"Median chapter (ms)\""));
  BOOST_CHECK(Contains(script, "\"Slowest chapter (ms)\""));
  BOOST_CHECK(Contains(script, "MAX_CHAPTER_TIME = 50.0"));
  BOOST_CHECK(Contains(script, "linestyle=\"--\""));
  BOOST_CHECK(Contains(script, "set_xticks([])"));
  BOOST_CHECK(Contains(script, "Time (ms)"));
}

/// Tests R17.1: The game provides a page called 'Solution' that provides at least 1 solution
BOOST_AUTO_TEST_CASE(website_has_a_solution)
{
  BOOST_CHECK(Contains(Read("zensical.toml"), "misc/solution.md"));
  const std::string page{Read("docs/misc/solution.md")};
  BOOST_CHECK(Contains(page, "# Solution\n"));
}

/// Tests R17.3: The game tests for a solution to work and finish the game
/// Tests R17.4: The same solution is shown at the website
BOOST_AUTO_TEST_CASE(solution_finishes_the_game)
{
  Walkthrough solution{GetWalkthroughForProfile()};
  while (!solution.IsDone()) { solution.DoChapter(); }
  BOOST_CHECK(solution.HasWon());
  // The website shows the same chapters
  const std::string page{Read("docs/misc/solution.md")};
  std::vector<int> chapters;
  for (const auto& chapter: FindAll(page, "\n\\| \\[([0-9]+)\\]")) { chapters.push_back(std::stoi(chapter)); }
  BOOST_CHECK(chapters == GetWalkthroughForProfile().Run().GetChapters());
}

/// Tests R17.5: Whenever the website mentions a chapter (e.g. '201'), it provides a direct link to the
/// text file of that chapter (e.g. `Files/201.txt`). A chapter that has been removed has no link
BOOST_AUTO_TEST_CASE(website_links_to_each_chapter_it_mentions)
{
  const std::string files{"https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files/"};
  const auto exists = [](const std::string& chapter)
  {
    return std::filesystem::exists("Files/" + chapter + ".txt");
  };
  // A chapter without a link, such as 'chapter 201', 'chapters 18, 168 and 190' or a table's '| 201 |'.
  // For the later ones in an enumeration, the ones before it are links
  const std::string no_link{
    "(?:[Cc]hapters?\\s+|\\.txt\\)(?:,|,? and|,? or)\\s+|\n\\| (?=[0-9]+ \\|))([0-9]+)"
  };
  // A link to a chapter: the text must be the number of the file
  const std::regex link(R"(\[([^\]]{0,99})\]\(([^)]{0,99}/Files/)([0-9]+)\.txt\))");
  int n_links{0};
  for (const auto& entry: std::filesystem::recursive_directory_iterator("docs"))
  {
    if (entry.path().extension() != ".md") { continue; }
    const std::string page{Read(entry.path().string())};
    for (const auto& chapter: FindAll(page, no_link))
    {
      BOOST_CHECK_MESSAGE(!exists(chapter),
        entry.path().string() + " mentions chapter " + chapter + " without a link"
      );
    }
    for (auto i = std::sregex_iterator(std::begin(page), std::end(page), link);
      i != std::sregex_iterator(); ++i)
    {
      ++n_links;
      BOOST_CHECK_EQUAL((*i)[1], (*i)[3]);
      BOOST_CHECK_EQUAL((*i)[2], files);
      BOOST_CHECK(exists((*i)[3]));
    }
  }
  // At the page with items, each number between brackets is a chapter
  const std::string no_link_items{
    "(?:\\(|, |(?:[Ss]tarts|[Ff]ound|[Ll]ost) at )([0-9]+)(?=[,). \n])"
  };
  for (const auto& chapter: FindAll(Read("docs/misc/items.md"), no_link_items))
  {
    BOOST_ERROR("The page with items mentions chapter " + chapter + " without a link");
  }
  BOOST_CHECK(n_links > 100);
  // The graph of all chapters
  const std::string graph{Read("docs/misc/graph.svg")};
  for (int i = 1; i != 401; ++i)
  {
    BOOST_CHECK(Contains(graph, "\"" + files + std::to_string(i) + ".txt\""));
  }
}

/// Tests R17.6: The website has a page under 'Misc' called 'Encounters' that shows all chapters with
/// their encounters, including the names and statuses of the monsters
BOOST_AUTO_TEST_CASE(website_has_a_page_with_all_encounters)
{
  BOOST_CHECK(Contains(Read("zensical.toml"), "misc/encounters.md"));
  BOOST_CHECK(Contains(Read("docs/misc/README.md"), "[Encounters](encounters.md)"));
  const std::string page{Read("docs/misc/encounters.md")};
  BOOST_CHECK(StartsWith(page, "# Encounters\n"));

  // The monsters in the text files of the chapters, in the order of the chapters
  std::string expected;
  int n_monsters{0};
  for (int i = 1; i != 450; ++i)
  {
    const std::string filename{"Files/" + std::to_string(i) + ".txt"};
    if (!std::filesystem::exists(filename)) { continue; }
    const std::string text{Read(filename)};
    const std::regex monster("\n *[Mm]onster (\\S+) ([0-9]+) ([0-9]+) ([0-9]+)");
    for (auto m = std::sregex_iterator(std::begin(text), std::end(text), monster);
      m != std::sregex_iterator(); ++m)
    {
      std::string name{(*m)[1]};
      std::replace(std::begin(name), std::end(name), '_', ' ');
      name[0] = static_cast<char>(std::toupper(name[0]));
      expected += std::to_string(i) + "," + name + "," + (*m)[2].str() + "," + (*m)[3].str()
        + "," + (*m)[4].str() + "\n";
      ++n_monsters;
    }
  }
  BOOST_CHECK(n_monsters > 50);

  // If this fails, the monsters have changed: run ./scripts/create_encounters_page.py
  std::string shown;
  const std::regex row(
    "\n\\| \\[([0-9]+)\\]\\([^)]*\\) \\| ([^|]+) \\| ([0-9]+) \\| ([0-9]+) \\| ([0-9]+) \\|"
  );
  for (auto m = std::sregex_iterator(std::begin(page), std::end(page), row);
    m != std::sregex_iterator(); ++m)
  {
    shown += (*m)[1].str() + "," + (*m)[2].str() + "," + (*m)[3].str() + "," + (*m)[4].str()
      + "," + (*m)[5].str() + "\n";
  }
  BOOST_CHECK_EQUAL(shown, expected);
}

/// Tests R13.11: All files in `docs/misc`, except `README.md`, have a snake_case filename
BOOST_AUTO_TEST_CASE(files_in_misc_have_a_snake_case_filename)
{
  const std::regex snake_case("[a-z0-9]+(_[a-z0-9]+)*\\.[a-z0-9]+");
  for (const auto& entry: std::filesystem::directory_iterator("docs/misc"))
  {
    const std::string filename{entry.path().filename().string()};
    BOOST_CHECK_MESSAGE(filename == "README.md" || std::regex_match(filename, snake_case), filename);
  }
}

/// Tests R13.12: The game's code coverage is displayed as a badge in the root `README.md` file
BOOST_AUTO_TEST_CASE(readme_shows_code_coverage_badge)
{
  const std::string readme{Read("README.md")};
  BOOST_CHECK(Contains(readme, "codecov.io/gh/richelbilderbeek/"));
  BOOST_CHECK(Contains(readme, "badge.svg"));
}

/// Tests R3.1: There is a console version
/// Tests R3.2: There is a desktop version, which starts at full screen
/// Tests R3.4: City of Thieves has two online playable versions: (1) the console version, (2) the desktop
/// version. Both can be played in a browser, without installing anything
/// Tests R3.5: All versions use the same game code and the same story
BOOST_AUTO_TEST_CASE(there_are_three_versions)
{
  BOOST_CHECK(Contains(Read("Desktop/qtmain.cpp"), "Qt::WindowFullScreen"));
  BOOST_CHECK(Contains(Read("docs/play.md"), "src=\"play/game.html\""));
  BOOST_CHECK(Contains(Read("docs/play.md"), "src=\"play/desktop/index.html\""));
  BOOST_CHECK(Contains(Read("Web/main.cpp"), "Terminal dialog;"));
  for (const std::string file: { "Console/main.cpp", "Web/main.cpp" })
  {
    BOOST_CHECK(Contains(Read(file), "#include \"menudialog.h\""));
  }
  const std::string desktop{Read("QtClasses/qtgamedialog.cpp")};
  BOOST_CHECK(Contains(desktop, "\"menudialog.h\"") || Contains(desktop, "\"game.h\""));
  for (const std::string file: { "Console/CityOfThievesConsole.pro", "Desktop/CityOfThievesDesktop.pro" })
  {
    BOOST_CHECK(Contains(Read(file), "include(../Classes/CityOfThievesConsole.pri)"));
    BOOST_CHECK(Contains(Read(file), "include(../Files/Files.pri)"));
  }
  const std::string build_web{Read("scripts/build_web.sh")};
  BOOST_CHECK(Contains(build_web, "Classes/CityOfThievesConsole.pri"));
  BOOST_CHECK(Contains(build_web, "Files/Files.pri"));
}

/// Tests R3.11: The website describes all items and all status effects. The swords and the armour have
/// their own sections
BOOST_AUTO_TEST_CASE(website_describes_items_and_status_effects)
{
  const std::string page{Read("docs/misc/items.md")};
  const auto split = page.find("## Status effects");
  BOOST_REQUIRE(split != std::string::npos);
  const std::string items{page.substr(0, split)};
  const std::string status_effects{page.substr(split)};

  // Get the names from the code, so that a new item cannot be forgotten
  const std::string code{Read("Classes/item.h")};
  const std::regex name_and_value("\n  (\\w+) *= (\\d+)");
  int n_found{0};
  for (std::sregex_iterator i(code.begin(), code.end(), name_and_value); i != std::sregex_iterator(); ++i)
  {
    const std::string name{(*i)[1]};
    const int value{std::stoi((*i)[2])};
    // Item 100 to 200 are not in the possession of a player, for example 'all_gold'
    if (value >= 100 && value <= 200) continue;
    // A description has at least 20 characters
    const std::regex row("\n" + name + " *\\|[^\n]{20,}");
    const std::regex row_status("\n[^|\n]+\\|`" + name + "` *\\|[^\n]{20,}");
    const bool is_described{
      value < 100
      ? std::regex_search(items, row)
      : std::regex_search(status_effects, row_status)
    };
    BOOST_CHECK_MESSAGE(is_described, name + " must be described at docs/misc/items.md");
    ++n_found;
  }
  BOOST_CHECK_EQUAL(n_found, 53 + 11);

  // The names of the items in a section
  const auto get_items = [&page](const std::string& section)
  {
    const auto from = page.find("## " + section + "\n");
    BOOST_REQUIRE_MESSAGE(from != std::string::npos, section);
    const auto names = FindAll(page.substr(from, page.find("\n## ", from) - from), "\\n([a-z_]+) *\\|");
    return std::set<std::string>(std::begin(names), std::end(names));
  };
  const std::set<std::string> swords{ "carralifs_sword", "ordinary_sword" };
  BOOST_CHECK(get_items("Swords") == swords);
  const std::set<std::string> armour{
    "chainmail_coat", "cursed_white_silk_glove", "magic_elven_boots", "magic_helmet",
    "magnificent_shield", "shield", "shield_with_tower_crest", "shield_with_unicorn_crest"
  };
  BOOST_CHECK(get_items("Armour") == armour);
}

/// Tests R3.3: It is possible to quit the console version by pressing Ctrl+D or Ctrl+C. On Windows,
/// this is Ctrl+Z followed by Enter, or Ctrl+C
BOOST_AUTO_TEST_CASE(console_version_can_be_quit_by_keys)
{
  // Ctrl+D (Ctrl+Z and Enter on Windows) ends the input
  std::istringstream no_input;
  std::streambuf * const original{std::cin.rdbuf(no_input.rdbuf())};
  Terminal terminal;
  terminal.SetSilent(true);
  BOOST_CHECK_THROW(terminal.SlotRequestInput( { 0, 1 } ), InputEnded);
  std::cin.rdbuf(original);
  std::cin.clear();
  const std::string code{Read("Console/main.cpp")};
  BOOST_CHECK(Contains(code, "catch (const InputEnded&)"));
  // Ctrl+C stops any program that does not handle that signal itself
  BOOST_CHECK(!Contains(code, "signal"));
}

/// Tests R3.6: Text is wrapped at 80 characters per line. The online console version wraps at the
/// width of the screen instead, if that is narrower
BOOST_AUTO_TEST_CASE(text_is_wrapped)
{
  BOOST_CHECK_EQUAL(GetDefaultNumberOfCharsPerLine(), 80);
  BOOST_CHECK_EQUAL(Terminal().GetNumberOfCharsPerLine(), 80);
  // Online, the web page wraps the text
  const std::regex online(
    "GetNumberOfCharsPerLine\\(\\) const noexcept\\s+\\{\\s+#ifdef __EMSCRIPTEN__[^#]*return 2000000000;"
  );
  BOOST_CHECK(std::regex_search(Read("Classes/terminal.cpp"), online));
  const std::string web_page{Read("Web/game.html")};
  BOOST_CHECK(Contains(web_page, "white-space: pre-wrap;"));
  BOOST_CHECK(Contains(web_page, "max-width: 80ch;"));
}

/// Tests R3.7: Text on the console appears character by character, except in the online console
/// version, where it is shown at once
BOOST_AUTO_TEST_CASE(text_appears_by_character)
{
  const std::regex waits(
    "defined\\(__EMSCRIPTEN__\\)[^#]*m_wait_character_secs\\{0\\.0\\}[\\s\\S]*"
    "#else\\s+m_wait_character_secs\\{0\\.05\\}"
  );
  BOOST_CHECK(std::regex_search(Read("Classes/terminal.cpp"), waits));
}

/// Tests R3.8: The desktop version always shows the condition, skill, luck, gold, provisions and items
/// of the player
/// Tests R3.9: The desktop version plays background music in a loop
/// Tests R3.10: The desktop version is closed by pressing Escape, except online
BOOST_AUTO_TEST_CASE(desktop_version_shows_the_player)
{
  const std::string code{Read("QtClasses/qtgamedialog.cpp")};
  for (const std::string text: {
    "ui->label_condition->setText", "ui->label_skill->setText", "ui->label_luck->setText",
    "ui->label_gold->setText", "ui->label_provisions->setText", "ui->list_items->addItem",
    "setPlaybackMode(QMediaPlaylist::Loop)" }
  )
  {
    BOOST_CHECK_MESSAGE(Contains(code, text), text);
  }
  const std::regex closes(
    "Qt::Key_Escape\\)\\s+\\{[^#]*#if !defined\\(__EMSCRIPTEN__\\)\\s+close\\(\\);"
  );
  BOOST_CHECK(std::regex_search(code, closes));
  // Online, the web page plays the music
  BOOST_CHECK(Contains(Read("Web/desktop.html"), "<audio id=\"music\" loop"));
}

/// Tests R3.12: The online console version can also be played at itch.io. A CI script uploads each new
/// version to there
BOOST_AUTO_TEST_CASE(online_console_version_is_at_itch)
{
  const std::string script{Read(".github/workflows/create_zensical_website.yaml")};
  BOOST_CHECK(Contains(script, "cp site/play/game.html itch/index.html"));
  BOOST_CHECK(Contains(script, "richelbilderbeek/city-of-thieves:html5"));
  for (const std::string page: { "docs/README.md", "docs/play.md", "docs/download.md" })
  {
    BOOST_CHECK_MESSAGE(Contains(Read(page), "https://richelbilderbeek.itch.io/city-of-thieves"), page);
  }
}

/// Tests R3.13: Each version of the game at itch.io has a devlog, both there and on this website
BOOST_AUTO_TEST_CASE(devlogs_are_on_the_website)
{
  const std::string index{Read("docs/devlogs/README.md")};
  const std::string navigation{Read("zensical.toml")};
  BOOST_CHECK(Contains(index, "https://richelbilderbeek.itch.io/city-of-thieves/devlog"));
  int n_devlogs{0};
  for (const auto& file: std::filesystem::directory_iterator("docs/devlogs"))
  {
    const std::string filename{file.path().filename().string()};
    if (file.path().extension() != ".md" || filename == "README.md") { continue; }
    ++n_devlogs;
    BOOST_CHECK_MESSAGE(Contains(navigation, "\"devlogs/" + filename + "\""), filename);
    // The index shows the date and version of each devlog
    const std::string devlog{Read(file.path().string())};
    const auto dates = FindAll(devlog, "\n- Date: ([0-9-]{10})\n");
    const auto versions = FindAll(devlog, "\n- Version: `([0-9a-f]{7})`\n");
    BOOST_REQUIRE_MESSAGE(dates.size() == 1 && versions.size() == 1, filename);
    const std::regex row(
      "\\| " + dates[0] + " \\| \\[[^\n]*\\]\\(" + filename + "\\) \\| `" + versions[0] + "` \\|"
    );
    BOOST_CHECK_MESSAGE(std::regex_search(index, row), filename);
  }
  BOOST_CHECK(n_devlogs >= 3);
}

/// Tests R3.14: The website, the online console version and the page at itch.io have the same theme:
/// green text on a black screen
BOOST_AUTO_TEST_CASE(website_and_online_console_version_have_the_same_theme)
{
  // The theme of the page at itch.io can only be set by hand
  const std::string website{Read("docs/stylesheets/text_adventure.css")};
  const std::string game{Read("Web/game.html")};
  for (const std::string color: {
    "--phosphor_green: #33ff33;", "--dim_green: #1fa31f;", "--dark_green: #0b3d0b;",
    "--bone: #e8dcc0;", "--terminal_black: #000000;" }
  )
  {
    BOOST_CHECK_MESSAGE(Contains(website, color), color);
    BOOST_CHECK_MESSAGE(Contains(game, color), color);
  }
}

/// Tests R3.15: The downloads are the latest version, or the website shows which version these are
BOOST_AUTO_TEST_CASE(website_shows_the_versions_of_the_downloads)
{
  const std::string page{Read("docs/download.md")};
  BOOST_REQUIRE(Contains(page, "| System | Version | Download |\n| --- | --- | --- |\n"));
  const auto rows = FindAll(page, "\n(\\|[^\n]*\\|)(?=\n)");
  const auto versions = FindAll(page, "\n\\| [^|\n]+ \\| (Latest|1\\.[0-9]+) \\| [^|\n]+ \\|(?=\n)");
  // All rows have a version, except for the two rows of the header
  BOOST_CHECK(versions.size() >= 4);
  BOOST_CHECK_EQUAL(versions.size() + 2, rows.size());
}

/// Tests R3.16: The game provides a Singularity container for its console version, so that it can be
/// played on HPC clusters. It is hosted on the GitHub Container Registry
BOOST_AUTO_TEST_CASE(singularity_container_is_at_the_github_container_registry)
{
  const std::string recipe{Read("Singularity")};
  BOOST_CHECK(Contains(recipe, "make console"));
  BOOST_CHECK(Contains(recipe, "exec /usr/local/bin/CityOfThievesConsole"));

  // The CI script builds the container, plays the game in it and uploads it
  const std::string script{Read(".github/workflows/create_singularity_container.yaml")};
  const auto build = script.find("singularity build city_of_thieves.sif Singularity");
  const auto play = script.find("./scripts/test_singularity_container.sh city_of_thieves.sif");
  const auto upload = script.find("singularity push city_of_thieves.sif oras://ghcr.io/");
  BOOST_REQUIRE(upload != std::string::npos);
  BOOST_CHECK(build < play);
  BOOST_CHECK(play < upload);

  // The website shows how to download it
  BOOST_CHECK(Contains(Read("docs/download.md"),
    "singularity pull oras://ghcr.io/richelbilderbeek/city_of_thieves:latest"
  ));
  BOOST_CHECK(Contains(Read("docs/download.md"), "HPC clusters"));
}

/// Tests R3.18: The game provides a Docker container for its console version, so that it can be played
/// everywhere
BOOST_AUTO_TEST_CASE(docker_container_is_at_docker_hub)
{
  const std::string recipe{Read("Dockerfile")};
  BOOST_CHECK(Contains(recipe, "RUN make console"));
  BOOST_CHECK(Contains(recipe, "\"/usr/local/bin/CityOfThievesConsole\"]"));

  // The CI script builds the container, plays the game in it and uploads it
  const std::string script{Read(".github/workflows/create_docker_image.yaml")};
  const auto build = script.find("./scripts/build_docker_image.sh");
  const auto play = script.find("./scripts/test_docker_image.sh city_of_thieves");
  const auto upload = script.find("docker push ");
  BOOST_REQUIRE(upload != std::string::npos);
  BOOST_CHECK(build < play);
  BOOST_CHECK(play < upload);

  // It works on both common types of processors
  BOOST_CHECK(Contains(script, "runner: ubuntu-24.04\n"));
  BOOST_CHECK(Contains(script, "runner: ubuntu-24.04-arm\n"));

  // The website shows how to play it
  BOOST_CHECK(Contains(Read("docs/download.md"),
    "docker run --rm --interactive --tty richelbilderbeek314/city_of_thieves"
  ));
}

/// Tests R3.17: When the text of the story is displayed, this is slowed down to reading speed, with the
/// goal to increase immersion
BOOST_AUTO_TEST_CASE(text_is_shown_at_reading_speed)
{
  // The console version waits 0.05 seconds per character
  BOOST_CHECK(Contains(Read("Classes/terminal.cpp"), "m_wait_character_secs{0.05}"));
  BOOST_CHECK(Contains(Read("Classes/terminal.cpp"), "Helper().Wait(m_wait_character_secs);"));

  // The desktop version waits 50 milliseconds per character
  const std::regex desktop("#ifdef NDEBUG\\s+int n_msecs\\{50\\};[\\s\\S]*WaitForKey\\(n_msecs\\)");
  BOOST_CHECK(std::regex_search(Read("QtClasses/qtgamedialog.cpp"), desktop));
}

/// Tests R4.5: Each new game has different dice rolls, except in debug versions
BOOST_AUTO_TEST_CASE(each_new_game_has_different_dice_rolls)
{
  const std::regex seeds(
    "#ifndef NDEBUG[^#]*#else[^#]*std::random_device rd;"
    "[^#]*character_seed\\{static_cast<int>\\(rd\\(\\)\\)\\};"
    "[^#]*game_seed\\{static_cast<int>\\(rd\\(\\)\\)\\};[^#]*#endif"
  );
  BOOST_CHECK(std::regex_search(Read("Classes/menudialog.cpp"), seeds));
}

/// Tests R8.7: The manual uses the same names for the potions as the game
BOOST_AUTO_TEST_CASE(manual_uses_the_names_of_the_potions)
{
  const std::string manual{GetFile("Manual")};
  const std::string story{manual.substr(0, manual.find("DIFFERENCES WITH THE ORIGINAL BOOK"))};
  for (const std::string name: { "dexterity potion", "stamina potion", "luck potion" })
  {
    BOOST_CHECK_MESSAGE(Contains(story, name), name);
  }
  for (const std::string name: { "potion of skill", "potion of strength", "potion of fortune" })
  {
    BOOST_CHECK_MESSAGE(!Contains(story, name), name);
  }
}

/// Tests R12.1: Each chapter of the story is in its own text file, in the `Files` folder
BOOST_AUTO_TEST_CASE(each_chapter_has_its_own_file)
{
  int n_chapters{0};
  for (const auto& number: FindAll(Read("Files/getfile.cpp"), "s == \"([0-9]+)\""))
  {
    BOOST_CHECK_EQUAL(
      GetFile(number).substr(0, 20), Read("Files/" + number + ".txt").substr(0, 20)
    );
    ++n_chapters;
  }
  BOOST_CHECK(n_chapters >= 400);
}

/// Tests R12.10: The places that can be visited more than once are the fourth and fifth floor of Zanbar
/// Bone's tower, the sewers and the pirate ship. No street can be visited twice
BOOST_AUTO_TEST_CASE(some_places_can_be_visited_more_than_once)
{
  const auto leads_to = ReadChapterLinks();
  // Each group of chapters in which the player can go back
  std::set<std::set<int>> groups;
  for (int i = 1; i != 450; ++i)
  {
    const auto reachable = GetReachable(leads_to, i);
    if (reachable.count(i) == 0) { continue; }
    std::set<int> group;
    for (const int j: reachable) { if (GetReachable(leads_to, j).count(i)) { group.insert(j); } }
    groups.insert(group);
  }
  const std::set<std::set<int>> expected{
    // Sewers
    { 2, 28, 82, 92, 104, 118, 144, 166, 174, 265, 272, 303, 356, 377, 390 },
    // Pirate ship
    { 7, 12, 111, 162, 176, 226, 232, 271, 284, 383 },
    // Fourth floor, fifth floor and roof of the tower. The roof is only visited once
    { 65, 94, 96, 106, 122, 158, 163, 185, 193, 197, 207, 214, 231, 234, 277, 286, 297, 301, 314, 319, 352,
      361, 379, 425 },
    // The player stays at the same place: scorpions and goblets
    { 13, 273 },
    { 43, 175, 204, 209, 373 }
  };
  BOOST_CHECK(groups == expected);
}

/// Tests R12.11: Each chapter of the story can be reached
BOOST_AUTO_TEST_CASE(each_chapter_can_be_reached)
{
  const auto leads_to = ReadChapterLinks();
  const auto reachable = GetReachable(leads_to, 1);
  for (const auto& p: leads_to)
  {
    BOOST_CHECK_MESSAGE(p.first == 1 || reachable.count(p.first) == 1, p.first);
  }
}

/// Tests R12.8: Differences with the book are described in the manual
BOOST_AUTO_TEST_CASE(manual_describes_differences)
{
  BOOST_CHECK(Contains(GetFile("Manual"), "DIFFERENCES WITH THE ORIGINAL BOOK"));
}

/// Tests R13.1: The game is written in C++
/// Tests R13.2: All code of the game is covered by tests, i.e. code coverage is 100%
/// Tests R13.4: A CI script checks that the game can be built and that its tests pass
/// Tests R13.5: CI scripts check the Markdown style, the spelling, the links and the Bash style
/// Tests R13.6: A CI script deploys the website, including the online versions of the game
BOOST_AUTO_TEST_CASE(ci_scripts_check_the_repository)
{
  const std::map<std::string, std::vector<std::string>> expected{
    { "check_build", {
      "make console\n", "make desktop", "./Console/CityOfThievesConsoleTest", "--fail-under-line 100" }
    },
    { "check_markdown", { "markdownlint" } },
    { "check_spelling", { "pyspelling" } },
    { "check_links", { "markdown-link-check" } },
    { "check_bash_style", { "shellcheck" } },
    { "check_online_versions", {
      "./scripts/build_web.sh", "./scripts/build_web_desktop.sh", "zensical build",
      "scripts/test_web_versions.py" }
    },
    { "create_zensical_website", { "check_online_versions.yaml", "deploy-pages" } }
  };
  for (const auto& p: expected)
  {
    const std::string script{Read(".github/workflows/" + p.first + ".yaml")};
    for (const auto& text: p.second) { BOOST_CHECK_MESSAGE(Contains(script, text), text); }
  }
  BOOST_CHECK(Contains(Read("Console/CityOfThievesConsole.pro"), "SOURCES += main.cpp"));
}

/// Tests R13.7: The game is developed using Test-Driven Development
BOOST_AUTO_TEST_CASE(contributing_describes_test_driven_development)
{
  BOOST_CHECK(Contains(Read("docs/CONTRIBUTING.md"), "test-driven development"));
}

/// Tests R14.2: The player starts with a shield, as written at page 15 of the book
BOOST_AUTO_TEST_CASE(manual_mentions_the_initial_shield)
{
  BOOST_CHECK(Contains(GetFile("Manual"), "You are armed with Carralif's sword, a shield"));
}

/// Tests R14.8: The city Salamonis is spelled as such, where the map in one edition has 'Salamons'
BOOST_AUTO_TEST_CASE(salamonis_is_spelled_correctly)
{
  for (const auto& file: std::filesystem::directory_iterator("Files"))
  {
    if (file.path().extension() != ".txt") { continue; }
    BOOST_CHECK_MESSAGE(!Contains(Read(file.path().string()), "Salamons"), file.path().string());
  }
}

/// Tests R13.9: The game has a DOI
BOOST_AUTO_TEST_CASE(game_has_a_doi)
{
  const std::string citation{Read("CITATION.cff")};
  const auto dois = FindAll(citation, "\ndoi: (10\\.5281/zenodo\\.[0-9]+)\n");
  BOOST_REQUIRE_EQUAL(dois.size(), 1);
  const std::string link{"https://doi.org/" + dois[0]};
  BOOST_CHECK(Contains(Read("README.md"), link));
  BOOST_CHECK(Contains(Read("docs/README.md"), link));
}

/// Tests R13.10: The game needs a DOI, because it is used in a scientific paper
BOOST_AUTO_TEST_CASE(website_links_to_the_paper_that_uses_the_game)
{
  BOOST_CHECK(Contains(
    Read("docs/README.md"), "https://richelbilderbeek.github.io/article_city_of_thieves"
  ));
}

/// Tests R15.1: The console version can play by itself, using choices from a file
/// Tests R15.5: The simulation uses the same code for the rules as the normal game
BOOST_AUTO_TEST_CASE(simulation_uses_the_game)
{
  BOOST_CHECK(Contains(Read("Console/main.cpp"), "--simulate"));
  BOOST_CHECK(Contains(Read("docs/misc/simulation.md"), "--simulate"));
  BOOST_CHECK(Contains(Read("Classes/simulation.cpp"), "game.DoChapter("));
}

#pragma GCC diagnostic pop
