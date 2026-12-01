# Advent of Code 2026

My C++26 solutions to [Advent of Code 2026](https://adventofcode.com/2026).

## Requirements

- GCC 16+ (or another compiler with C++26 support)
- CMake 3.30+ and Ninja
- googletest is downloaded automatically by CMake; nothing to install.

## Starting a new day

```shell
scripts/new-day.sh 3
```

This creates:

| File | What to do with it |
|---|---|
| `cpp/day03/Day03.h`, `Day03.cpp` | Write the solution in `partOne` / `partTwo` |
| `tests/day03/Day03Tests.cpp` | Fill in the expected Example answers, delete the `GTEST_SKIP()` lines |
| `examples/day03.txt` | Paste the Example Input from the puzzle text |
| `input/day03.txt` | Your Puzzle Input, downloaded automatically if a session is set up (see below) |

The Day registers itself with `REGISTER_DAY(3, Day03)`, so nothing else needs editing. **You never edit
any `CMakeLists.txt`**: every `.cpp` under `cpp/` and `tests/` is picked up on the next build.

If Part Two's example differs from Part One's, put it in `examples/day03-2.txt`; it's used for Part Two
automatically.

### Downloading Puzzle Input automatically (optional, one-off setup)

1. Log in at [adventofcode.com](https://adventofcode.com).
2. Open DevTools (F12) → **Application** (Chrome) / **Storage** (Firefox) → **Cookies** →
   `https://adventofcode.com`, and copy the value of the `session` cookie.
3. Save it in the repo root: `echo '<value>' > .aoc-session` (git-ignored), or export `AOC_SESSION`.

The cookie lasts roughly a month, so this is once per season. If it expires the script says so and still
scaffolds the Day. Downloads are cached, never re-fetched, and never attempted before the puzzle unlocks.

Without a session, paste your input into `input/dayNN.txt` yourself. **Puzzle Inputs are never
committed**: Advent of Code asks that they aren't shared.

## Writing a Day

```cpp
Answer Day03::partOne(const Input &input) {
  long long total = 0;
  for (const auto &line : input.lines()) { /* ... */ }
  return total;                       // any integer or string
}
```

- `input.lines()`: every line
- `input.blocks()`: groups of lines separated by blank lines
- `input.text()`: the whole thing as one string
- `exampleMode`: `true` when running against Example Input, for puzzles whose constants differ (e.g. grid size)

Reusable helpers (`Pair`, `Grid`, `Orientation`, `Range`) live in `cpp/core/` under `aoc::core`.

## Running

```shell
cmake --preset release            # once (or debug)
cmake --build --preset release

./build/release/aoc2026                 # highest registered Day, both parts, Puzzle Input
./build/release/aoc2026 3               # Day 3
./build/release/aoc2026 3 --example     # Day 3 against its Example Input
./build/release/aoc2026 3 --part 2      # Part Two only
./build/release/aoc2026 --all           # every registered Day
./build/release/aoc2026 --help
```

Paths are resolved from the project root, so the binary works from any directory.

## Testing

```shell
ctest --preset release
```

Tests run against Example Input only, so they pass on any machine (and in CI).

## VSCode

Open the folder and install the recommended extensions when prompted (CMake Tools, clangd, CodeLLDB).

- **F5 → "Run Day"**: asks for the day and Puzzle/Example Input, builds, and runs under the debugger.
- **F5 → "Run current Day"**: runs the Day whose `dayNN` folder the open file is in.
- **Testing sidebar**: every test, with run and debug buttons.
- **Terminal → Run Task → "aoc: new day"**: runs the scaffold script.

clangd reads `compile_commands.json`, which CMake Tools copies to the repo root after configuring.

## CLion

Open the folder; CLion imports the `debug` / `release` profiles from `CMakePresets.json`.

## Project layout

```
cpp/harness/   Day, Answer, Input, CLI: the plumbing
cpp/core/      reusable puzzle helpers
cpp/dayNN/     one folder per Day
tests/         googletest tests, mirroring cpp/
examples/      Example Inputs (committed)
input/         Puzzle Inputs (git-ignored)
scripts/       new-day.sh
```

## Days

| Day | Part One | Part Two |
|---|---|---|
| [Day 1](https://adventofcode.com/2026/day/1) | | |
| [Day 2](https://adventofcode.com/2026/day/2) | | |
| [Day 3](https://adventofcode.com/2026/day/3) | | |
| [Day 4](https://adventofcode.com/2026/day/4) | | |
| [Day 5](https://adventofcode.com/2026/day/5) | | |
| [Day 6](https://adventofcode.com/2026/day/6) | | |
| [Day 7](https://adventofcode.com/2026/day/7) | | |
| [Day 8](https://adventofcode.com/2026/day/8) | | |
| [Day 9](https://adventofcode.com/2026/day/9) | | |
| [Day 10](https://adventofcode.com/2026/day/10) | | |
| [Day 11](https://adventofcode.com/2026/day/11) | | |
| [Day 12](https://adventofcode.com/2026/day/12) | | |
