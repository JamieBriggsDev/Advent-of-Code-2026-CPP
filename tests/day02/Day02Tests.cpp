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
  GTEST_SKIP() << "Fill in the expected Part Two answer, then delete this line";
  const Answer expected = 0; // from the puzzle text
  Day02 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partTwo(loadExampleInput(2, 2)), expected);
}
