#!/bin/bash
#
# Check the code of the game with OCLint.
# Gives an error if OCLint finds a problem or if it cannot read the code
#
# Usage, from the repository's root folder:
#
#   ./install_oclint.sh
#   make console desktop
#   ./do_oclint.sh
#
# 'make' creates files that are needed to read the code.
set -euo pipefail

mapfile -t cpp_files < <(git ls-files 'Classes/*.cpp' 'Console/main.cpp' 'Desktop/*.cpp' 'QtClasses/*.cpp')

# These rules are about style, not about problems in the code:
#
# - The size and complexity of functions: some functions
#   are long lists of chapters or items
# - The length of names and lines
# - The use of static data members, 'if (!a) {} else {}'
#   and a loop that ends with a 'return'
style_rules=(
  AvoidBranchingStatementAsLastInLoop
  AvoidPrivateStaticMembers
  HighCyclomaticComplexity
  HighNPathComplexity
  HighNcssMethod
  InvertedLogic
  LongLine
  LongMethod
  LongVariableName
  ShortVariableName
)
disable_style_rules=()
for rule in "${style_rules[@]}"; do
  disable_style_rules+=("-disable-rule" "${rule}")
done

read -r -a qt_flags <<< "$(pkg-config --cflags Qt5Widgets Qt5Multimedia | sed 's/-I/-isystem /g')"

if ./oclint-22.02/bin/oclint \
  "${disable_style_rules[@]}" \
  -max-priority-1=0 -max-priority-2=0 -max-priority-3=0 \
  "${cpp_files[@]}" \
  -- \
  -c -std=c++17 -fPIC -IClasses -IFiles -IQtClasses -IDesktop -IDesktop/release "${qt_flags[@]}"
then
  echo "OCLint: OK"
else
  echo "OCLint: found a problem, see above"
  exit 1
fi
