// ============================================================================
//  facilities.h  -  Module 2: Public Facility Management
// ============================================================================
#ifndef FACILITIES_H
#define FACILITIES_H

#include <string>
#include "utils.h"

struct Facility
{
    int id;                 // Facility ID
    std::string name;       // Facility Name
    std::string type;       // School, Hospital, Park, Government Office, Evacuation Center
    std::string location;
    int capacity;           // number of people
    std::string status;     // Open, Closed, Under Maintenance, Full
};

extern Facility facilities[MAX_RECORDS];
extern int facilityCount;

void loadSampleFacilities();
void facilityMenu();
void displayFacilityTable(const Facility arr[], int n);
Facility* findFacilityById(int id);

#endif
