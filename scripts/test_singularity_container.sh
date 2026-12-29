#!/bin/bash
#
# Play the console version in the Singularity container:
# view the 'About' screen, then quit
#
# Usage:
#
#   ./scripts/test_singularity_container.sh [container]
#
# For example:
#
#   ./scripts/test_singularity_container.sh city_of_thieves.sif

if [ "$#" -ne 1 ]; then
  echo "ERROR: give the filename of the container"
  exit 1
fi

if ! output=$(printf '5\n6\n' | timeout 300 singularity run "$1"); then
  echo "ERROR: the game did not quit normally"
  exit 1
fi

for text in "City Of Thieves" "Start game" "Ian Livingstone"
do
  if ! grep --quiet --fixed-strings "$text" <<< "$output"; then
    echo "ERROR: the game did not show '$text'"
    echo "$output"
    exit 1
  fi
done

echo "OK: the game can be played in the container"
