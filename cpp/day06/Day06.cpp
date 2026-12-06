#include "day06/Day06.h"
#include "day06/Light.h"
#include "day06/LightGridCreator.h"

#include <regex>
#include <vector>

namespace aoc {

  struct ParsedLine {
    int id;
    std::vector<int> values;
  };
  struct LightNetwork {
    std::map<int, std::unique_ptr<Light>> byId;
    std::set<Light *> lights;
  };

  LightNetwork buildNetwork(const std::vector<ParsedLine> &lines) {
    LightNetwork network;
    std::vector<Light *> noConnections;

    auto getOrCreate = [&](int id) -> Light * {
      auto &slot = network.byId[id];
      if (!slot) {
        slot = std::make_unique<Light>(id, noConnections);
        network.lights.insert(slot.get());
      }
      return slot.get();
    };

    // Pass 1: create every light, including ones that only appear as neighbours
    for (const auto &line: lines) {
      getOrCreate(line.id);
      for (int neighbourId: line.values)
        getOrCreate(neighbourId);
    }

    // Pass 2: wire up connections both ways
    for (const auto &line: lines) {
      Light *light = network.byId.at(line.id).get();
      for (int neighbourId: line.values) {
        Light *neighbour = network.byId.at(neighbourId).get();
        light->addConnection(neighbour);
        neighbour->addConnection(light);
      }
    }

    return network;
  }

  ParsedLine parseLine(const std::string &line) {
    static const std::regex linePattern(R"(^\s*(\d+)\s*-\s*([\d,\s]+)$)");
    static const std::regex numberPattern(R"(\d+)");

    std::smatch match;
    if (!std::regex_match(line, match, linePattern)) {
      throw std::invalid_argument("Unexpected line format: " + line);
    }

    ParsedLine result;
    result.id = std::stoi(match[1].str());

    const std::string right = match[2].str();
    for (auto it =
           std::sregex_iterator(right.begin(), right.end(), numberPattern);
         it != std::sregex_iterator(); ++it) {
      result.values.push_back(std::stoi(it->str()));
    }

    return result;
  }


  Answer Day06::partOne([[maybe_unused]] const Input &input) {
    std::vector<ParsedLine> lines;
    
    for(auto line : input.lines()){
      lines.push_back(parseLine(line));
    }

    auto network = buildNetwork(lines);
    auto grid = LightGridCreator::createGrid(network.lights);

    auto height = grid.size();
    auto width = grid[0].size();

    return grid[height / 2][width / 2]->getId();
  }

  Answer Day06::partTwo([[maybe_unused]] const Input &input) { return "TODO"; }

  REGISTER_DAY(6, Day06)

} // namespace aoc
