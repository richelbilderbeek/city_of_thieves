#!/bin/bash
#
# Update the graph of all chapters on the website,
# at docs/misc/graph.dot and docs/misc/graph.svg
#
# Usage, from the repository's root folder, after running the tests,
# which create Graph.dot:
#
#   ./scripts/update_graph.sh
#
# Requires 'dot' (from Graphviz)
set -euo pipefail

if [[ "$PWD" =~ scripts$ ]]; then
  echo "FATAL ERROR."
  echo "Please run the script from the project root."
  echo "Present working directory: $PWD"
  exit 42
fi

mv Graph.dot docs/misc/graph.dot

# In the image, each chapter links to its text file
url="https://github.com/richelbilderbeek/city_of_thieves/blob/main/Files"
sed -E "s|^([0-9]+)\\[label=|\\1[URL=\"${url}/\\1.txt\" target=\"_blank\" label=|" docs/misc/graph.dot \
  | dot -Tsvg > docs/misc/graph.svg
rm -f Graph.png
