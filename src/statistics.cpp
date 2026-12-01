// ============================================================================
//  statistics.cpp  -  City Statistics report + System Information
//  Demonstrates: loops for data processing, a DYNAMIC array for traffic
//  analysis, and a live POINTER / DYNAMIC MEMORY demonstration.
// ============================================================================
#include <iostream>
#include <iomanip>
#include <string>
#include "../include/statistics.h"
#include "../include/roads.h"
#include "../include/facilities.h"
#include "../include/emergency.h"
#include "../include/utilities.h"
#include "../include/requests.h"
#include "../include/matrix.h"

using namespace std;

// ---- Edit these with your group's details ----
static const string GROUP_NAME = "GROUP __";
static const int MEMBER_COUNT = 9;
static const string MEMBERS[MEMBER_COUNT] = {
    "Member 1 - Project Leader / System Integration      : ____________________",
    "Member 2 - Data Management Dev (Roads, Facilities)  : ____________________",
    "Member 3 - Data Management Dev (Emergency, Requests): ____________________",
    "Member 4 - Algorithm Developer (Searching)          : ____________________",
    "Member 5 - Algorithm Developer (Sorting, Big-O)     : ____________________",
    "Member 6 - Memory & Pointer Developer               : ____________________",
    "Member 7 - Matrix & Analytics Developer             : ____________________",
    "Member 8 - QA / Testing Lead                        : ____________________",
    "Member 9 - Documentation / Presentation Lead        : ____________________" };

static void statRow(const string& label, const string& value)
{
    cout << "  " << left << setw(32) << label << ": " << value << "\n";
}

void showCityStatistics()
{
    // ---------------- Roads (uses a dynamic array) ----------------
    int highTraffic = 0, needsRepair = 0;
    double avgTraffic = 0.0;
    string busiest = "-";
    if (roadCount > 0)
    {
        int* trafficData = new int[roadCount];      // dynamic array sized at run time
        for (int i = 0; i < roadCount; i++)
            trafficData[i] = roads[i].trafficLevel;

        int sum = 0, maxIndex = 0;
        for (int i = 0; i < roadCount; i++)
        {
            sum += trafficData[i];
            if (trafficData[i] >= HIGH_TRAFFIC) highTraffic++;
            if (trafficData[i] > trafficData[maxIndex]) maxIndex = i;
        }
        avgTraffic = (double)sum / roadCount;
        busiest = roads[maxIndex].name + " (" + to_string(trafficData[maxIndex]) + "/10)";

        delete[] trafficData;                       // free it as soon as we're done
        trafficData = nullptr;
    }
    for (int i = 0; i < roadCount; i++)
        if (roads[i].status == "Poor" || roads[i].status == "Under Repair")
            needsRepair++;

    // ---------------- Facilities ----------------
    int openFacilities = 0, totalCapacity = 0, evacCapacity = 0;
    for (int i = 0; i < facilityCount; i++)
    {
        if (facilities[i].status == "Open") openFacilities++;
        totalCapacity += facilities[i].capacity;
        if (facilities[i].type == "Evacuation Center") evacCapacity += facilities[i].capacity;
    }

    // ---------------- Emergency ----------------
    int available = 0;
    for (int i = 0; i < unitCount; i++)
        if (units[i].availability == "Available") available++;

    // ---------------- Utilities ----------------
    int critical = 0, warning = 0, offline = 0;
    for (int i = 0; i < utilityCount; i++)
    {
        if (utilities[i].status == "Critical") critical++;
        else if (utilities[i].status == "Warning") warning++;
        else if (utilities[i].status == "Offline") offline++;
    }

    // ---------------- Requests ----------------
    int pending = 0, inProgress = 0, resolved = 0, urgent = 0;
    for (int i = 0; i < requestCount; i++)
    {
        if (requests[i].status == "Pending")
        {
            pending++;
            if (requests[i].priority == "High") urgent++;
        }
        else if (requests[i].status == "In Progress") inProgress++;
        else if (requests[i].status == "Resolved") resolved++;
    }

    // ---------------- Report ----------------
    printHeader("CITY STATISTICS");
    cout << fixed << setprecision(1);
    cout << " ROADS & TRANSPORTATION\n";
    statRow("Total Roads", to_string(roadCount));
    statRow("High Traffic Roads (level >= 7)", to_string(highTraffic));
    cout << "  " << left << setw(32) << "Average Traffic Level" << ": " << avgTraffic << " / 10\n";
    statRow("Busiest Road", busiest);
    statRow("Roads Needing Repair", to_string(needsRepair));

    cout << "\n PUBLIC FACILITIES\n";
    statRow("Public Facilities", to_string(facilityCount));
    statRow("Open Facilities", to_string(openFacilities));
    statRow("Total Capacity", to_string(totalCapacity) + " persons");
    statRow("Evacuation Capacity", to_string(evacCapacity) + " persons");

    cout << "\n EMERGENCY SERVICES\n";
    statRow("Emergency Units", to_string(unitCount));
    statRow("Available Units", to_string(available));
    statRow("Deployed / Busy Units", to_string(unitCount - available));

    cout << "\n UTILITIES\n";
    statRow("Monitored Utilities", to_string(utilityCount));
    statRow("Critical / Warning / Offline",
            to_string(critical) + " / " + to_string(warning) + " / " + to_string(offline));

    cout << "\n CITIZEN SERVICE REQUESTS\n";
    statRow("Total Requests", to_string(requestCount));
    statRow("Pending Requests", to_string(pending));
    statRow("In Progress Requests", to_string(inProgress));
    statRow("Resolved Requests", to_string(resolved));
    statRow("High-Priority Pending", to_string(urgent));
    if (requestCount > 0)
        cout << "  " << left << setw(32) << "Resolution Rate" << ": "
             << (100.0 * resolved / requestCount) << "%\n";

    cout << "\n DISTRICT CONNECTIVITY (matrix)\n";
    int best = mostConnectedDistrict(roadMatrix);
    statRow("Two-way Road Links", to_string(countLinks(roadMatrix)));
    statRow("Most Connected District", districtName[best] + " (" + to_string(rowSum(roadMatrix, best)) + " roads)");
    printLine('=', 60);
    cout.unsetf(ios::fixed);
    cout << setprecision(6);
}

// ============================================================================
//  SYSTEM INFORMATION
// ============================================================================
static void aboutSystem()
{
    printHeader("ABOUT THE SYSTEM");
    cout << "Smart City Infrastructure System  v1.0\n"
         << "A console program for city administrators to monitor roads, public\n"
         << "facilities, emergency units, utilities and citizen service requests.\n\n"
         << "Language : C++ (C++11 or later)\n"
         << GROUP_NAME << "\n";
    for (int i = 0; i < MEMBER_COUNT; i++)
        cout << "  " << MEMBERS[i] << "\n";
}

static void bigOTable()
{
    printHeader("DATA STRUCTURES & BIG-O ANALYSIS");
    cout << "Data structures used:\n"
         << "  Static arrays of structs : roads, facilities, units, requests (50 each)\n"
         << "  Dynamic array (new[])    : utilities (grows x2 when full)\n"
         << "  Temporary dynamic arrays : trafficData, usage, search results\n"
         << "  2D arrays (matrices)     : roadMatrix, utilityMatrix (5 x 5)\n"
         << "  Pointers                 : find...ById() return Record*, function pointers\n\n";
    cout << left << setw(26) << "Operation" << setw(24) << "Algorithm" << "Complexity\n";
    printLine('-', 62);
    const string rows[][3] = {
        { "Record traversal",       "Sequential traversal",  "O(n)" },
        { "Add record (at end)",     "Array insertion",       "O(1)*" },
        { "Delete record",           "Shift elements left",   "O(n)" },
        { "Update record",           "Find by ID + modify",   "O(n)" },
        { "Linear Search",           "Linear Search",         "O(n)" },
        { "Binary Search",           "Binary Search",         "O(log n)" },
        { "Sort by ID",              "Bubble Sort",           "O(n^2)" },
        { "Sort by Name",            "Selection Sort",        "O(n^2)" },
        { "Sort by Status",          "Insertion Sort",        "O(n^2)" },
        { "Grow utility array",      "Copy to new array",     "O(n)" },
        { "Matrix display/addition", "Nested loops",          "O(n^2)" },
        { "Matrix multiplication",   "Triple nested loops",   "O(n^3)" },
        { "Row / column sum",        "Single loop",           "O(n)" },
        { "City statistics",         "Traversal of all data", "O(n)" } };
    for (int i = 0; i < 14; i++)
        cout << setw(26) << rows[i][0] << setw(24) << rows[i][1] << rows[i][2] << "\n";
    printLine('-', 62);
    cout << "* plus O(n) duplicate-ID check before inserting.\n";
}

static void pointerDemo()
{
    printHeader("POINTER DEMONSTRATION");
    int value = 100;
    int* ptr = &value;          // ptr stores the ADDRESS of value

    cout << "int value = 100;\nint *ptr = &value;\n\n";
    cout << "  value   (the data)              = " << value << "\n";
    cout << "  &value  (address of value)      = " << &value << "\n";
    cout << "  ptr     (address stored in ptr) = " << ptr << "\n";
    cout << "  *ptr    (DEREFERENCE: data at that address) = " << *ptr << "\n";
    cout << "  &ptr    (ptr has its own address too)       = " << &ptr << "\n";

    *ptr = 250;                 // change value THROUGH the pointer
    cout << "\n*ptr = 250;   ->  value is now " << value << "\n";

    if (roadCount > 0)
    {
        Road* rp = &roads[0];   // pointer to a struct inside an array
        cout << "\nRoad *rp = &roads[0];\n"
             << "  rp->name = " << rp->name << "   (same as (*rp).name)\n"
             << "  rp       = " << rp << "\n";
        if (roadCount > 1)
            cout << "  rp + 1   = " << (rp + 1) << "   (moved " << sizeof(Road)
                 << " bytes = one Road record)\n"
                 << "  (rp + 1)->name = " << (rp + 1)->name << "\n";
    }

    int* empty = nullptr;
    cout << "\nint *empty = nullptr;   // points to nothing\n"
         << "  empty == nullptr ? " << (empty == nullptr ? "true" : "false") << "\n"
         << "  Always check 'if (empty != nullptr)' before using *empty.\n"
         << "  Our find...ById() functions return nullptr when a record is not found.\n";
}

static void dynamicMemoryDemo()
{
    printHeader("DYNAMIC MEMORY DEMONSTRATION");
    int size = readInt("How many traffic readings to store? (1-20): ", 1, 20);

    int* trafficData = new int[size];      // allocated on the HEAP at run time
    cout << "\nint *trafficData = new int[" << size << "];\n"
         << "  Array starts at address " << trafficData << "\n\n";

    for (int i = 0; i < size; i++)
        trafficData[i] = readInt("  Traffic reading " + to_string(i + 1) + " (1-10): ", 1, 10);

    int sum = 0;
    for (int i = 0; i < size; i++)
        sum += *(trafficData + i);          // same as trafficData[i]
    cout << "\n  Average traffic = " << fixed << setprecision(2) << (double)sum / size << "\n";
    cout.unsetf(ios::fixed);
    cout << setprecision(6);

    delete[] trafficData;                  // give the memory back
    trafficData = nullptr;                 // no dangling pointer
    cout << "\ndelete[] trafficData;   -> memory returned to the system\n"
         << "trafficData = nullptr;  -> pointer is now "
         << (trafficData == nullptr ? "nullptr (safe)" : "NOT null") << "\n\n"
         << "Why delete[]?  Memory from new[] is NOT freed automatically. Without\n"
         << "delete[] the program leaks memory. We use delete[] (with brackets)\n"
         << "because the memory was allocated as an ARRAY with new[].\n";
}

void showSystemInfo()
{
    int choice;
    do
    {
        printHeader("SYSTEM INFORMATION");
        cout << "[1] About the System & Team\n"
             << "[2] Data Structures & Big-O Analysis\n"
             << "[3] Pointer Demonstration\n"
             << "[4] Dynamic Memory Demonstration\n"
             << "[0] Back\n";
        choice = readInt("Enter your choice: ", 0, 4);
        switch (choice)
        {
            case 1: aboutSystem(); break;
            case 2: bigOTable(); break;
            case 3: pointerDemo(); break;
            case 4: dynamicMemoryDemo(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}
