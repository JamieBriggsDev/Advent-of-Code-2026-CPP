#include <gtest/gtest.h>

#include "day03/Day03.h"
#include "harness/InputFiles.h"

using namespace aoc;

// Paste the Example Input into examples/day03.txt (and examples/day03-2.txt if Part Two
// has a different example), fill in each expected Answer, then delete the GTEST_SKIP() line.

TEST(Day03_Tests, PartOneExample) {
  const Answer expected = 5; // from the puzzle text
  Day03 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partOne(loadExampleInput(3, 1)), expected);
}

TEST(Day03_Tests, PartTwoExample) {
  GTEST_SKIP() << "Fill in the expected Part Two answer, then delete this line";
  const Answer expected = 0; // from the puzzle text
  Day03 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partTwo(loadExampleInput(3, 2)), expected);
}
