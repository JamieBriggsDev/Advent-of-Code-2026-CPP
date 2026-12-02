#include <gtest/gtest.h>
#include <string>

#include "day02/Waypoints.h"


TEST(WaypointProgram_Tests, LoadsProgram) {
  const std::string expected = "rgb"; 
  Waypoints program = Waypoints("rgb");
  EXPECT_EQ(program.GetProgram(), expected);
}

TEST(WaypointProgram_Tests, ReturnsDistanceOfOne) {
  Waypoints program = Waypoints("o");
  EXPECT_EQ(program.ComputeDistance(), 1);
}

TEST(WaypointProgram_Tests, ReturnsDistanceOfTwo) {
  Waypoints program = Waypoints("oy");
  EXPECT_EQ(program.ComputeDistance(), 2);
}

TEST(WaypointProgram_Tests, ReturnsDistanceOfThree) {
  Waypoints program = Waypoints("oyg");
  EXPECT_EQ(program.ComputeDistance(), 3);
}

TEST(WaypointProgram_Tests, ReturnsDistanceOfFour) {
  Waypoints program = Waypoints("oygb");
  EXPECT_EQ(program.ComputeDistance(), 4);
}

TEST(WaypointProgram_Tests, ReturnsDistanceOfFive) {
  Waypoints program = Waypoints("oygbv");
  EXPECT_EQ(program.ComputeDistance(), 5);
}

TEST(WaypointProgram_Tests, Returns11FromExample) {
  Waypoints program = Waypoints("roygbv");
  EXPECT_EQ(program.ComputeDistance(), 11);
}

TEST(WaypointProgram_Tests, Returns30FromExample) {
  Waypoints program = Waypoints("vbgyor");
  EXPECT_EQ(program.ComputeDistance(), 30);
}

TEST(WaypointProgram_Tests, Returns35FromExample) {
  Waypoints program = Waypoints("vvvvvv");
  EXPECT_EQ(program.ComputeDistance(), 35);
}