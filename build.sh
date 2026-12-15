#!/bin/sh
set -eu
cd "$(dirname "$0")"
g++ -std=c++17 -O2 -Wall -static-libstdc++ -static-libgcc main.cpp -o mare-alta -l:libSDL2-2.0.so.0 -l:libGL.so.1 -l:libEGL.so.1 -lm
