#pragma once

#include <set>
#include <vector>

namespace aoc {

  class Light {
  public:
    Light(int id, std::vector<Light *> &connectedLights);
    ~Light();

    Light(const Light &) = default;
    Light &operator=(const Light &) = default;
    Light(Light &&) noexcept = default;
    Light &operator=(Light &&) noexcept = default;

    std::set<Light *> getAllConnectedLights() { return this->connectedLights; }

  protected:
    void addLight(Light *light);

  private:
    int id;
    std::set<Light *> connectedLights;
  };

} // namespace aoc
