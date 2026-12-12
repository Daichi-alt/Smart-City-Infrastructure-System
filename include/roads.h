#ifndef ROADS_H
#define ROADS_H

#include "algorithms.h"

struct Road {
    int id;
    string name;
    string location;
    int traffic;          // 1 (light) to 10 (heavy)
    string condition;     // Good, Fair, Poor, Under Repair
};

extern Road roads[MAX];
extern int roadCount;

string trafficLabel(int traffic);
void printRoadHeader();
void printRoad(Road r);
void viewRoads();
int linearSearchRoad(int id);
string chooseCondition();
void addRoad();
void updateRoad();
void deleteRoad();
void searchRoad();
void roadMenu();

#endif
