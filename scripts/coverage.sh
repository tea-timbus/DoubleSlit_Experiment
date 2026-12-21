#!/bin/bash
# runs all tests and writes a report that shows which lines of our code they used.
# usage, from the project folder: bash scripts/coverage.sh

# stop at the first command that fails.
set -e

# start clean, so old results cannot end up in the report.
rm -rf build-coverage reports/coverage
mkdir -p reports/coverage

# build with --coverage, which makes the program count every line it runs.
cmake -S . -B build-coverage -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_FLAGS="--coverage" -DDSE_ENABLE_SANITIZERS=OFF
cmake --build build-coverage
ctest --test-dir build-coverage --output-on-failure

# the tool that reads the counts has a different name on macos.
if [ "$(uname)" = "Darwin" ]; then
    GCOV="xcrun llvm-cov gcov"
else
    GCOV="gcov"
fi

# write the report for our own code. fail if less than 99 % of the lines were tested.
gcovr --gcov-executable "$GCOV" --filter maths/ --filter services/ \
      --html-details reports/coverage/index.html --txt - --fail-under-line 99
