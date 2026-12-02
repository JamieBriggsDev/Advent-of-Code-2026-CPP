#include "WaypointProgramOptimiser.h"

#include <map>

static void appendString(std::string &_result, std::map<char, long>& _programInputs, const char _programInput){
    if(_programInputs[_programInput] != NULL){
        _result.append(_programInputs[_programInput], _programInput);
    }
}
std::string WaypointProgramOptimiser::Optimise(std::string _input){

    std::map<char, long> programInputs;

    for (const auto &input : _input){
        programInputs[input]++;
    }

    // build result
    std::string result;
    appendString(result, programInputs, 'r');
    appendString(result, programInputs, 'v');
    appendString(result, programInputs, 'b');
    appendString(result, programInputs, 'g');
    appendString(result, programInputs, 'y');
    appendString(result, programInputs, 'o');

    return result;
}