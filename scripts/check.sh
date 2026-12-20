#!/usr/bin/env bash
# The quality gate. Run before every push; CI runs exactly this on Linux.
set -euo pipefail
cd "$(dirname "$0")/.."

find include src tests -name '*.hpp' -o -name '*.cpp' | xargs clang-format --dry-run --Werror
cmake --preset dev && cmake --build --preset dev && ctest --preset dev
cmake --preset tidy && cmake --build --preset tidy
cmake --preset release && cmake --build --preset release && ctest --preset release
python3 scripts/trace.py
echo "All checks passed."
