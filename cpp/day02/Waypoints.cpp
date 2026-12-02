#include "Waypoints.h"

#include <vector>

long long Waypoints::ComputeDistance(){

    long long distanceCovered = 0l;
    size_t robotPositionIdx = 0; // Always start at beginning

    std::vector<char> waypointPattern = 
    {'r', 'o', 'y', 'g', 'b', 'v'};
    // Loop through commands in program
    for(const auto programCommand : this->program){
        // Find the next position in which that character is used
        size_t findingNextInstanceIdx = robotPositionIdx;
        size_t distanceTravelledFindingNext = 0;
        
        // Will always find the character due to infinite pattern of waypoints
        while(true){
            distanceTravelledFindingNext++;

            findingNextInstanceIdx++;
            // Reset back to 'r'
            if(findingNextInstanceIdx == 6){
                findingNextInstanceIdx = 0; 
            }

            if(waypointPattern[findingNextInstanceIdx] == programCommand){
                robotPositionIdx = findingNextInstanceIdx;
                break; // Break from inner while loop
            }
        }
        distanceCovered += distanceTravelledFindingNext;
    }
    return distanceCovered;
}