#include <gtest/gtest.h>
#include <string>

#include "day02/Waypoints.h"


TEST(WaypointProgram_Tests, LoadsProgram) {
  const std::string expected = "rgb"; 
  auto program = Waypoints("rgb");
  EXPECT_EQ(program.GetProgram(), expected);
}

TEST(WaypointProgram_Tests, ReturnsDistanceOfOne) {
  auto program = Waypoints("o");
  EXPECT_EQ(program.ComputeDistance(), 1);
}

TEST(WaypointProgram_Tests, ReturnsDistanceOfTwo) {
  auto program = Waypoints("oy");
  EXPECT_EQ(program.ComputeDistance(), 2);
}

TEST(WaypointProgram_Tests, ReturnsDistanceOfThree) {
  auto program = Waypoints("oyg");
  EXPECT_EQ(program.ComputeDistance(), 3);
}

TEST(WaypointProgram_Tests, ReturnsDistanceOfFour) {
  auto program = Waypoints("oygb");
  EXPECT_EQ(program.ComputeDistance(), 4);
}

TEST(WaypointProgram_Tests, ReturnsDistanceOfFive) {
  auto program = Waypoints("oygbv");
  EXPECT_EQ(program.ComputeDistance(), 5);
}

TEST(WaypointProgram_Tests, Returns11FromExample) {
  auto program = Waypoints("roygbv");
  EXPECT_EQ(program.ComputeDistance(), 11);
}

TEST(WaypointProgram_Tests, Returns30FromExample) {
  auto program = Waypoints("vbgyor");
  EXPECT_EQ(program.ComputeDistance(), 30);
}

TEST(WaypointProgram_Tests, Returns35FromExample) {
  auto program = Waypoints("vvvvvv");
  EXPECT_EQ(program.ComputeDistance(), 35);
}


TEST(WaypointProgram_Tests, ConfirmReorderSuspicions) {
  // Order the program in the order of the auto for largest distance possible
  // Finding: Ordering the program by ROYGBV is not optimal:
  // - It is optimal when it's finding the next letter it is already on, so start with R confirmed.
  // - Moving from R to the next letter should be the longest distance, which would be 'V', not 'O'
  // - With the above logic, perhaps it should be ordered backwards from R = R,V,B,G,Y,O to make the 
  //    program round robin each of the letters

  // Checking example reorder
  auto randomExample = Waypoints("rybryb").ComputeDistance();
  auto optimalBasedOnOrderExample = Waypoints("rrbbyy").ComputeDistance();
  EXPECT_GT(optimalBasedOnOrderExample, randomExample);

  // Checking one of each
  auto randomOne = Waypoints("vbgyor").ComputeDistance();
  auto optimalBasedOnOrderOne = Waypoints("rvbgyo").ComputeDistance();
  EXPECT_GT(optimalBasedOnOrderOne, randomOne);

  // Checking two of each
  auto randomTwo = Waypoints("vbgyorgbvorg").ComputeDistance();
  auto optimalBasedOnOrderTwo = Waypoints("rrvvbbggyyoo").ComputeDistance();
  EXPECT_GT(optimalBasedOnOrderTwo, randomTwo);
}