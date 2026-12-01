// ============================================================================
//  roads.h  -  Module 1: Road & Transportation Management
// ============================================================================
#ifndef ROADS_H
#define ROADS_H

#include <string>
#include "utils.h"

struct Road
{
    int id;                 // Road ID, e.g. 101
    std::string name;       // Road Name
    std::string location;   // District / area
    int trafficLevel;       // 1 (light) .. 10 (heavy)
    std::string status;     // Road Condition: Good, Fair, Poor, Under Repair
};

const int HIGH_TRAFFIC = 7;  // traffic level 7..10 counts as "High Traffic"

// STATIC array: fixed size, memory reserved when the program starts.
extern Road roads[MAX_RECORDS];
extern int roadCount;

void loadSampleRoads();
void roadMenu();
void displayRoadTable(const Road arr[], int n);
Road* findRoadById(int id);          // returns a POINTER to the record or nullptr
std::string trafficLabel(int level); // "Light" / "Moderate" / "High"

#endif
