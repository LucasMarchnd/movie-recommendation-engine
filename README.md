# Movie Recommendation Engine

A C-based movie recommendation and analytics engine inspired by the Netflix Prize dataset format.

The project parses large rating files, builds compact binary representations, computes statistics, and recommends movies from user preference inputs.

## Technical Highlights

- Parser for movie rating datasets organized by movie and customer ratings.
- Binary serialization layer for faster reloads.
- Customer and movie statistics generation.
- Recommendation mode based on similar customer behavior.
- Command-line interface with filters for dates, customers, movie IDs, and minimum activity thresholds.
- Doxygen documentation configuration.

## Tech Stack

- C
- Make
- Doxygen
- Valgrind-compatible development workflow

## Repository Structure

```text
.
├── src/
│   ├── *.c                 # Core parser, statistics, binary, and recommendation modules
│   ├── include/            # Public headers
│   ├── tests/              # Test entry point and fixtures
│   ├── bin/                # Local build output directory
│   └── objs/               # Local object output directory
├── config/Doxyfile         # Doxygen configuration
├── data/binary/            # Local binary cache output
├── output/statistics/      # Local statistics output
├── examples/               # Example liked-movies input
├── scripts/                # Utility scripts
├── docs/                   # Documentation entry point / generated API docs
└── Makefile
```

## Dataset

The dataset is not included in this public repository.

Expected local layout:

```text
data/dataset/
├── movie_titles.txt
└── training_set/
    └── mv_*.txt
```

The top-level `Makefile` checks that `training_set` contains the expected number of movie files before running the full workflow.

## Build

Build only the program:

```bash
make prog
```

Build the complete workflow, including dataset checks, tests, documentation, and executable:

```bash
make all
```

The executable is generated at:

```text
src/bin/prog
```

## Usage

Run commands from `src/bin` after building.

Generate statistics:

```bash
./prog -t -f "../../output/statistics" -o "file" -c 2649299,2447529 -l 2004-12-31 -b -e 200
```

Generate recommendations from liked movie IDs:

```bash
./prog -r 18,1737,268,183 -n 14
```

Generate recommendations from an input file:

```bash
./prog -r ../../examples/film_likes.txt -n 14
```

## Notes

Generated binaries, local datasets, statistics output, and generated documentation are ignored. The public version keeps the source code and lightweight examples only.

## Future Improvements

- Replace the nearest-customer heuristic with matrix factorization or embeddings.
- Add parallel parsing for large training sets.
- Provide a small synthetic dataset for CI-friendly tests.
