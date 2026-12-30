#!/bin/bash
#
# Play the console version in the Docker image:
# view the 'About' screen, then quit.
# After that, check that Ctrl+C quits the game
#
# Usage:
#
#   ./scripts/test_docker_image.sh [image]
#
# For example:
#
#   ./scripts/test_docker_image.sh city_of_thieves

if [ "$#" -ne 1 ]; then
  echo "ERROR: give the name of the image"
  exit 1
fi

if ! output=$(printf '5\n6\n' | timeout 300 docker run --rm --interactive "$1"); then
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

# Ctrl+C sends the signal SIGINT
container=$(docker run --detach --rm --interactive --tty "$1")
sleep 3
docker kill --signal SIGINT "$container" > /dev/null
sleep 3
if [ -n "$(docker ps --quiet --no-trunc --filter "id=$container")" ]; then
  echo "ERROR: Ctrl+C does not quit the game"
  docker kill "$container" > /dev/null
  exit 1
fi

echo "OK: the game can be played in the Docker image"
