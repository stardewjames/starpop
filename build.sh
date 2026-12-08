#!/bin/sh
# Builds the native game executable ./starpop (needs g++ and SDL2 dev files).
set -e
cd "$(dirname "$0")"
g++ -std=c++17 -O2 -Wall -Wextra -o starpop src/main.cpp $(sdl2-config --cflags --libs) -lm
echo "built ./starpop — run it with ./starpop"
