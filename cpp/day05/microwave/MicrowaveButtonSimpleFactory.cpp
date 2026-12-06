#include "MicrowaveButtonSimpleFactory.h"

#include <regex>

using Factory =
  std::function<std::unique_ptr<MicrowaveButton>(const std::smatch &)>;


struct Rule {
  std::regex pattern;
  Factory make;
};

const std::vector<Rule> &rules() {
  static const std::vector<Rule> r = {
    {std::regex{R"(\[(\d+)\])"},
     [](const std::smatch &m) {
       return std::make_unique<AppendButton>(std::stoi(m[1]));
     }},
    {std::regex{R"(\[\*(\d+)\])"},
     [](const std::smatch &m) {
       return std::make_unique<MultiplyButton>(std::stoi(m[1]));
     }},
    {std::regex{R"(\[/(\d+)\])"},
     [](const std::smatch &m) {
       return std::make_unique<DivideButton>(std::stoi(m[1]));
     }},
    {std::regex{R"(\[(\d+)->(\d+)\])"},
     [](const std::smatch &m) {
       auto target = std::stoi(m[1]);
       auto value = std::stoi(m[2]);
       return std::make_unique<ReplaceAllButton>(target, value);
     }},
     {std::regex{R"(\[oct\])"},
     [](const std::smatch &) { return std::make_unique<OctalButton>(); }},
    {std::regex{R"(\[bksp\])"},
     [](const std::smatch &) { return std::make_unique<BackspaceButton>(); }},


  };
  return r;
}

std::unique_ptr<MicrowaveButton>
  MicrowaveButtonSimpleFactory::create(const std::string &input) {
  for (const auto &rule: rules()) {
    std::smatch m;
    if (std::regex_match(input, m, rule.pattern)) {
      return rule.make(m);
    }
  }
  return nullptr;
}
