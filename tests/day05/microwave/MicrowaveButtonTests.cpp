#include <gtest/gtest.h>

#include "day05/microwave/MicrowaveButton.h"


TEST(MicrowaveButton_Tests, AppendButton_ShouldAdjustFromStartState) {
  // Given
  Screen screen;

  // When
  AppendButton appendButton(3);
  appendButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 3);
}

TEST(MicrowaveButton_Tests, AppendButton_ShouldAdjustToEndOfExistingNumber) {
  // Given
  Screen screen;
  screen.setDisplay(3);

  // When
  AppendButton appendButton(3);
  appendButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 33);
}

TEST(MicrowaveButton_Tests, MultiplyButton_ShouldAdjustFromStartState) {
  // Given
  Screen screen;

  // When
  MultiplyButton multiplyButton(3);
  multiplyButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 0);
}

TEST(MicrowaveButton_Tests, MultiplyButton_ShouldAdjustToEndOfExistingNumber) {
  // Given
  Screen screen;
  screen.setDisplay(123);

  // When
  MultiplyButton multiplyButton(11);
  multiplyButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 1353);
}

TEST(MicrowaveButton_Tests, DivideButton_ShouldAdjustFromStartState) {
  // Given
  Screen screen;

  // When
  DivideButton divideButton(7);
  divideButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 0);
}


TEST(MicrowaveButton_Tests, DivideButton_ShouldAdjustOnce) {
  // Given
  Screen screen;
  screen.setDisplay(118);

  // When
  DivideButton divideButton(7);
  divideButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 16);
}

TEST(MicrowaveButton_Tests, DivideButton_ShouldAdjustTwiceAndRoundDown) {
  // Given
  Screen screen;
  screen.setDisplay(118);

  // When
  DivideButton divideButton(7);
  divideButton.process(screen);
  divideButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 2);
}

TEST(MicrowaveButton_Tests, ReplaceButton_ShouldAdjustNothing) {
  // Given
  Screen screen;
  screen.setDisplay(12345789);

  // When
  ReplaceAllButton replaceButton(6, 2);
  replaceButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 12345789);
}

TEST(MicrowaveButton_Tests, ReplaceButton_ShouldReplaceAllInstanced) {
  // Given
  Screen screen;
  screen.setDisplay(101);

  // When
  ReplaceAllButton replaceButton(1, 8);
  replaceButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 808);
}

TEST(MicrowaveButton_Tests, OctalButton_ShouldTurnIntoOcto) {
  // Given
  Screen screen;
  screen.setDisplay(123);

  // When
  OctalButton octalButton;
  octalButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 173);
}

TEST(MicrowaveButton_Tests, OctalButton_ShouldTurnIntoOctoAndStayHexAfterTwoIterations) {
  // Given
  Screen screen;
  screen.setDisplay(123);

  // When
  OctalButton octalButton;
  octalButton.process(screen);
  octalButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 255);
}

TEST(MicrowaveButton_Tests, BackspaceButton_ShouldStayZero) {
  // Given
  Screen screen;

  // When
  BackspaceButton backspaceButton;
  backspaceButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 0);
}

TEST(MicrowaveButton_Tests, BackspaceButton_ShouldBackspaceDowntoZero) {
  // Given
  Screen screen;
  screen.setDisplay(8);

  // When
  BackspaceButton backspaceButton;
  backspaceButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 0);
}

TEST(MicrowaveButton_Tests, BackspaceButton_ShouldBackspaceWhilstKeepingValue) {
  // Given
  Screen screen;
  screen.setDisplay(18);

  // When
  BackspaceButton backspaceButton;
  backspaceButton.process(screen);

  // Then
  EXPECT_EQ(screen.getDisplay(), 1);
}