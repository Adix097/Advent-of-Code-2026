# Advent of Code 2026

Solutions for [Advent of Code 2026](https://adventofcode.com/2026), written in C++.

## Repository layout

Each day's solution lives in its own directory:

```text
day-1/
  solution.cpp
```

Each solution file starts with a sample input in a comment at the very top.

## Build and run

For a C++ compiler such as g++:

```sh
cd day-n
g++ -std=c++14 -Wall -Wextra -pedantic solution.cpp -o solution
./solution
```

The program reads `input.txt` from the current directory. Puzzle input files are
ignored by Git; place your own input file in the corresponding day directory
before running a solution.
