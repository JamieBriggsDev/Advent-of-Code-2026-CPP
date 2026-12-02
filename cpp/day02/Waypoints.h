#pragma once

#include <string>

class Waypoints {
    private:
        const std::string program;
    public:
        explicit Waypoints(std::string _program) : program(std::move(_program)) {}
        std::string GetProgram(){
            return program;
        }
        long long ComputeDistance();
    
};