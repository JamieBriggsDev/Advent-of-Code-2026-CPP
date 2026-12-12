#pragma once

#include <string>

namespace aoc {

  class BarcodeInstructionLengthFinder {
  public:
    BarcodeInstructionLengthFinder();
    ~BarcodeInstructionLengthFinder();

    static int findSmallestLengthPattern(const std::string& input);

    BarcodeInstructionLengthFinder(const BarcodeInstructionLengthFinder &) = default;
    BarcodeInstructionLengthFinder &operator=(const BarcodeInstructionLengthFinder &) = default;
    BarcodeInstructionLengthFinder(BarcodeInstructionLengthFinder &&) noexcept = default;
    BarcodeInstructionLengthFinder &operator=(BarcodeInstructionLengthFinder &&) noexcept = default;

  private:
    
  };

} // namespace aoc
