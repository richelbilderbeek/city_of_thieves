#!/bin/bash
#
# Create the 'Run-time speed profile' page of the website,
# docs/misc/runtime_speed_profile.md
#
# To keep the history of the run-time speed, first put the history
# of the website at build/profile/runtime_speed_profiles.csv
#
# Usage, from the repository's root folder:
#
#   ./scripts/create_runtime_speed_profile.sh
#
# Requires 'g++', 'gprof', 'dot' (from Graphviz),
# and the Python packages 'gprof2dot' and 'matplotlib'
set -euo pipefail

if [[ "$PWD" =~ scripts$ ]]; then
  echo "FATAL ERROR."
  echo "Please run the script from the project root."
  echo "Present working directory: $PWD"
  echo " "
  echo "Tip: like this"
  echo " "
  echo "  ./scripts/create_runtime_speed_profile.sh"
  echo " "
  exit 42
fi

mkdir -p build/profile

# Convert the text files to C++ functions
(cd Files && ./FilesToFunctions.sh)

# Collect the source files
# shellcheck disable=SC2016
classes_sources=$(grep -o '\$\$PWD/[A-Za-z0-9_]*\.cpp' Classes/CityOfThievesConsole.pri | sed 's|\$\$PWD|Classes|')
# shellcheck disable=SC2016
files_sources=$(grep -o '\$\$PWD/[A-Za-z0-9_]*\.cpp' Files/Files.pri | sed 's|\$\$PWD|Files|')

# One release build to measure the time, one to measure the functions with gprof,
# as gprof makes the game slower.
# gprof ignores the functions that the compiler splits or copies
# (such as 'f.part.0' and 'f.cold') and counts these as another function,
# hence that is turned off
build() {
  # shellcheck disable=SC2086
  g++ -std=c++17 -O2 -DNDEBUG "$@" -IClasses -IFiles Console/main.cpp ${classes_sources} ${files_sources}
}
build -o build/profile/city_of_thieves &
build -pg -no-pie -static-libstdc++ -fno-inline-functions \
  -fno-partial-inlining -fno-ipa-icf -fno-ipa-sra -fno-ipa-cp -fno-reorder-blocks-and-partition \
  -o build/profile/city_of_thieves_gprof
wait $!

build/profile/city_of_thieves --profile | tee build/profile/chapters.txt
(cd build/profile && ./city_of_thieves_gprof --profile > /dev/null)
gprof build/profile/city_of_thieves_gprof build/profile/gmon.out > build/profile/gprof.log

python3 scripts/create_runtime_speed_profile_page.py
python3 scripts/create_runtime_speed_profile_plot.py
