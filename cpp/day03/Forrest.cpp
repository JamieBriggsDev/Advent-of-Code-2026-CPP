#include "Forrest.h"

using namespace aoc::core;

std::vector<Forrest::Square> Forrest::findAllSquaresForTree(int x, int y) {
  std::vector<Forrest::Square> result;
  result.reserve(0);
  // Find squares going diagnal down
  const int width = this->getHorizontalLength();
  const int height = this->getVerticalLength();
  const int maxSize = std::min(width - x, height - y); // room left from (x, y)

  for (int currSize = 1; currSize < maxSize; currSize++) {
    auto topRightExists = this->isTree(x + currSize, y);
    auto bottomLeftExists = this->isTree(x, y + currSize);
    auto bottomRightExists = this->isTree(x + currSize, y + currSize);

    if (topRightExists && bottomRightExists && bottomLeftExists) {
      auto forrest =
          Forrest::Square{Pair{x, y}, Pair{x + currSize, y}, Pair{x, y + currSize}, Pair{x + currSize, y + currSize}};
      result.emplace_back(forrest);
    }
  }
  return result;
}

std::vector<Forrest::Square> Forrest::findAllRotatedSquaresForTree(int x, int y) {
  std::vector<Forrest::Square> result;
  result.reserve(0);
  // Find squares going diagnal down
  // Use top left as origin, use next clockwise corner as pivot point
  // O = Origin
  // x = Area to check if square exists via rotation
  // O x x x x x
  // . x x x x x
  // . x x x x x
  // . x x x x x
  // . x x x x x
  // Then use the magnitude from O -> X to find other corners
  // (2:1) in this example
  // . o . . .
  // . . . 2 .
  // 4 . . . .
  // . . 3 . .

  // See above diagram for tree numbers


  // For loop through grid to the bottom right of origin tree
  for (int xIdx = x + 1; xIdx < this->getHorizontalLength(); xIdx++) {
    for (int yIdx = y; yIdx < this->getVerticalLength(); yIdx++) {
      auto treeTwoX = xIdx;
      auto treeTwoY = yIdx;
      auto treeTwoExists = this->isTree(xIdx, yIdx);

      auto originTwoDiffX = treeTwoX - x;
      auto originTwoDiffY = treeTwoY - y;

      auto treeThreeX = treeTwoX - originTwoDiffY;
      auto treeThreeY = treeTwoY + originTwoDiffX;
      auto treeThreeExists = this->isTree(treeThreeX, treeThreeY);

      auto treeFourX = treeThreeX - originTwoDiffX;
      auto treeFourY = treeThreeY - originTwoDiffY;
      auto treeFourExists = this->isTree(treeFourX, treeFourY);

      if (treeTwoExists && treeThreeExists && treeFourExists) {
        auto forrest = Forrest::Square{Pair{x, y}, Pair{treeTwoX, treeTwoY}, Pair{treeThreeX, treeThreeY},
                                       Pair{treeFourX, treeFourY}};
        result.emplace_back(forrest);
      }
    }
  }
  return result;
}

size_t Forrest::getTotalSquares(bool rotatedCompatible) {
  size_t result = 0;
  for (int x = 0; x < this->getHorizontalLength(); x++) {
    for (int y = 0; y < this->getVerticalLength(); y++) {
      if (this->isTree(x, y)) {
        if (!rotatedCompatible) {
          auto allSquares = findAllSquaresForTree(x, y);
          result += allSquares.size();
        } else {
          auto allSquares = findAllRotatedSquaresForTree(x, y);
          result += allSquares.size();
        }
      }
    }
  }
  return result;
}
