#include "Forrest.h"

using namespace aoc::core;

std::vector<Forrest::Square> Forrest::findAllSquaresForTree(int x, int y) {
  std::vector<Forrest::Square> result;
  result.reserve(0);
  // Find squares going diagnal down
  const int width  = this->getHorizontalLength();
  const int height = this->getVerticalLength();
  const int maxSize = std::min(width - x, height - y);   // room left from (x, y)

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

size_t Forrest::getTotalSquares() {
  size_t result = 0;
  for (int x = 0; x < this->getHorizontalLength(); x++) {
    for (int y = 0; y < this->getVerticalLength(); y++) {
      if (this->isTree(x, y)) {
        auto allSquares = findAllSquaresForTree(x, y);
        result += allSquares.size();
      }
    }
  }
  return result;
}
