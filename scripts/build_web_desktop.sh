#!/bin/bash
#
# Build the online (WebAssembly) version of the desktop version
# of City of Thieves, using Qt for WebAssembly and Emscripten.
#
# Usage, from the repository's root folder:
#
#   ./scripts/build_web_desktop.sh
#
# Requires 'qmake' (from Qt for WebAssembly) and
# 'em++' (from Emscripten) to be in the PATH.
# Writes the game to 'docs/play/desktop/', so that the Zensical website
# can serve it.
set -euo pipefail

if [[ "$PWD" =~ scripts$ ]]; then
  echo "FATAL ERROR."
  echo "Please run the script from the project root."
  echo "Present working directory: $PWD"
  echo " "
  echo "Tip: like this"
  echo " "
  echo "  ./scripts/build_web_desktop.sh"
  echo " "
  exit 42
fi

build_folder="build_web_desktop"
output_folder="docs/play/desktop"
mkdir -p "${build_folder}" "${output_folder}"

# Convert the text files to C++ functions
(cd Files && ./FilesToFunctions.sh)

(
  cd "${build_folder}"
  qmake ../Desktop/CityOfThievesDesktop.pro
  make --silent -j "$(nproc)"
)

cp \
  "${build_folder}/CityOfThievesDesktop.js" \
  "${build_folder}/CityOfThievesDesktop.wasm" \
  "${build_folder}/qtloader.js" \
  "${output_folder}/"
cp QtClasses/intro_theme.ogg QtClasses/intro_theme.m4a "${output_folder}/"
cp Web/desktop.html "${output_folder}/index.html"

echo "Online version of the desktop version built in '${output_folder}'"
