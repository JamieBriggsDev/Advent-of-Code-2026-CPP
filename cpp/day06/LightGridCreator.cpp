#include "LightGridCreator.h"

namespace aoc {

  LightGridCreator::LightGridCreator() {}

  LightGridCreator::~LightGridCreator() = default;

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


  Light ***LightGridCreator::createGrid(std::set<Light *> lights) {

    // Find light with fewest connections
    Light *origin = findWithFewestConnections(lights);

    auto result = new Light **[lights.size()];

    // Just creating by size for now, this could be better
    auto lightRow = new Light *[lights.size()];
    // Use the origin points connections to create a row. Also add lights to a
    // set to know what shouldn't be used.
    std::set<Light *> alreadyTracked;
    alreadyTracked.emplace(origin);


    // Set the start of the row to the origin
    Light *startOfRow = origin;
    int yIdx = 0;

    while (startOfRow != nullptr) {


      Light *currentLight = startOfRow;
      int idx = 0;
      lightRow[idx++] = startOfRow;

      // This will track if the end of the row is found. All lights (excluding
      // origin) will have the same number of connections, apart from the end
      // due to being the egde of the grid.
      bool foundEndOfRow = false;
      while (foundEndOfRow == false) {
        auto currentLightConnections = currentLight->getAllConnectedLights();

        Light *nextLight =
          findWithFewestConnections(currentLightConnections, alreadyTracked);

        // See if end of row
        if (nextLight->getAllConnectedLights().size() <
            currentLight->getAllConnectedLights().size()) {
          foundEndOfRow = true;
        }

        if (nextLight != nullptr) {
          lightRow[idx] = nextLight;
          // temp
          auto one = lightRow[0];
          auto two = lightRow[1];
          auto three = lightRow[2];
          alreadyTracked.emplace(nextLight);
          idx++;
        }

        currentLight = nextLight;
      }

      // Finalise row and add to result
      result[yIdx] = lightRow;
      yIdx++;

      // Start next row
      startOfRow = findWithFewestConnections(startOfRow->getAllConnectedLights(), alreadyTracked);
      alreadyTracked.emplace(startOfRow);
    }

    return result;
  }

} // namespace aoc
