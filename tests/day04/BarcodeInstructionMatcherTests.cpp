#include <gtest/gtest.h>

#include <string>
#include "day04/BarcodeInstructionMatcher.h"

using namespace aoc;

TEST(BarcodeInstructionMatcher_Tests, ShouldNotMatchWhenNoMatchingColour) {
  // Given
  std::string input = "r";
  std::string barcode = "g";

  // When
  const auto result = BarcodeInstructionMatcher::matches(input, barcode);

  // Then
  EXPECT_EQ(result, false);
}

TEST(BarcodeInstructionMatcher_Tests, ShouldMatchWhenExact) {
  // Given
  std::string input = "r";
  std::string barcode = "r";

  // When
  const auto result = BarcodeInstructionMatcher::matches(input, barcode);

  // Then
  EXPECT_EQ(result, true);
}

TEST(BarcodeInstructionMatcher_Tests, ShouldMatchWhenRepeatingPattern) {
  // Given
  std::string input = "r";
  std::string barcode = "rr";

  // When
  const auto result = BarcodeInstructionMatcher::matches(input, barcode);

  // Then
  EXPECT_EQ(result, true);
}

TEST(BarcodeInstructionMatcher_Tests, ShouldMatchWhenLongerRepeatingPattern) {
  // Given
  std::string input = "rb";
  std::string barcode = "rbrbrb";

  // When
  const auto result = BarcodeInstructionMatcher::matches(input, barcode);

  // Then
  EXPECT_EQ(result, true);
}

TEST(BarcodeInstructionMatcher_Tests, ShouldMatchWhenLongerRepeatingPatternAndIgnoreWildcard) {
  // Given
  std::string input = "rb";
  std::string barcode = "rb?b?b";

  // When
  const auto result = BarcodeInstructionMatcher::matches(input, barcode);

  // Then
  EXPECT_EQ(result, true);
}


TEST(BarcodeInstructionMatcher_Tests, ExampleOne) {
  // Given
  std::string input = "ovyvo";
  std::string barcode = "o??v???y";

  // When
  const auto result = BarcodeInstructionMatcher::matches(input, barcode);

  // Then
  EXPECT_EQ(result, true);
}

TEST(BarcodeInstructionMatcher_Tests, ExampleTwo) {
  // Given
  std::string input = "vr";
  std::string barcode = "?rv";

  // When
  const auto result = BarcodeInstructionMatcher::matches(input, barcode);

  // Then
  EXPECT_EQ(result, true);
}
