#include "BarcodeInstructionLengthFinder.h"

#include <vector>

namespace aoc {

  BarcodeInstructionLengthFinder::BarcodeInstructionLengthFinder() {}

  int BarcodeInstructionLengthFinder::findSmallestLengthPattern(
    const std::string& input) {
    // Loop through lengths which could create a pattern, rather than finding a
    // pattern.
    int maxLength = input.length();
    for (int lengthChecking = 1; lengthChecking <= maxLength; lengthChecking++) {
      // Populate found with wildcards
      std::vector<char> instructionBeingChecked(lengthChecking, '?');

      // Loop through entire pattern with instructionBeingChecked to see if it
      // would match
      int patternIdx = 0;
      auto cStringInput = input.c_str();
      bool lengthNotCompatible = false;
      for (int idx = 0; idx < maxLength; idx++) {
        auto charAtIdx = cStringInput[idx];
        // If charAtIdx is wildcard, ignore
        if (charAtIdx != '?') {
          // If pattern being checked is still a wildcard, set it to charAtIdx
          if (instructionBeingChecked[patternIdx] == '?') {
            instructionBeingChecked[patternIdx] = charAtIdx;
          }
          // If instructionBeingChecked is not a wild card, check it's the same
          // as
          //  charAtIdx, if they're the same continue, otherwise break this loop
          //  as length won't work
          else if (instructionBeingChecked[patternIdx] != charAtIdx) {
            lengthNotCompatible = true;
            break;
          }
        }

        patternIdx++;
        if (patternIdx >= instructionBeingChecked.size()) {
          patternIdx = 0;
        }
      }

      // If reaching here, length has been found
      if (!lengthNotCompatible) {
        return lengthChecking;
      }
    }
    return -1;
  }

  BarcodeInstructionLengthFinder::~BarcodeInstructionLengthFinder() = default;

} // namespace aoc
