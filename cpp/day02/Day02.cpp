#include "day02/Day02.h"
#include "day02/Waypoints.h"
#include "day02/WaypointProgramOptimiser.h"


namespace aoc {

  Answer Day02::partOne([[maybe_unused]] const Input &input) { 
    Waypoints waypoints = Waypoints(input.lines()[0]); 
    return waypoints.ComputeDistance(); 
  }

  Answer Day02::partTwo([[maybe_unused]] const Input &input) { 
    auto unoptimisedInput = input.lines()[0];
    auto optimisedInput = WaypointProgramOptimiser::Optimise(unoptimisedInput);
    Waypoints waypoints = Waypoints(optimisedInput); 
    return waypoints.ComputeDistance(); 
  }

  REGISTER_DAY(2, Day02)

} // namespace aoc
