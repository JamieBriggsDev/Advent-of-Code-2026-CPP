#pragma once

#include <utility>
#include "../core/Grid.h"


class Forrest : public aoc::core::Grid<char> {
protected:
  struct Square {
    aoc::core::Pair tl, tr, bl, br;
  };

private:
  std::vector<Square> findAllSquaresForTree(int x, int y);
  std::vector<Square> findAllRotatedSquaresForTree(int x, int y);

public:
  explicit Forrest(std::vector<std::string> input) { this->init(std::move(input)); }

  char convertToObject(char c, int x, int y) override { return c; }

  size_t getTotalSquares(bool rotatedCompatible = false);

  [[nodiscard]] bool inBounds(int x, int y) const {
    return x >= 0 && y >= 0 && x < getHorizontalLength() && y < getVerticalLength();
  }
  // read-only: picks the const overload
  [[nodiscard]] bool isTree(int x, int y) const { return inBounds(x, y) && (*this)(x, y) == '#'; }
};
