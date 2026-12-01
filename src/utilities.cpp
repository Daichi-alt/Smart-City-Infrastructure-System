// ============================================================================
//  utilities.cpp  -  Module 4: Utility Monitoring
//
//  *** DYNAMIC MEMORY MODULE ***
//  Unlike the other modules, utilities are stored in a DYNAMIC ARRAY that is
//  created on the HEAP with new[] while the program runs:
//
//        utilities = new Utility[utilityCapacity];
//
//  When the array becomes full, it GROWS:
//     1. allocate a bigger array (double the size) with new[]
//     2. copy the old records into it
//     3. release the old array with delete[]
//     4. point 'utilities' to the new array
//
//  At exit, freeUtilities() calls delete[] and sets the pointer to nullptr.
// ============================================================================
#include <iostream>
#include <iomanip>
#include <string>
#include "../include/utilities.h"
#include "../include/algorithms.h"
#include "../include/matrix.h"

using namespace std;

Utility* utilities = nullptr;   // no memory yet -> pointer is nullptr
int utilityCount = 0;
int utilityCapacity = 0;

static const string UTILITY_TYPES[] = { "Water", "Electricity", "Waste Management", "Internet", "Gas" };
static const int UTILITY_TYPE_COUNT = 5;
static const string UTILITY_STATUS[] = { "Normal", "Warning", "Critical", "Offline" };
static const int UTILITY_STATUS_COUNT = 4;
static const int MAX_UTILITIES = 1000;   // safety limit for growing

void initUtilities(int startCapacity)
{
    utilityCapacity = startCapacity;
    utilities = new Utility[utilityCapacity];   // allocate on the heap
    utilityCount = 0;
}

void growUtilities()
{
    int newCapacity = utilityCapacity * 2;
    Utility* bigger = new Utility[newCapacity];        // 1. new, bigger block

    for (int i = 0; i < utilityCount; i++)            // 2. copy old records
        bigger[i] = utilities[i];

    delete[] utilities;                                // 3. free the OLD block
    utilities = bigger;                                // 4. point to the new block
    bigger = nullptr;

    cout << "   [Memory] Utility array was full. Capacity grew from "
         << utilityCapacity << " to " << newCapacity << " records.\n";
    utilityCapacity = newCapacity;
}

void freeUtilities()
{
    if (utilities != nullptr)        // nullptr check makes a 2nd call harmless
    {
        delete[] utilities;          // delete[] because it was created with new[]
        utilities = nullptr;         // avoid a "dangling pointer"
    }
    utilityCount = 0;
    utilityCapacity = 0;
}

// Status is decided automatically from the usage level
static string statusFromUsage(int usage)
{
    if (usage >= 90) return "Critical";
    if (usage >= 75) return "Warning";
    return "Normal";
}

static void insertUtility(const Utility& u)
{
    if (utilityCount == utilityCapacity)
        growUtilities();
    utilities[utilityCount] = u;     // pointer used just like an array name
    utilityCount++;
}

void loadSampleUtilities()
{
    insertUtility({ 402, "Downtown Water Main",   "Water",            "Downtown",   "Warning",  82 });
    insertUtility({ 401, "North Power Grid",      "Electricity",      "Northville", "Normal",   55 });
    insertUtility({ 405, "Eastport Substation",   "Electricity",      "Eastport",   "Critical", 95 });
    insertUtility({ 403, "City Waste Collection", "Waste Management", "Southgate",  "Normal",   60 });
    insertUtility({ 404, "Westfield Reservoir",   "Water",            "Westfield",  "Offline",   0 });
}

// Prints a simple bar like [########----] for the usage level
static string usageBar(int usage)
{
    int filled = usage / 10;
    string bar = "[";
    for (int i = 0; i < 10; i++)
        bar += (i < filled) ? '#' : '-';
    return bar + "]";
}

void displayUtilityTable(const Utility arr[], int n)
{
    cout << "\n" << left
         << setw(6) << "ID" << setw(23) << "Utility Name" << setw(18) << "Type"
         << setw(12) << "Area" << setw(10) << "Status" << "Usage\n";
    printLine('-', 88);
    for (int i = 0; i < n; i++)
    {
        cout << setw(6) << arr[i].id
             << setw(23) << fit(arr[i].name, 22)
             << setw(18) << arr[i].type
             << setw(12) << fit(arr[i].area, 11)
             << setw(10) << arr[i].status
             << usageBar(arr[i].usageLevel) << " " << arr[i].usageLevel << "%\n";
    }
    printLine('-', 88);
    cout << "Records shown: " << n << "\n";
}

Utility* findUtilityById(int id)
{
    Utility* p = utilities;                 // p points to element 0
    for (int i = 0; i < utilityCount; i++)
    {
        if ((p + i)->id == id)              // pointer arithmetic: p + i = &utilities[i]
            return p + i;
    }
    return nullptr;
}

static void addUtility()
{
    printHeader("ADD UTILITY");
    if (utilityCount >= MAX_UTILITIES)
    {
        cout << "[!] Utility limit reached (" << MAX_UTILITIES << ").\n";
        return;
    }
    int id = readInt("Utility ID (1-99999): ", 1, 99999);
    if (findUtilityById(id) != nullptr)
    {
        cout << "[!] Utility ID " << id << " already exists. Record not added.\n";
        return;
    }
    Utility u;
    u.id = id;
    u.name = readLine("Utility Name: ");
    u.type = readOption("Utility Type:", UTILITY_TYPES, UTILITY_TYPE_COUNT);
    u.area = readLine("Area/District served: ");
    u.usageLevel = readInt("Usage Level (0-100 %): ", 0, 100);
    if (readYesNo("Is this utility currently OFFLINE?"))
        u.status = "Offline";
    else
        u.status = statusFromUsage(u.usageLevel);

    insertUtility(u);
    cout << "\n[OK] Utility #" << id << " added with status '" << u.status
         << "'. Stored " << utilityCount << " of " << utilityCapacity << " slots.\n";
}

static void viewUtilities()
{
    printHeader("ALL UTILITIES");
    if (utilityCount == 0) { cout << "No utilities recorded yet.\n"; return; }
    displayUtilityTable(utilities, utilityCount);
}

static void updateUtility()
{
    printHeader("UPDATE UTILITY");
    if (utilityCount == 0) { cout << "No utilities to update.\n"; return; }
    int id = readInt("Enter Utility ID to update: ", 1, 99999);
    Utility* u = findUtilityById(id);
    if (u == nullptr) { cout << "[!] Utility ID " << id << " not found.\n"; return; }
    displayUtilityTable(u, 1);

    cout << "\nWhat do you want to update?\n"
         << "[1] Name\n[2] Type\n[3] Area\n[4] Usage Level (status updates automatically)\n"
         << "[5] Status (manual)\n[6] All fields\n[0] Cancel\n";
    int choice = readInt("Enter your choice: ", 0, 6);
    if (choice == 0) { cout << "Update cancelled.\n"; return; }

    if (choice == 1 || choice == 6) u->name = readLine("New Name: ");
    if (choice == 2 || choice == 6) u->type = readOption("New Type:", UTILITY_TYPES, UTILITY_TYPE_COUNT);
    if (choice == 3 || choice == 6) u->area = readLine("New Area: ");
    if (choice == 4 || choice == 6)
    {
        u->usageLevel = readInt("New Usage Level (0-100 %): ", 0, 100);
        u->status = statusFromUsage(u->usageLevel);
    }
    if (choice == 5 || choice == 6) u->status = readOption("New Status:", UTILITY_STATUS, UTILITY_STATUS_COUNT);

    cout << "\n[OK] Utility #" << id << " updated.\n";
    displayUtilityTable(u, 1);
}

static void deleteUtility()
{
    printHeader("DELETE UTILITY");
    if (utilityCount == 0) { cout << "No utilities to delete.\n"; return; }
    int id = readInt("Enter Utility ID to delete: ", 1, 99999);
    int comparisons;
    int index = linearSearchById(utilities, utilityCount, id, comparisons);
    if (index == -1) { cout << "[!] Utility ID " << id << " not found.\n"; return; }

    displayUtilityTable(&utilities[index], 1);
    if (!readYesNo("Are you sure you want to delete this utility?"))
    {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < utilityCount - 1; i++)
        utilities[i] = utilities[i + 1];
    utilityCount--;
    cout << "[OK] Utility #" << id << " removed. Total utilities: " << utilityCount << "\n";
}

// Usage alert report: uses a temporary DYNAMIC array of usage values.
static void usageAlerts()
{
    printHeader("UTILITY USAGE ALERTS");
    if (utilityCount == 0) { cout << "No utilities recorded yet.\n"; return; }

    int* usage = new int[utilityCount];     // size is known only at run time
    for (int i = 0; i < utilityCount; i++)
        usage[i] = utilities[i].usageLevel;

    int total = 0, alerts = 0;
    for (int i = 0; i < utilityCount; i++)
    {
        total += usage[i];
        if (utilities[i].status == "Critical" || utilities[i].status == "Warning"
            || utilities[i].status == "Offline")
        {
            cout << "  [ALERT] " << left << setw(23) << utilities[i].name
                 << setw(10) << utilities[i].status << usage[i] << "% used\n";
            alerts++;
        }
    }
    if (alerts == 0) cout << "  All utilities are operating normally.\n";
    cout << "\n  Average usage: " << fixed << setprecision(1) << (double)total / utilityCount << "%\n";
    cout.unsetf(ios::fixed);

    delete[] usage;      // release the temporary array
    usage = nullptr;
}

static void memoryStatus()
{
    printHeader("UTILITY MEMORY STATUS");
    cout << "Pointer 'utilities' holds address : " << utilities << "\n"
         << "Records stored (utilityCount)     : " << utilityCount << "\n"
         << "Slots allocated (utilityCapacity) : " << utilityCapacity << "\n"
         << "Size of one Utility record        : " << sizeof(Utility) << " bytes\n"
         << "Heap memory reserved for array    : " << utilityCapacity * sizeof(Utility) << " bytes\n";
    if (utilityCount > 0)
    {
        cout << "\nAddress of each record (pointer arithmetic):\n";
        for (int i = 0; i < utilityCount; i++)
            cout << "  utilities + " << i << " = " << (utilities + i)
                 << "  -> ID " << (*(utilities + i)).id << "\n";
    }
    cout << "\nWhen the array is full, a new array twice as big is made with new[],\n"
         << "records are copied, and the old one is released with delete[].\n";
}

void utilityMenu()
{
    int choice;
    do
    {
        printHeader("UTILITY MONITORING");
        cout << "[1] Add Utility\n"
             << "[2] View Utilities\n"
             << "[3] Update Utility\n"
             << "[4] Delete Utility\n"
             << "[5] Search Utility\n"
             << "[6] Sort Utilities\n"
             << "[7] Usage Alerts Report\n"
             << "[8] Dynamic Memory Status\n"
             << "[9] Utility Connection Matrix\n"
             << "[0] Back to Main Menu\n";
        choice = readInt("Enter your choice: ", 0, 9);
        switch (choice)
        {
            case 1: addUtility(); break;
            case 2: viewUtilities(); break;
            case 3: updateUtility(); break;
            case 4: deleteUtility(); break;
            case 5: moduleSearchMenu(utilities, utilityCount, displayUtilityTable, "UTILITIES"); break;
            case 6: moduleSortMenu(utilities, utilityCount, displayUtilityTable, "UTILITIES"); break;
            case 7: usageAlerts(); break;
            case 8: memoryStatus(); break;
            case 9: matrixMenu(); break;
        }
        if (choice != 0 && choice != 9) pauseScreen();
    } while (choice != 0);
}
