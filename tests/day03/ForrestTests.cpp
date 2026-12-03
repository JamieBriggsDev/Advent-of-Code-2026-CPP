
#include <gtest/gtest.h>

#include "../testHelper/TestUtils.h"
#include "day03/Forrest.h"


using namespace aoc;
using namespace std;

TEST(Forest_Tests, ShouldInitializeGrid) {
  // Given
  string rawInput = "#..#\n"
                    "....\n"
                    "....\n"
                    "#..#\n";
  vector<string> input = TestUtils::convertToVector(rawInput);
  // When
  Forrest forrest(input);
  // Then
  ASSERT_EQ(forrest.getVerticalLength(), 4);
  ASSERT_EQ(forrest.getHorizontalLength(), 4);
}

TEST(Forest_Tests, ShouldFindNoSquares) {
  // Given
  string rawInput = "....\n"
                    "....\n"
                    "....\n"
                    "....\n";
  vector<string> input = TestUtils::convertToVector(rawInput);
  // When
  Forrest forrest(input);
  // Then
  ASSERT_EQ(forrest.getTotalSquares(), 0);
}

TEST(Forest_Tests, ShouldFindOneSquareExampleOne) {
  // Given
  string rawInput = "#..#\n"
                    "....\n"
                    "....\n"
                    "#..#\n";
  vector<string> input = TestUtils::convertToVector(rawInput);
  // When
  Forrest forrest(input);
  // Then
  ASSERT_EQ(forrest.getTotalSquares(), 1);
}

TEST(Forest_Tests, ShouldFindOneSquareExampleTwo) {
  // Given
  // When
  Forrest forrest({
    ".#..#",
    ".....",
    ".....",
    ".#..#",
    "....."});
  // Then
  ASSERT_EQ(forrest.getTotalSquares(), 1);
}

TEST(Forest_Tests, ShouldFindOneSquareExampleThree) {
  // Given
  // When
  Forrest forrest({
    "#.###",
    ".##.#",
    "##.##",
    ".#.#.",
    ".##.#"});
  // Then
  ASSERT_EQ(forrest.getTotalSquares(), 1);
}

TEST(Forest_Tests, ShouldFindTwoSquaresExampleOne) {
  // Given
  // When
  Forrest forrest({
    "#..#",
    ".##.",
    ".##.",
    "#..#"});
  // Then
  ASSERT_EQ(forrest.getTotalSquares(), 2);
}

// Skipped example Two

TEST(Forest_Tests, ShouldFindTwoSquaresExampleThree) {
  // Given
  // When
  Forrest forrest({
    "#...#..",
    ".......",
    "..#...#",
    ".......",
    "#...#..",
    ".......",
    "..#...#"});
  // Then
  ASSERT_EQ(forrest.getTotalSquares(), 2);
}


TEST(Forest_Tests, ShouldFindThirtySquaresExample) {
  // Given
  // When
  Forrest forrest({
    "#####",
    "#####",
    "#####",
    "#####",
    "#####"
  });
  // Then
  ASSERT_EQ(forrest.getTotalSquares(), 30);
}
