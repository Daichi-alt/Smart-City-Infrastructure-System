// ============================================================================
//  emergency.h  -  Module 3: Emergency Service Management
// ============================================================================
#ifndef EMERGENCY_H
#define EMERGENCY_H

#include <string>
#include "utils.h"

struct EmergencyUnit
{
    int id;                    // Unit ID
    std::string name;          // Unit call sign, e.g. "Rescue Alpha"
    std::string type;          // Ambulance, Fire Truck, Police Patrol, Rescue Team
    std::string location;
    std::string availability;  // Available, Unavailable
    std::string status;        // Response Status: Standby, Dispatched, On Scene, Returning
};

extern EmergencyUnit units[MAX_RECORDS];
extern int unitCount;

void loadSampleUnits();
void emergencyMenu();
void displayUnitTable(const EmergencyUnit arr[], int n);
EmergencyUnit* findUnitById(int id);

#endif
