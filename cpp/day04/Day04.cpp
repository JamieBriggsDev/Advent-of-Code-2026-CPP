#include "day04/Day04.h"
#include "day04/BarcodeInstructionCreator.h"
#include "day04/BarcodeInstructionLengthFinder.h"
#include "day04/BarcodeInstructionMatcher.h"

namespace aoc {

  Answer Day04::partOne([[maybe_unused]] const Input &input) {
    auto barcodes = input.lines();

    int cost = 0;
    for (auto barcode: barcodes) {
      /* auto possibleInstructions =
        BarcodeInstructionCreator::createInstructions(barcode);
      while(!possibleInstructions.empty()){
        auto instruction = possibleInstructions.front();
        std::string instructionStr(instruction.begin(), instruction.end());

        if (BarcodeInstructionMatcher::matches( instructionStr, barcode)) {
          cost += instruction.size();
          break;
        }

        possibleInstructions.pop();
      } */

      // Optimised
      cost +=
        BarcodeInstructionLengthFinder::findSmallestLengthPattern(barcode);
    }


    return cost;
  }

  Answer Day04::partTwo([[maybe_unused]] const Input &input) {

    std::string fullBarCode;
    for (auto barcode: input.lines()) {
      if (fullBarCode.empty()) {
        fullBarCode = barcode;
      }else{
        fullBarCode += barcode;
      }
    }

    int cost =
      BarcodeInstructionLengthFinder::findSmallestLengthPattern(fullBarCode);

    return cost;
  }

  REGISTER_DAY(4, Day04)

} // namespace aoc
