// ============================================================================
//  facilities.cpp  -  Module 2: Public Facility Management
//  Demonstrates: static ARRAY of structs with full CRUD + filtering.
// ============================================================================
#include <iostream>
#include <iomanip>
#include <string>
#include "../include/facilities.h"
#include "../include/algorithms.h"

using namespace std;

Facility facilities[MAX_RECORDS];
int facilityCount = 0;

static const string FACILITY_TYPES[] = { "School", "Hospital", "Park", "Government Office", "Evacuation Center" };
static const int FACILITY_TYPE_COUNT = 5;
static const string FACILITY_STATUS[] = { "Open", "Closed", "Under Maintenance", "Full" };
static const int FACILITY_STATUS_COUNT = 4;

void loadSampleFacilities()
{
    facilities[0] = { 203, "City General Hospital",   "Hospital",          "Downtown",   500, "Open" };
    facilities[1] = { 201, "Northville Elementary",   "School",            "Northville", 800, "Open" };
    facilities[2] = { 205, "Eastport Covered Court",  "Evacuation Center", "Eastport",   300, "Open" };
    facilities[3] = { 202, "Rizal Memorial Park",     "Park",              "Downtown",  1000, "Under Maintenance" };
    facilities[4] = { 204, "City Hall",               "Government Office", "Downtown",   250, "Open" };
    facilities[5] = { 206, "Southgate National High", "School",            "Southgate", 1200, "Closed" };
    facilityCount = 6;
}

void displayFacilityTable(const Facility arr[], int n)
{
    cout << "\n" << left
         << setw(6) << "ID" << setw(25) << "Facility Name" << setw(19) << "Type"
         << setw(12) << "Location" << setw(9) << "Capacity" << "Status\n";
    printLine('-', 88);
    for (int i = 0; i < n; i++)
    {
        cout << setw(6) << arr[i].id
             << setw(25) << fit(arr[i].name, 24)
             << setw(19) << fit(arr[i].type, 18)
             << setw(12) << fit(arr[i].location, 11)
             << setw(9) << arr[i].capacity
             << arr[i].status << "\n";
    }
    printLine('-', 88);
    cout << "Records shown: " << n << "\n";
}

Facility* findFacilityById(int id)
{
    for (int i = 0; i < facilityCount; i++)
        if (facilities[i].id == id)
            return &facilities[i];
    return nullptr;
}

static void addFacility()
{
    printHeader("ADD PUBLIC FACILITY");
    if (facilityCount >= MAX_RECORDS)
    {
        cout << "[!] Facility list is full (" << MAX_RECORDS << " records). Delete a facility first.\n";
        return;
    }
    int id = readInt("Facility ID (1-99999): ", 1, 99999);
    if (findFacilityById(id) != nullptr)
    {
        cout << "[!] Facility ID " << id << " already exists. Record not added.\n";
        return;
    }
    Facility f;
    f.id = id;
    f.name = readLine("Facility Name: ");
    f.type = readOption("Facility Type:", FACILITY_TYPES, FACILITY_TYPE_COUNT);
    f.location = readLine("Location/District: ");
    f.capacity = readInt("Capacity (persons, 1-100000): ", 1, 100000);
    f.status = readOption("Status:", FACILITY_STATUS, FACILITY_STATUS_COUNT);

    facilities[facilityCount] = f;
    facilityCount++;
    cout << "\n[OK] Facility #" << id << " added. Total facilities: " << facilityCount << "\n";
}

static void viewFacilities()
{
    printHeader("ALL PUBLIC FACILITIES");
    if (facilityCount == 0) { cout << "No facilities recorded yet.\n"; return; }
    displayFacilityTable(facilities, facilityCount);
}

static void updateFacility()
{
    printHeader("UPDATE FACILITY");
    if (facilityCount == 0) { cout << "No facilities to update.\n"; return; }
    int id = readInt("Enter Facility ID to update: ", 1, 99999);
    Facility* f = findFacilityById(id);
    if (f == nullptr) { cout << "[!] Facility ID " << id << " not found.\n"; return; }
    displayFacilityTable(f, 1);

    cout << "\nWhat do you want to update?\n"
         << "[1] Name\n[2] Type\n[3] Location\n[4] Capacity\n[5] Status\n[6] All fields\n[0] Cancel\n";
    int choice = readInt("Enter your choice: ", 0, 6);
    if (choice == 0) { cout << "Update cancelled.\n"; return; }

    if (choice == 1 || choice == 6) f->name = readLine("New Name: ");
    if (choice == 2 || choice == 6) f->type = readOption("New Type:", FACILITY_TYPES, FACILITY_TYPE_COUNT);
    if (choice == 3 || choice == 6) f->location = readLine("New Location: ");
    if (choice == 4 || choice == 6) f->capacity = readInt("New Capacity (1-100000): ", 1, 100000);
    if (choice == 5 || choice == 6) f->status = readOption("New Status:", FACILITY_STATUS, FACILITY_STATUS_COUNT);

    cout << "\n[OK] Facility #" << id << " updated.\n";
    displayFacilityTable(f, 1);
}

static void deleteFacility()
{
    printHeader("DELETE FACILITY");
    if (facilityCount == 0) { cout << "No facilities to delete.\n"; return; }
    int id = readInt("Enter Facility ID to delete: ", 1, 99999);
    int comparisons;
    int index = linearSearchById(facilities, facilityCount, id, comparisons);
    if (index == -1) { cout << "[!] Facility ID " << id << " not found.\n"; return; }

    displayFacilityTable(&facilities[index], 1);
    if (!readYesNo("Are you sure you want to delete this facility?"))
    {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < facilityCount - 1; i++)
        facilities[i] = facilities[i + 1];
    facilityCount--;
    cout << "[OK] Facility #" << id << " removed. Total facilities: " << facilityCount << "\n";
}

// Traversal with a condition (filter).  O(n)
static void viewByType()
{
    printHeader("FACILITIES BY TYPE");
    string type = readOption("Show which type?", FACILITY_TYPES, FACILITY_TYPE_COUNT);
    Facility matches[MAX_RECORDS];
    int found = 0;
    int totalCapacity = 0;
    for (int i = 0; i < facilityCount; i++)
    {
        if (facilities[i].type == type)
        {
            matches[found++] = facilities[i];
            totalCapacity += facilities[i].capacity;
        }
    }
    if (found == 0) { cout << "No " << type << " facilities found.\n"; return; }
    displayFacilityTable(matches, found);
    cout << "Total capacity of " << type << " facilities: " << totalCapacity << " persons\n";
}

void facilityMenu()
{
    int choice;
    do
    {
        printHeader("PUBLIC FACILITY MANAGEMENT");
        cout << "[1] Add Facility\n"
             << "[2] View Facilities\n"
             << "[3] Update Facility\n"
             << "[4] Delete Facility\n"
             << "[5] Search Facility\n"
             << "[6] Sort Facilities\n"
             << "[7] View Facilities by Type\n"
             << "[0] Back to Main Menu\n";
        choice = readInt("Enter your choice: ", 0, 7);
        switch (choice)
        {
            case 1: addFacility(); break;
            case 2: viewFacilities(); break;
            case 3: updateFacility(); break;
            case 4: deleteFacility(); break;
            case 5: moduleSearchMenu(facilities, facilityCount, displayFacilityTable, "FACILITIES"); break;
            case 6: moduleSortMenu(facilities, facilityCount, displayFacilityTable, "FACILITIES"); break;
            case 7: viewByType(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}
