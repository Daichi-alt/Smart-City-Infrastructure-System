// ============================================================================
//  roads.cpp  -  Module 1: Road & Transportation Management
//  Demonstrates: static ARRAY of structs, traversal, insertion, updating,
//  deletion (shifting), searching, sorting, pointers to records.
// ============================================================================
#include <iostream>
#include <iomanip>
#include <string>
#include "../include/roads.h"
#include "../include/algorithms.h"
#include "../include/matrix.h"

using namespace std;

Road roads[MAX_RECORDS];   // fixed-size array (50 records)
int roadCount = 0;         // number of slots actually used

static const string ROAD_CONDITIONS[] = { "Good", "Fair", "Poor", "Under Repair" };
static const int CONDITION_COUNT = 4;

void loadSampleRoads()
{
    roads[0] = { 104, "Rizal Avenue",       "Downtown",   9, "Fair" };
    roads[1] = { 101, "Mabini Street",      "Northville", 4, "Good" };
    roads[2] = { 107, "Bonifacio Highway",  "Eastport",   8, "Poor" };
    roads[3] = { 102, "Luna Road",          "Southgate",  2, "Good" };
    roads[4] = { 105, "Quezon Boulevard",   "Downtown",   7, "Under Repair" };
    roads[5] = { 103, "Del Pilar Lane",     "Westfield",  5, "Fair" };
    roads[6] = { 106, "Aguinaldo Bypass",   "Eastport",   3, "Good" };
    roadCount = 7;
}

string trafficLabel(int level)
{
    if (level >= HIGH_TRAFFIC) return "High";
    if (level >= 4) return "Moderate";
    return "Light";
}

// TRAVERSAL: visit every element from index 0 to n-1.   O(n)
void displayRoadTable(const Road arr[], int n)
{
    cout << "\n" << left
         << setw(6) << "ID" << setw(22) << "Road Name" << setw(14) << "Location"
         << setw(15) << "Traffic" << "Condition\n";
    printLine('-', 70);
    for (int i = 0; i < n; i++)
    {
        cout << setw(6) << arr[i].id
             << setw(22) << fit(arr[i].name, 21)
             << setw(14) << fit(arr[i].location, 13)
             << setw(15) << (to_string(arr[i].trafficLevel) + " (" + trafficLabel(arr[i].trafficLevel) + ")")
             << arr[i].status << "\n";
    }
    printLine('-', 70);
    cout << "Records shown: " << n << "\n";
}

// Returns the ADDRESS of the matching road so the caller can change it
// directly through the pointer. Returns nullptr when not found.
Road* findRoadById(int id)
{
    for (int i = 0; i < roadCount; i++)
        if (roads[i].id == id)
            return &roads[i];
    return nullptr;
}

// INSERTION at the end of the array.   O(n) because of the duplicate-ID check
static void addRoad()
{
    printHeader("ADD ROAD");
    if (roadCount >= MAX_RECORDS)          // array is full -> cannot insert
    {
        cout << "[!] Road list is full (" << MAX_RECORDS << " records). Delete a road first.\n";
        return;
    }

    int id = readInt("Road ID (1-99999): ", 1, 99999);
    if (findRoadById(id) != nullptr)
    {
        cout << "[!] Road ID " << id << " already exists. Record not added.\n";
        return;
    }

    Road r;
    r.id = id;
    r.name = readLine("Road Name: ");
    r.location = readLine("Location/District: ");
    r.trafficLevel = readInt("Traffic Level (1 = light ... 10 = heavy): ", 1, 10);
    r.status = readOption("Road Condition:", ROAD_CONDITIONS, CONDITION_COUNT);

    roads[roadCount] = r;   // place in the next free slot
    roadCount++;
    cout << "\n[OK] Road #" << id << " added. Total roads: " << roadCount << "\n";
}

static void viewRoads()
{
    printHeader("ALL ROADS");
    if (roadCount == 0) { cout << "No roads recorded yet.\n"; return; }
    displayRoadTable(roads, roadCount);
}

// UPDATING through a pointer
static void updateRoad()
{
    printHeader("UPDATE ROAD");
    if (roadCount == 0) { cout << "No roads to update.\n"; return; }

    int id = readInt("Enter Road ID to update: ", 1, 99999);
    Road* r = findRoadById(id);            // r holds the address of the record
    if (r == nullptr)
    {
        cout << "[!] Road ID " << id << " not found.\n";
        return;
    }
    displayRoadTable(r, 1);

    cout << "\nWhat do you want to update?\n"
         << "[1] Road Name\n[2] Location\n[3] Traffic Level\n[4] Road Condition\n[5] All fields\n[0] Cancel\n";
    int choice = readInt("Enter your choice: ", 0, 5);
    if (choice == 0) { cout << "Update cancelled.\n"; return; }

    // r->field is the same as (*r).field : change the ORIGINAL record
    if (choice == 1 || choice == 5) r->name = readLine("New Road Name: ");
    if (choice == 2 || choice == 5) r->location = readLine("New Location: ");
    if (choice == 3 || choice == 5) r->trafficLevel = readInt("New Traffic Level (1-10): ", 1, 10);
    if (choice == 4 || choice == 5) r->status = readOption("New Road Condition:", ROAD_CONDITIONS, CONDITION_COUNT);

    cout << "\n[OK] Road #" << id << " updated.\n";
    displayRoadTable(r, 1);
}

// DELETION: shift every element after the deleted one to the left.  O(n)
static void deleteRoad()
{
    printHeader("DELETE ROAD");
    if (roadCount == 0) { cout << "No roads to delete.\n"; return; }

    int id = readInt("Enter Road ID to delete: ", 1, 99999);
    int comparisons;
    int index = linearSearchById(roads, roadCount, id, comparisons);
    if (index == -1)
    {
        cout << "[!] Road ID " << id << " not found.\n";
        return;
    }
    displayRoadTable(&roads[index], 1);
    if (!readYesNo("Are you sure you want to delete this road?"))
    {
        cout << "Delete cancelled.\n";
        return;
    }

    for (int i = index; i < roadCount - 1; i++)
        roads[i] = roads[i + 1];          // move each record one slot left
    roadCount--;
    cout << "[OK] Road #" << id << " removed. Total roads: " << roadCount << "\n";
}

void roadMenu()
{
    int choice;
    do
    {
        printHeader("ROAD & TRANSPORTATION MANAGEMENT");
        cout << "[1] Add Road\n"
             << "[2] View Roads\n"
             << "[3] Update Road\n"
             << "[4] Delete Road\n"
             << "[5] Search Road\n"
             << "[6] Sort Roads\n"
             << "[7] City Road Connectivity Matrix\n"
             << "[0] Back to Main Menu\n";
        choice = readInt("Enter your choice: ", 0, 7);

        switch (choice)
        {
            case 1: addRoad(); break;
            case 2: viewRoads(); break;
            case 3: updateRoad(); break;
            case 4: deleteRoad(); break;
            case 5: moduleSearchMenu(roads, roadCount, displayRoadTable, "ROADS"); break;
            case 6: moduleSortMenu(roads, roadCount, displayRoadTable, "ROADS"); break;
            case 7: matrixMenu(); break;
        }
        if (choice != 0 && choice != 7) pauseScreen();
    } while (choice != 0);
}
