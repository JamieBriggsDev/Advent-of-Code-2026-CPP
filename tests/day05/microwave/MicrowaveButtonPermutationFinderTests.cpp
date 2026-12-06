#include <gtest/gtest.h>

#include <memory>
#include <set>
#include <vector>

#include "day05/microwave/MicrowaveButton.h"
#include "day05/microwave/MicrowaveButtonPermutationFinder.h"

namespace {

using Buttons = std::vector<std::unique_ptr<MicrowaveButton>>;
using Sequence = std::vector<MicrowaveButton*>;

// Hands ownership to the vector and returns a pointer for assertions.
MicrowaveButton* add(Buttons& buttons, std::unique_ptr<MicrowaveButton> button) {
  MicrowaveButton* raw = button.get();
  buttons.push_back(std::move(button));
  return raw;
}

}  // namespace

TEST(MicrowaveButtonPermutationFinder_Tests,
     ShouldReturnOnlyTheEmptySequenceWhenMaxLengthIsZero) {
  // Given
  Buttons input;
  add(input, std::make_unique<AppendButton>(2));
  // When
  const auto actual =
    MicrowaveButtonPermutationFinder::findAllPermutations(input, 0);
  // Then
  EXPECT_EQ(actual, std::vector<Sequence>{{}});
}

TEST(MicrowaveButtonPermutationFinder_Tests,
     ShouldReturnOnlyTheEmptySequenceWhenThereAreNoButtons) {
  // Given
  Buttons input;
  // When
  const auto actual =
    MicrowaveButtonPermutationFinder::findAllPermutations(input, 3);
  // Then
  EXPECT_EQ(actual, std::vector<Sequence>{{}});
}

TEST(MicrowaveButtonPermutationFinder_Tests,
     ShouldFindSomePermutationsOfOneButtonType) {
  // Given
  Buttons input;
  auto* two = add(input, std::make_unique<AppendButton>(2));
  // When
  const auto actual =
    MicrowaveButtonPermutationFinder::findAllPermutations(input, 3);
  // Then
  const std::vector<Sequence> expected = {
    {}, {two}, {two, two}, {two, two, two}};
  EXPECT_EQ(actual, expected);
}

TEST(MicrowaveButtonPermutationFinder_Tests,
     ShouldListShorterSequencesFirstInInputOrder) {
  // Given
  Buttons input;
  auto* append = add(input, std::make_unique<AppendButton>(1));
  auto* multiply = add(input, std::make_unique<MultiplyButton>(2));
  auto* backspace = add(input, std::make_unique<BackspaceButton>());
  // When
  const auto actual =
    MicrowaveButtonPermutationFinder::findAllPermutations(input, 3);
  // Then
  ASSERT_EQ(actual.size(), 40u);  // 1 + 3 + 9 + 27
  EXPECT_EQ(actual[0], Sequence{});
  EXPECT_EQ(actual[1], Sequence{append});
  EXPECT_EQ(actual[2], Sequence{multiply});
  EXPECT_EQ(actual[3], Sequence{backspace});
  EXPECT_EQ(actual[4], (Sequence{append, append}));
  EXPECT_EQ(actual[5], (Sequence{append, multiply}));
  EXPECT_EQ(actual[13], (Sequence{append, append, append}));
  EXPECT_EQ(actual.back(), (Sequence{backspace, backspace, backspace}));
}

TEST(MicrowaveButtonPermutationFinder_Tests,
     ShouldNotProduceDuplicateSequences) {
  // Given
  Buttons input;
  add(input, std::make_unique<AppendButton>(1));
  add(input, std::make_unique<OctalButton>());
  add(input, std::make_unique<DivideButton>(2));
  // When
  const auto actual =
    MicrowaveButtonPermutationFinder::findAllPermutations(input, 3);
  // Then
  const std::set<Sequence> unique(actual.begin(), actual.end());
  EXPECT_EQ(unique.size(), actual.size());
}