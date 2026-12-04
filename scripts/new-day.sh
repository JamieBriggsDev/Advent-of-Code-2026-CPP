#!/usr/bin/env bash
# Scaffolds a new Day: solution, test, empty Example Input and (optionally) the Puzzle Input.
#
#   scripts/new-day.sh 3
#
# Puzzle Input download needs your adventofcode.com session cookie, either in the
# AOC_SESSION environment variable or in a git-ignored .aoc-session file at the repo root.
# Downloads are cached (never re-fetched) and never attempted before the puzzle unlocks.
set -euo pipefail

LAST_DAY=12

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

die() { echo "error: $*" >&2; exit 1; }

# shellcheck source=lib/aoc-input.sh
source "$root/scripts/lib/aoc-input.sh"

# The event year lives in CMakeLists.txt (set(AOC_YEAR ...)); change it with scripts/set-year.sh.
[[ -n "$(aoc_year)" ]] || die "couldn't read AOC_YEAR from CMakeLists.txt"

[[ $# -eq 1 && "$1" =~ ^[0-9]+$ ]] || die "usage: scripts/new-day.sh <day 1-$LAST_DAY>"
day=$((10#$1))
(( day >= 1 && day <= LAST_DAY )) || die "day must be 1-$LAST_DAY, got $day"
nn=$(printf '%02d' "$day")

class="Day$nn"
src_dir="$root/cpp/day$nn"
test_dir="$root/tests/day$nn"
example_file="$root/examples/day$nn.txt"

[[ -e "$src_dir" ]] && die "cpp/day$nn already exists; refusing to overwrite"
[[ -e "$test_dir" ]] && die "tests/day$nn already exists; refusing to overwrite"

mkdir -p "$src_dir" "$test_dir" "$root/examples" "$root/input"

cat > "$src_dir/$class.h" <<EOF
#pragma once

#include "harness/Day.h"

namespace aoc {

  class $class final : public Day {
  public:
    Answer partOne(const Input &input) override;
    Answer partTwo(const Input &input) override;
  };

} // namespace aoc
EOF

cat > "$src_dir/$class.cpp" <<EOF
#include "day$nn/$class.h"

namespace aoc {

  Answer $class::partOne([[maybe_unused]] const Input &input) { return "TODO"; }

  Answer $class::partTwo([[maybe_unused]] const Input &input) { return "TODO"; }

  REGISTER_DAY($day, $class)

} // namespace aoc
EOF

cat > "$test_dir/${class}Tests.cpp" <<EOF
#include <gtest/gtest.h>

#include "day$nn/$class.h"
#include "harness/InputFiles.h"

using namespace aoc;

// Paste the Example Input into examples/day$nn.txt (and examples/day$nn-2.txt if Part Two
// has a different example), fill in each expected Answer, then delete the GTEST_SKIP() line.

TEST(${class}_Tests, PartOneExample) {
  GTEST_SKIP() << "Fill in the expected Part One answer, then delete this line";
  const Answer expected = 0; // from the puzzle text
  $class day;
  day.exampleMode = true;
  EXPECT_EQ(day.partOne(loadExampleInput($day, 1)), expected);
}

TEST(${class}_Tests, PartTwoExample) {
  GTEST_SKIP() << "Fill in the expected Part Two answer, then delete this line";
  const Answer expected = 0; // from the puzzle text
  $class day;
  day.exampleMode = true;
  EXPECT_EQ(day.partTwo(loadExampleInput($day, 2)), expected);
}
EOF

[[ -e "$example_file" ]] || : > "$example_file"

echo "Created:"
echo "  cpp/day$nn/$class.h"
echo "  cpp/day$nn/$class.cpp"
echo "  tests/day$nn/${class}Tests.cpp"
echo "  examples/day$nn.txt  (paste the Example Input here)"

# ---- Optional Puzzle Input download ------------------------------------------------------

# A missing session, a locked puzzle or a failed download still leaves the Day scaffolded.
aoc_download_input "$day" || true
