#include <gtest/gtest.h>

#include "day04/Day04.h"
#include "harness/InputFiles.h"

using namespace aoc;

// Paste the Example Input into examples/day04.txt (and examples/day04-2.txt if Part Two
// has a different example), fill in each expected Answer, then delete the GTEST_SKIP() line.

TEST(Day04_Tests, PartOneExample) {
  const Answer expected = 16; // from the puzzle text
  Day04 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partOne(loadExampleInput(4, 1)), expected);
}

TEST(Day04_Tests, PartTwoExample) {  
  const Answer expected = 16; // from the puzzle text
  Day04 day;
  day.exampleMode = true;
  EXPECT_EQ(day.partTwo(loadExampleInput(4, 2)), expected);
}
