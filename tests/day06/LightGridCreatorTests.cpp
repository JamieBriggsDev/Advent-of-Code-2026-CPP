#include <algorithm>
#include <gtest/gtest.h>
#include <map>
#include <memory>
#include "day06/Light.h"
#include "day06/LightGridCreator.h"

using namespace aoc;
namespace {

  using IdGrid = std::vector<std::vector<int>>;

  struct TestLights {
    std::vector<std::unique_ptr<Light>> owned;
    std::set<Light *> lights;
  };

  // Build lights from an ID layout. Each light is given its left and upper
  // neighbours; the Light constructor adds the reverse connections.
  TestLights buildLights(const IdGrid &layout) {
    TestLights result;
    std::map<int, Light *> byId;

    for (size_t y = 0; y < layout.size(); y++) {
      for (size_t x = 0; x < layout[y].size(); x++) {
        std::vector<Light *> neighbours;
        if (x > 0)
          neighbours.push_back(byId[layout[y][x - 1]]);
        if (y > 0)
          neighbours.push_back(byId[layout[y - 1][x]]);

        result.owned.push_back(
          std::make_unique<Light>(layout[y][x], neighbours));
        Light *light = result.owned.back().get();
        byId[layout[y][x]] = light;
        result.lights.insert(light);
      }
    }
    return result;
  }

  IdGrid toIds(const std::vector<std::vector<Light *>> &grid) {
    IdGrid ids;
    for (const auto &row: grid) {
      auto &idRow = ids.emplace_back();
      for (Light *light: row)
        idRow.push_back(light->getId());
    }
    return ids;
  }

  IdGrid transpose(const IdGrid &g) {
    IdGrid t(g[0].size(), std::vector<int>(g.size()));
    for (size_t y = 0; y < g.size(); y++)
      for (size_t x = 0; x < g[y].size(); x++)
        t[x][y] = g[y][x];
    return t;
  }

  IdGrid flipRows(IdGrid g) {
    std::reverse(g.begin(), g.end());
    return g;
  }

  IdGrid flipCols(IdGrid g) {
    for (auto &row: g)
      std::reverse(row.begin(), row.end());
    return g;
  }

  // True if actual matches expected in any rotation/reflection
  bool sameUpToSymmetry(const IdGrid &actual, const IdGrid &expected) {
    for (const auto &base: {expected, transpose(expected)})
      for (const auto &candidate:
           {base, flipRows(base), flipCols(base), flipRows(flipCols(base))})
        if (actual == candidate)
          return true;
    return false;
  }

  void expectGridLayout(const IdGrid &expected) {
    auto input = buildLights(expected);

    const auto actual = toIds(LightGridCreator::createGrid(input.lights));

    EXPECT_TRUE(sameUpToSymmetry(actual, expected))
      << "Expected (any orientation): " << testing::PrintToString(expected)
      << "\nActual: " << testing::PrintToString(actual);
  }

} // namespace

TEST(LightGridCreator_Tests, ShouldHandleSingleLight) {
  expectGridLayout({{1}});
}

TEST(LightGridCreator_Tests, ShouldCreateLine) {
  expectGridLayout({{1, 2, 3}});
}

TEST(LightGridCreator_Tests, ShouldCreateTwoRowGrid) {
  // Two rows is where the old "fewest connections" approach went wrong
  expectGridLayout({
    {1, 2, 3},
    {4, 5, 6},
  });
}

TEST(LightGridCreator_Tests, ShouldCreateSquareGrid) {
  expectGridLayout({
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9},
  });
}

TEST(LightGridCreator_Tests, ShouldCreateLargerRectangularGrid) {
  expectGridLayout({
    {1, 2, 3, 4, 5},
    {6, 7, 8, 9, 10},
    {11, 12, 13, 14, 15},
    {16, 17, 18, 19, 20},
  });
}
