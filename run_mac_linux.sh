#!/bin/sh
set -e
cd "$(dirname "$0")"
g++ -std=c++17 -O2 -Wall -Wextra -pedantic -Iinclude \
  src/main.cpp src/Expression.cpp src/Integration.cpp src/Examples.cpp src/Results.cpp src/App.cpp src/Tests.cpp \
  -o numerical_integration
./numerical_integration
