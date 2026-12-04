#include "day04/BarcodeInstructionCreator.h"

#include <set>

void aoc::BarcodeInstructionCreator::buildInstruction(
  int length, std::set<char> &uniqueChars,
  std::vector<char> &currentPermutation,
  std::queue<std::vector<char>> &instructions) {
  // currentPermutation.size() does the job of depth
  if (static_cast<int>(currentPermutation.size()) == length) {
    instructions.push(currentPermutation);
    return;
  }
  for (char c: uniqueChars) {
    currentPermutation.push_back(c);
    buildInstruction(length, uniqueChars, currentPermutation, instructions);
    currentPermutation.pop_back();
  }
}


std::queue<std::vector<char>>
  aoc::BarcodeInstructionCreator::createInstructions(
    const std::string &barcode) {
  std::queue<std::vector<char>> instructions;

  // Next find all potential unique characters from the bar code
  std::set<char> uniqueChars;
  for (char c: barcode) {
    if (c != '?') {
      uniqueChars.insert(c);
    }
  }

  if(uniqueChars.empty()){
    // If there are no unique characters, the barcode is just '?'
    // In this case, we can return an empty instruction set
    std::vector<char> singleCharacterInstruction = {'r'};
    instructions.push(singleCharacterInstruction);
    return instructions;
  }

  // With those unique characters, I need to create a list of permutations
  // possible with those possible characters
  //  from them minimum length of unique characters, to the maximum length of
  //  the barcode.
  for (int length = uniqueChars.size(); length <= barcode.size(); ++length) {
    std::vector<char> currentPermutation;
    buildInstruction(length, uniqueChars, currentPermutation, instructions);
  }


  return instructions;
}
