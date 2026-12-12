#include <gtest/gtest.h>

#include "day04/BarcodeInstructionLengthFinder.h"

TEST(BarcodeInstructionLengthFinder_Tests, ShouldTestFirstExample) {

  // When
  const auto actual =
    aoc::BarcodeInstructionLengthFinder::findSmallestLengthPattern(
      "rgbrgbrgbr");

  // Then
  EXPECT_EQ(actual, 3);
}

TEST(BarcodeInstructionLengthFinder_Tests, ShouldTestSecondExample) {

  // When
  const auto actual =
    aoc::BarcodeInstructionLengthFinder::findSmallestLengthPattern("?rv");

  // Then
  EXPECT_EQ(actual, 2);
}


TEST(BarcodeInstructionLengthFinder_Tests, ShouldTestThirdExample) {

  // When
  const auto actual =
    aoc::BarcodeInstructionLengthFinder::findSmallestLengthPattern("o??v???y");

  // Then
  EXPECT_EQ(actual, 5);
}
