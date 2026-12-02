#include <gtest/gtest.h>

#include "day02/Day02.h"
#include "harness/InputFiles.h"

using namespace aoc;

// Paste the Example Input into examples/day02.txt (and examples/day02-2.txt if Part Two
// has a different example), fill in each expected Answer, then delete the GTEST_SKIP() line.

TEST(Day02_Tests, PartOneExample) {
  const Answer expected = 16; // from the puzzle text
  Day02 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partOne(loadExampleInput(2, 1)), expected);
}

TEST(Day02_Tests, PartTwoExample) {
  const Answer expected = 32; // from the puzzle text
  Day02 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partTwo(loadExampleInput(2, 2)), expected);
}
