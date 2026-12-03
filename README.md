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

Run a day's solution from the repository root with `make day-n`, for example:

```sh
make day-3
```

This compiles `day-n/solution.cpp`, runs it with `day-n` as the working
directory, and removes the temporary executable afterward. Set `CXX` to use a
different C++ compiler. Each program reads `input.txt` from its day directory.
Puzzle input files are ignored by Git; place your own input file in the
corresponding day directory before running a solution.
