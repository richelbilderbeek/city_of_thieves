#include "terminal.h"
#include "menudialog.h"
#include "simulation.h"
#include "speedprofile.h"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

int main(int argc, char* argv[])
{
  const std::vector<std::string> arguments(argv + 1, argv + argc);
  try
  {
    if (!arguments.empty())
    {
      if (arguments[0] == "--profile")
      {
        const int n_games{1000};
        std::cout << SummarizeChapterDurations(MeasureChapterDurations(n_games));
        return 0;
      }
      if (arguments[0] != "--simulate")
      {
        std::cerr << "ERROR: unknown argument '" << arguments[0] << "'\n";
        return 1;
      }
      Simulate( { arguments.begin() + 1, arguments.end() } );
      return 0;
    }
    Terminal dialog;
    MenuDialog menu;
    menu.SetObserver(&dialog);
    menu.Execute();
  }
  catch (const InputEnded&)
  {
    // The player quits the game
    std::cout << std::endl;
    return 0;
  }
  catch (std::logic_error& e)
  {
    std::cerr << e.what() << std::endl;
    return 1;
  }
  catch (std::runtime_error& e)
  {
    std::cerr << e.what() << std::endl;
    return 1;
  }
}
