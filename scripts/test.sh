#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../Source"
mkdir -p build
# Only the shared geometry is required for the panel tests.
sed -n '/^namespace cuero/,/^\/\/ One offscreen/{ /^\/\/ One offscreen/!p; }' Scene.hpp >build/mesh.inc
echo '}' >>build/mesh.inc
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
for name in audio panel; do
  "${CXX:-g++}" -std=c++20 -O2 -I. -Ibuild "tests/$name.cpp" -o "build/$name-test"
  HOME="$work" "build/$name-test"
done
"${CXX:-g++}" -std=c++20 -O3 -I. tools/render.cpp -o build/render
