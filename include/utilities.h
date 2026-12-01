// ============================================================================
//  utilities.h  -  Module 4: Utility Monitoring   (uses DYNAMIC MEMORY)
// ============================================================================
#ifndef UTILITIES_H
#define UTILITIES_H

#include <string>

struct Utility
{
    int id;                 // Utility ID
    std::string name;       // e.g. "North Water Line"
    std::string type;       // Water, Electricity, Waste Management, Internet, Gas
    std::string area;
    std::string status;     // Normal, Warning, Critical, Offline
    int usageLevel;         // 0..100 (% of capacity in use)
};

// DYNAMIC array: created at run time with new[], grows when full,
// and is released with delete[] when the program ends.
extern Utility* utilities;      // pointer to the first element of the array
extern int utilityCount;        // how many records are stored
extern int utilityCapacity;     // how many records fit right now

void initUtilities(int startCapacity);
void growUtilities();           // doubles the capacity
void freeUtilities();           // delete[] + nullptr (safe to call twice)
void loadSampleUtilities();
void utilityMenu();
void displayUtilityTable(const Utility arr[], int n);
Utility* findUtilityById(int id);

#endif
