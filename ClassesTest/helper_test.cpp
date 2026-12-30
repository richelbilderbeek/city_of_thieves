#include "helper.h"

#include <memory>
#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

#include "ai.h"
#include "chapter.h"
#include "dice.h"
#include "game.h"
#include "item.h"

// Boost.Test does not play well with -Weffc++
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include <boost/test/unit_test.hpp>

BOOST_AUTO_TEST_CASE(test_helper)
{
  const Helper h;
  {
    const std::vector<std::string> original = { "AB" };
    const std::vector<std::string> result = h.StripFirstChar(original);
    const std::vector<std::string> expected = { "B" };
    assert(result == expected);
  }
  {
    const std::vector<std::string> original = { "AB", "CDEF" };
    const std::vector<std::string> result = h.StripFirstChar(original);
    const std::vector<std::string> expected = { "B", "CDEF" };
    assert(result == expected);
  }
  {
    assert(!h.IsInt("2+fire"));
  }
  const bool test_timer{false};
  if (test_timer)
  {
    {
      for (int i=0; i!=10; ++i)
      {
        h.Wait(0.1);
      }
      for (int i=0; i!=3; ++i)
      {
        h.Wait(1.0);
      }
    }
  }
  {
    assert(h.StrToLines("Hello",5) == "Hello");
    assert(h.StrToLines("Hello World",5) == "Hello\nWorld");
    assert(h.StrToLines("Hi to you",5) == "Hi to\nyou");
    assert(h.StrToLines("Hi to you again",5) == "Hi to\nyou\nagain");
    assert(h.StrToLines("Toolong",4) == "Tool\nong");
    assert(h.StrToLines("[7] Solve game",80) == "[7] Solve game");
    assert(h.StrToLines("[6] Create graph",80) == "[6] Create graph");
    assert(h.StrToLines("01\n23\n45",4) == "01\n23\n45");
    {
      const std::string s{"The walk to Port Blacksand takes you west some fifty miles"};
      const std::string t{"The walk to Port Blacksand takes\nyou west some fifty miles"};
      assert(h.StrToLines(s,32) == t);
    }
    {
      const std::string s{
        " * Can create graph (in debug mode)\n"
        " * Graph shows vital items in double circle\n"
      };
      assert(h.StrToLines(s,78) == s);
    }
  }
}

/// Tests R17.2: The game provides an overview of all the chapters as a graph, which is also displayed
/// on the website
BOOST_AUTO_TEST_CASE(graph_of_all_chapters_is_on_the_website)
{
  const auto read = [](const std::string& filename)
  {
    std::ifstream file(filename);
    std::stringstream s;
    s << file.rdbuf();
    return s.str();
  };
  Helper().CreateGraph();
  const std::string graph{read("Graph.dot")};
  const std::string image{read("docs/misc/graph.svg")};
  for (int i = 1; i != 401; ++i)
  {
    BOOST_CHECK(graph.find("\n" + std::to_string(i) + "[label=") != std::string::npos);
    BOOST_CHECK(image.find("<title>" + std::to_string(i) + "</title>") != std::string::npos);
  }
  // If this fails, the graph has changed: run ./scripts/update_graph.sh
  BOOST_CHECK(graph == read("docs/misc/graph.dot"));
  BOOST_CHECK(read("docs/misc/graph.md").find("(graph.svg)") != std::string::npos);
  BOOST_CHECK(read("zensical.toml").find("misc/graph.md") != std::string::npos);
}
#pragma GCC diagnostic pop
