#include "day04/BarcodeInstructionMatcher.h"

bool aoc::BarcodeInstructionMatcher::matches(const std::string &input,
                                             const std::string &barcode) {

  size_t barcodeIndex = 0;

  while (barcodeIndex < barcode.length()) {
    if(input.length() == 0){
        // This happens if the barcode is just '?'. Return true
        return true;
    }
    for (const auto instruction: input) {
        if (barcodeIndex < barcode.length()) {
            auto barcodeChar = barcode[barcodeIndex];
            if(instruction != barcodeChar && barcodeChar != '?') {
                return false;
            }
            ++barcodeIndex; // Inflinite loop check?
        }
    }
  }
  return true;
}
