#ifndef FACILITIES_H
#define FACILITIES_H

#include "algorithms.h"

struct Facility {
    int id;
    string name;
    string type;          // School, Hospital, Park, Government Office, Evacuation Center
    string location;
    int capacity;
    string status;        // Open, Closed, Under Maintenance
};

extern Facility facilities[MAX];
extern int facilityCount;

void printFacilityHeader();
void printFacility(Facility f);
int findFacility(int id);
string chooseFacilityType();
string chooseFacilityStatus();
void viewFacilities();
void addFacility();
void updateFacility();
void deleteFacility();
void searchFacility();
void facilityMenu();

#endif
