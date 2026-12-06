#include <gtest/gtest.h>

#include "day05/Day05.h"
#include "harness/InputFiles.h"

using namespace aoc;

// Paste the Example Input into examples/day05.txt (and examples/day05-2.txt if Part Two
// has a different example), fill in each expected Answer, then delete the GTEST_SKIP() line.

TEST(Day05_Tests, PartOneExample) {
  GTEST_SKIP() << "Fill in the expected Part One answer, then delete this line";
  const Answer expected = 0; // from the puzzle text
  Day05 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partOne(loadExampleInput(5, 1)), expected);
}

TEST(Day05_Tests, PartTwoExample) {
  GTEST_SKIP() << "Fill in the expected Part Two answer, then delete this line";
  const Answer expected = 0; // from the puzzle text
  Day05 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partTwo(loadExampleInput(5, 2)), expected);
}
