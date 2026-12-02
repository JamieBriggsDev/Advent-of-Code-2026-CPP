#include <gtest/gtest.h>
#include <string>

#include "day02/WaypointProgramOptimiser.h"


TEST(WaypointProgramOptimiser_Tests, ReturnsSingleCharacter) {
  const std::string expected = "r"; 
  const std::string input = "r"; 
  
  auto result = WaypointProgramOptimiser::Optimise(input);
  EXPECT_EQ(result, expected);
}

TEST(WaypointProgramOptimiser_Tests, ReturnsAllCharacters) {
  const std::string expected = "rvbgyo"; 
  const std::string input = "rvbgyo"; 
  
  auto result = WaypointProgramOptimiser::Optimise(input);
  EXPECT_EQ(result, expected);
}

TEST(WaypointProgramOptimiser_Tests, ReturnsAndSortsAllCharacters) {
  const std::string expected = "rvbgyo"; 
  const std::string input = "rvbgyo"; 
  
  auto result = WaypointProgramOptimiser::Optimise(input);
  EXPECT_EQ(result, expected);
}

TEST(WaypointProgramOptimiser_Tests, ReturnsAndSortsExample) {
  const std::string expected = "rrbbyy"; 
  const std::string input = "rybryb"; 
  
  auto result = WaypointProgramOptimiser::Optimise(input);
  EXPECT_EQ(result, expected);
}

TEST(WaypointProgramOptimiser_Tests, ReturnsAndSortsExampleTwo) {
  const std::string expected = "rvvvbg"; 
  const std::string input = "vrvbvg"; 
  
  auto result = WaypointProgramOptimiser::Optimise(input);
  EXPECT_EQ(result, expected);
}
