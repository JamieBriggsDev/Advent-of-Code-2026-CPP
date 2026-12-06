#pragma once

#include "day06/Light.h"

namespace aoc {

  class LightGridCreator {
  public:
    LightGridCreator();
    ~LightGridCreator();

    static Light *findWithFewestConnections(std::set<Light *> lights,
                                            std::set<Light *> toIgnore = {});

    static std::vector<std::vector<Light *>>
      createGrid(const std::set<Light *> &lights);

    LightGridCreator(const LightGridCreator &) = default;
    LightGridCreator &operator=(const LightGridCreator &) = default;
    LightGridCreator(LightGridCreator &&) noexcept = default;
    LightGridCreator &operator=(LightGridCreator &&) noexcept = default;

  private:
  };

} // namespace aoc
