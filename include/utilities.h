#ifndef UTILITIES_H
#define UTILITIES_H

#include "algorithms.h"

struct Utility {
    int id;
    string name;
    string type;          // Water, Electricity, Waste, Internet
    string area;
    int usage;            // 0 to 100 percent
    string status;        // Normal, Warning, Critical, Offline
};

extern Utility *utilities;
extern int utilityCount;
extern int utilityCapacity;

void createUtilityArray(int size);
void growUtilityArray();
void deleteUtilityArray();
string statusFromUsage(int usage);
void insertUtility(Utility u);
void loadSampleUtilities();
void printUtilityHeader();
void printUtility(Utility u);
int findUtility(int id);
string chooseUtilityType();
void viewUtilities();
void addUtility();
void updateUtility();
void deleteUtility();
void showMemoryStatus();
void utilityMenu();

#endif
