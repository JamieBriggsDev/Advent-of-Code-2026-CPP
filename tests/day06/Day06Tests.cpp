#include <gtest/gtest.h>

#include "day06/Day06.h"
#include "harness/InputFiles.h"

using namespace aoc;

// Paste the Example Input into examples/day06.txt (and examples/day06-2.txt if Part Two
// has a different example), fill in each expected Answer, then delete the GTEST_SKIP() line.

TEST(Day06_Tests, PartOneExample) {
  const Answer expected = 6; // from the puzzle text
  Day06 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partOne(loadExampleInput(6, 1)), expected);
}

TEST(Day06_Tests, PartTwoExample) {
  GTEST_SKIP() << "Fill in the expected Part Two answer, then delete this line";
  const Answer expected = 0; // from the puzzle text
  Day06 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partTwo(loadExampleInput(6, 2)), expected);
}
