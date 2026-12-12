#ifndef EMERGENCY_H
#define EMERGENCY_H

#include "algorithms.h"

struct EmergencyUnit {
    int id;
    string name;
    string type;          // Ambulance, Fire Truck, Police Patrol, Rescue Team
    string location;
    string availability;  // Available, Unavailable
    string status;        // Standby, Dispatched, On Scene
};

extern EmergencyUnit units[MAX];
extern int unitCount;

void printUnitHeader();
void printUnit(EmergencyUnit u);
int findUnit(int id);
string chooseUnitType();
void viewUnits();
void addUnit();
void updateUnit();
void deleteUnit();
void dispatchUnit();
void returnUnit();
void emergencyMenu();

#endif
