#include <gtest/gtest.h>

#include "day05/Day05.h"
#include "harness/InputFiles.h"

using namespace aoc;

// Paste the Example Input into examples/day05.txt (and examples/day05-2.txt if Part Two
// has a different example), fill in each expected Answer, then delete the GTEST_SKIP() line.

TEST(Day05_Tests, PartOneExample) {
  const Answer expected = 4268; // from the puzzle text
  Day05 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partOne(loadExampleInput(5, 1)), expected);
}

TEST(Day05_Tests, PartTwoExample) {
  const Answer expected = 35332647; // from the puzzle text
  Day05 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partTwo(loadExampleInput(5, 2)), expected);
}
