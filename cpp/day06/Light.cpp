#include "Light.h"

namespace aoc {

  Light::Light(int id, std::vector<Light*>& connectedLights) {
    this->id = id;
    
    this->connectedLights = std::set<Light*>();
    for(auto light : connectedLights){
      this->addLight(light);
      light->addLight(this);
    }
  }

  Light::~Light() = default;


  void Light::addLight(Light *light){
    this->connectedLights.emplace(light);
  }

} // namespace aoc
