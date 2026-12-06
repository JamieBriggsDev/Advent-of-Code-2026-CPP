#include <gtest/gtest.h>

#include "day06/Light.h"

using namespace aoc;

TEST(Light_Tests, ShouldInitialiseLight) {
  // Given
  std::vector<Light*> empty = {};
  auto one = new Light(1, empty);
  std::vector<Light*> connection = {one};
  auto two = new Light(2, connection);

  // Then
  EXPECT_EQ(one->getAllConnectedLights().size(), 1);
  EXPECT_EQ(one->getAllConnectedLights().contains(two), true);
  
  EXPECT_EQ(two->getAllConnectedLights().size(), 1);
  EXPECT_EQ(two->getAllConnectedLights().contains(one), true);
}

TEST(Light_Tests, ShouldInitialiseMultipleLightsWithoutDuplication) {
  // Given
  std::vector<Light*> onesConnections = {};
  auto one = new Light(1, onesConnections);
  
  std::vector<Light*> twosConnections = {one};
  auto two = new Light(2, twosConnections);

  std::vector<Light*> threesConnections = { two};
  auto three = new Light(3, threesConnections);

  // Then
  EXPECT_EQ(one->getAllConnectedLights().size(), 1);
  EXPECT_EQ(one->getAllConnectedLights().contains(two), true);
  EXPECT_EQ(one->getAllConnectedLights().contains(three), false);
  
  EXPECT_EQ(two->getAllConnectedLights().size(), 2);
  EXPECT_EQ(two->getAllConnectedLights().contains(one), true);
  EXPECT_EQ(two->getAllConnectedLights().contains(three), true);


  EXPECT_EQ(three->getAllConnectedLights().size(), 1);
  EXPECT_EQ(three->getAllConnectedLights().contains(one), false);
  EXPECT_EQ(three->getAllConnectedLights().contains(two), true);
}
