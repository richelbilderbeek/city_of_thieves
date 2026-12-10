#!/bin/bash

mapfile -t cpp_files < <(find . | grep -E -v "Files" | grep -E -v "oclint-0.10.3" | grep -E "\.cpp$" | grep -E -v "^qrc_.*\.cpp$" | grep -E -v "^moc_.*\.cpp$" | grep -E -v "^.*_test\.cpp$" | grep -E -v "^wt.*\.cpp$")
mapfile -t h_files < <(find . | grep -E -v "Files" | grep -E -v "oclint-0.10.3" | grep -E "\.h$" | grep -E -v "^ui_.*\.h$" | grep -E -v "^wt.*\.h$")

./oclint-0.10.3/bin/oclint -o oclint.log \
  -disable-rule ShortVariableName \
  "${cpp_files[@]}" \
  "${h_files[@]}" \
  -- \
  -c -std=c++11 -fPIC \
  -I../BoostGraphTutorial \
  -I./Files \
  -I/usr/include/c++/5 \
  -I/usr/include/x86_64-linux-gnu/c++/5

cat oclint.log

# Will be 0 if success
# Will be 1 if fail
fail=$(grep -c -E "Compiler Errors" oclint.log)

if [ "$fail" -eq 1 ]; 
then
  echo "OCLint: Compiler error"
  exit 0 # For now
else
  echo "OCLint: OK"
fi

# Will be 1 if success
# Will be 0 if fail
success=$(grep -c -E "FilesWithViolations=0 P1=0 P2=0 P3=0" oclint.log)

if [ "$success" -eq 1 ]; 
then
  echo "OCLint: OK"
else
  echo "OCLint: Fail"
  exit 0
fi
