#include <gtest/gtest.h>
#include <string>

#include "day04/BarcodeInstructionCreator.h"

using namespace aoc;

TEST(BarcodeInstructionCreator_Tests, ShouldReturnSingleInstruction) {
  // Given
  std::string barcode = "r";

  // When
  const auto result = BarcodeInstructionCreator::createInstructions(barcode);

  // Then
  EXPECT_EQ(result.size(), 1);
  EXPECT_EQ(result.front()[0], 'r');
}

TEST(BarcodeInstructionCreator_Tests, ShouldReturnMultipleInstructions) {
  // Given
  std::string barcode = "rg";

  // When
  const auto result = BarcodeInstructionCreator::createInstructions(barcode);

  // Then
  EXPECT_EQ(result.size(), 4);
}

TEST(BarcodeInstructionCreator_Tests, LargerExample) {
  // Given
  std::string barcode = "o??v???y";

  // When
  const auto result = BarcodeInstructionCreator::createInstructions(barcode);

  // Then
  EXPECT_EQ(result.size(), 9828);
}