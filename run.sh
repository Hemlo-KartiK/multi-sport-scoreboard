#!/usr/bin/env bash
set -e
cmake -G "Unix Makefiles" -B build
cmake --build build
./build/scoreboard
