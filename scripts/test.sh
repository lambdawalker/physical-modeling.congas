#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../Source"
mkdir -p build
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
for name in audio panel; do
  "${CXX:-g++}" -std=c++20 -O2 -I. -Ibuild "tests/$name.cpp" -o "build/$name-test"
  HOME="$work" "build/$name-test"
done
"${CXX:-g++}" -std=c++20 -O3 -I. tools/render.cpp -o build/render
