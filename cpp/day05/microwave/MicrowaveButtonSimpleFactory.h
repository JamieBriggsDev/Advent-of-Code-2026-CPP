#pragma once

#include <memory>
#include "day05/microwave/MicrowaveButton.h"

class MicrowaveButtonSimpleFactory {
public:
    static std::unique_ptr<MicrowaveButton> create(const std::string& input);
};