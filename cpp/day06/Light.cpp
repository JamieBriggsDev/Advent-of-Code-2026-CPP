#include "Light.h"

namespace aoc {

  Light::Light(int id, std::vector<Light*>& connectedLights) {
    this->id = id;
    
    this->connectedLights = std::set<Light*>();
    for(auto light : connectedLights){
      this->addConnection(light);
      light->addConnection(this);
    }
  }

  Light::~Light() = default;


  void Light::addConnection(Light *light){
    this->connectedLights.emplace(light);
  }

} // namespace aoc
