#!/bin/bash
# Автоматические проверки ЛР2 под AddressSanitizer, LeakSanitizer и UBSan (Linux/WSL)
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
WORK=/tmp/robots_lab2_asan
rm -rf "$WORK" && mkdir -p "$WORK" && cp -r "$ROOT/src" "$ROOT/tests" "$WORK/"
cd "$WORK"
sources=$(ls src/*.cpp | grep -v 'src/main.cpp')
g++ -std=c++17 -g -fsanitize=address,undefined -fno-sanitize-recover=all -Isrc \
	-o tests_asan tests/RequirementsTest.cpp $sources || exit 1
ASAN_OPTIONS=detect_leaks=1 ./tests_asan
