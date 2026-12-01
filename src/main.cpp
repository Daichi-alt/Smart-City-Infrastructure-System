// ============================================================================
//  main.cpp  -  SMART CITY INFRASTRUCTURE SYSTEM
//  Entry point: loads sample data and runs the Main Dashboard.
//
//  Compile (from the project folder):
//     g++ -std=c++11 -Wall -o smartcity src/*.cpp
//  Run:
//     ./smartcity          (Windows: smartcity.exe)
// ============================================================================
#include <iostream>
#include <cstdlib>
#include "../include/roads.h"
#include "../include/facilities.h"
#include "../include/emergency.h"
#include "../include/utilities.h"
#include "../include/requests.h"
#include "../include/statistics.h"

using namespace std;

static void showMainMenu()
{
    cout << "\n=========================================\n"
         << "    SMART CITY INFRASTRUCTURE SYSTEM\n"
         << "=========================================\n\n"
         << "[1] Road & Transportation Management\n"
         << "[2] Public Facility Management\n"
         << "[3] Emergency Service Management\n"
         << "[4] Utility Monitoring\n"
         << "[5] Citizen Service Requests\n"
         << "[6] City Statistics\n"
         << "[7] Search and Sort Records\n"
         << "[8] System Information\n"
         << "[0] Exit\n\n";
}

int main()
{
    // Safety net: release dynamic memory even if the program exits early.
    atexit(freeUtilities);

    initUtilities(5);           // dynamic array with room for 5 utilities
    loadSampleRoads();
    loadSampleFacilities();
    loadSampleUnits();
    loadSampleUtilities();
    loadSampleRequests();

    int choice;
    do
    {
        showMainMenu();
        choice = readInt("Enter your choice: ", 0, 8);
        switch (choice)
        {
            case 1: roadMenu(); break;
            case 2: facilityMenu(); break;
            case 3: emergencyMenu(); break;
            case 4: utilityMenu(); break;
            case 5: requestMenu(); break;
            case 6: showCityStatistics(); pauseScreen(); break;
            case 7: searchSortCenter(); break;
            case 8: showSystemInfo(); break;
            case 0: break;
        }
    } while (choice != 0);

    freeUtilities();            // delete[] utilities; utilities = nullptr;
    cout << "\nAll dynamic memory released. Thank you for using the\n"
         << "Smart City Infrastructure System. Goodbye!\n";
    return 0;
}
