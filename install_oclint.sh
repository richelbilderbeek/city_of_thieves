#!/bin/bash
#
# Install OCLint, which is used by 'do_oclint.sh'
#
# Usage, from the repository's root folder:
#
#   ./install_oclint.sh
set -euo pipefail

wget --no-verbose https://github.com/oclint/oclint/releases/download/v22.02/oclint-22.02-llvm-13.0.1-x86_64-linux-ubuntu-20.04.tar.gz
tar -zxf oclint-22.02-llvm-13.0.1-x86_64-linux-ubuntu-20.04.tar.gz
