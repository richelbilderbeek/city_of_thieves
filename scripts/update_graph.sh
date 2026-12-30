#!/bin/bash
#
# Update the graph of all chapters on the website,
# at docs/misc/Graph.dot and docs/misc/Graph.svg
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

mv Graph.dot docs/misc/Graph.dot
dot -Tsvg docs/misc/Graph.dot > docs/misc/Graph.svg
rm -f Graph.png
