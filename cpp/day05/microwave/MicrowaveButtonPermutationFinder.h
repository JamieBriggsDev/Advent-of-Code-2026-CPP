#pragma once

#include <memory>
#include <vector>
#include "day05/microwave/MicrowaveButton.h"

class MicrowaveButtonPermutationFinder {
public:
  static std::vector<std::vector<MicrowaveButton *>> findAllPermutations(
    const std::vector<std::unique_ptr<MicrowaveButton>> &buttons,
    std::size_t maxLength);
};
