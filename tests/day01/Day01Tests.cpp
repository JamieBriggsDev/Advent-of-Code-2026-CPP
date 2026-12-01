#include <gtest/gtest.h>

#include "day01/Day01.h"
#include "harness/InputFiles.h"

using namespace aoc;

// Paste the Example Input into examples/day01.txt (and examples/day01-2.txt if Part Two
// has a different example), fill in each expected Answer, then delete the GTEST_SKIP() line.

TEST(Day01_Tests, PartOneExample) {
  GTEST_SKIP() << "Fill in the expected Part One answer, then delete this line";
  const Answer expected = 0; // from the puzzle text
  Day01 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partOne(loadExampleInput(1, 1)), expected);
}

TEST(Day01_Tests, PartTwoExample) {
  GTEST_SKIP() << "Fill in the expected Part Two answer, then delete this line";
  const Answer expected = 0; // from the puzzle text
  Day01 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partTwo(loadExampleInput(1, 2)), expected);
}
