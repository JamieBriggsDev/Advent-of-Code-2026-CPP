#pragma once

#include <string>

namespace aoc {

  class BarcodeInstructionMatcher {
  public:
    BarcodeInstructionMatcher();
    ~BarcodeInstructionMatcher();

    static bool matches(const std::string &input, const std::string &barcode);


    BarcodeInstructionMatcher(const BarcodeInstructionMatcher &) = default;
    BarcodeInstructionMatcher &
      operator=(const BarcodeInstructionMatcher &) = default;
    BarcodeInstructionMatcher(BarcodeInstructionMatcher &&) noexcept = default;
    BarcodeInstructionMatcher &
      operator=(BarcodeInstructionMatcher &&) noexcept = default;

  private:
  };

} // namespace aoc
