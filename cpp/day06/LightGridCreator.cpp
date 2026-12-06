#include "LightGridCreator.h"

namespace aoc {

  // Is there a light connected to both a and b, other than `except`?
  static bool shareNeighbourOtherThan(Light *a, Light *b, Light *except) {
    const auto aConnections = a->getAllConnectedLights();
    const auto bConnections = b->getAllConnectedLights();
    for (Light *n : aConnections) {
      if (n != except && bConnections.contains(n)) {
        return true;
      }
    }
    return false;
  }

  // The light continuing in a straight line from prev -> current,
  // or nullptr if current is at the edge of the grid.
  static Light *straightOn(Light *prev, Light *current) {
    for (Light *n : current->getAllConnectedLights()) {
      if (n != prev && !shareNeighbourOtherThan(n, prev, current)) {
        return n;
      }
    }
    return nullptr;
  }

  Light *
    LightGridCreator::findWithFewestConnections(std::set<Light *> lights,
                                                std::set<Light *> toIgnore) {
    Light *result = nullptr;
    for (auto light: lights) {
      if (toIgnore.contains(light)) {
        continue;
      }


      if (result == nullptr || light->getAllConnectedLights().size() <
                                 result->getAllConnectedLights().size()) {
        result = light;
      }
    }

    return result;
  }

  std::vector<std::vector<Light *>>
    LightGridCreator::createGrid(const std::set<Light *> &lights) {

    // A corner: fewest connections
    Light *origin = findWithFewestConnections(lights, {});
    std::set<Light *> tracked{origin};

    // First row: step off the corner in either direction, then keep going straight
    std::vector<Light *> firstRow{origin};
    const auto originConnections = origin->getAllConnectedLights();
    if (!originConnections.empty()) {
      Light *prev = origin;
      Light *current = *originConnections.begin();
      while (current != nullptr) {
        firstRow.push_back(current);
        tracked.insert(current);
        Light *next = straightOn(prev, current);
        prev = current;
        current = next;
      }
    }

    std::vector<std::vector<Light *>> grid{firstRow};

    // Every later row: each light is the one untracked neighbour of the light above
    while (true) {
      std::vector<Light *> row;
      for (Light *above : grid.back()) {
        Light *below = nullptr;
        for (Light *n : above->getAllConnectedLights()) {
          if (!tracked.contains(n)) {
            below = n;
            break;
          }
        }
        if (below == nullptr) {
          break;
        }
        row.push_back(below);
        tracked.insert(below);
      }

      if (row.size() != grid.back().size()) {
        break; // ran off the bottom (or the data isn't a full rectangle)
      }
      grid.push_back(std::move(row));
    }

    return grid;
  }

} // namespace aoc
