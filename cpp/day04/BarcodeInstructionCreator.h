#pragma once

#include <vector>
#include <set>
#include <queue>
#include <string>

namespace aoc {

  class BarcodeInstructionCreator {
  public:
    BarcodeInstructionCreator();
    ~BarcodeInstructionCreator();

    static std::queue<std::vector<char>> createInstructions(const std::string &barcode);
    static void buildInstruction(int length,
              std::set<char>& uniqueChars,
              std::vector<char>& currentPermutation,
              std::queue<std::vector<char>>& instructions);

    BarcodeInstructionCreator(const BarcodeInstructionCreator &) = default;
    BarcodeInstructionCreator &operator=(const BarcodeInstructionCreator &) = default;
    BarcodeInstructionCreator(BarcodeInstructionCreator &&) noexcept = default;
    BarcodeInstructionCreator &operator=(BarcodeInstructionCreator &&) noexcept = default;

  private:
    
  };

} // namespace aoc
