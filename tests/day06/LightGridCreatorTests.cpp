#include <gtest/gtest.h>

#include "day06/LightGridCreator.h"

using namespace aoc;

TEST(LightGridCreator_Tests, ShouldCreateALine) {
  // Given
  std::vector<Light *> onesConnections = {};
  auto one = new Light(1,  onesConnections);

  std::vector<Light *> twosConnections = {one};
  auto two = new Light(2, twosConnections);

  std::vector<Light *> threesConnections = { two};
  auto three = new Light(3, threesConnections);

  std::set<Light*> input = {one, two, three};

  // When
  const auto actual = LightGridCreator::createGrid(input);

  // Then
  EXPECT_EQ(actual[0][0], one);
  EXPECT_EQ(actual[0][1], two);
  EXPECT_EQ(actual[0][2], three);
}

TEST(LightGridCreator_Tests, ShouldCreateSmallGrid) {
  // Given
  // 1 2 3
  // 4 5 6
  std::vector<Light *> onesConnections = {};
  auto one = new Light(1, onesConnections);

  std::vector<Light *> twosConnections = {one};
  auto two = new Light(2, twosConnections);

  std::vector<Light *> threesConnections = { two};
  auto three = new Light(3, threesConnections);

  std::vector<Light *> foursConnections = {one };
  auto four = new Light(4, foursConnections);

  std::vector<Light *> fivesConnections = {four, two};
  auto five = new Light(5, fivesConnections);

  std::vector<Light *> sixesConnections = { five, three};
  auto six = new Light(6, sixesConnections);

  std::set<Light*> input = {one, two, three, four, five, six};

  // When
  const auto actual = LightGridCreator::createGrid(input);

  // Then
  EXPECT_EQ(actual[0][0], one);
  EXPECT_EQ(actual[0][1], two);
  EXPECT_EQ(actual[0][2], three);
  EXPECT_EQ(actual[1][0], four);
  EXPECT_EQ(actual[2][1], five);
  EXPECT_EQ(actual[3][2], six);
}

