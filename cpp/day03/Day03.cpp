#include "day03/Day03.h"

#include "day03/Forrest.h"

namespace aoc {

  Answer Day03::partOne([[maybe_unused]] const Input &input) { 
    auto lines = input.lines();
    auto forrest = Forrest(lines);
    
    return forrest.getTotalSquares();
  }

  Answer Day03::partTwo([[maybe_unused]] const Input &input) { 
    auto lines = input.lines();
    auto forrest = Forrest(lines);
    
    return forrest.getTotalSquares(true);
   }

  REGISTER_DAY(3, Day03)

} // namespace aoc
