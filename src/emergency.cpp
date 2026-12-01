// ============================================================================
//  emergency.cpp  -  Module 3: Emergency Service Management
//  Demonstrates: static ARRAY of structs, CRUD, dispatching units by
//  changing records through POINTERS.
// ============================================================================
#include <iostream>
#include <iomanip>
#include <string>
#include "../include/emergency.h"
#include "../include/algorithms.h"

using namespace std;

EmergencyUnit units[MAX_RECORDS];
int unitCount = 0;

static const string UNIT_TYPES[] = { "Ambulance", "Fire Truck", "Police Patrol", "Rescue Team" };
static const int UNIT_TYPE_COUNT = 4;
static const string RESPONSE_STATUS[] = { "Standby", "Dispatched", "On Scene", "Returning" };
static const int RESPONSE_COUNT = 4;

void loadSampleUnits()
{
    units[0] = { 302, "Medic One",     "Ambulance",     "Downtown",   "Available",   "Standby" };
    units[1] = { 305, "Engine 5",      "Fire Truck",    "Eastport",   "Unavailable", "On Scene" };
    units[2] = { 301, "Patrol Bravo",  "Police Patrol", "Northville", "Available",   "Standby" };
    units[3] = { 304, "Rescue Alpha",  "Rescue Team",   "Southgate",  "Unavailable", "Dispatched" };
    units[4] = { 303, "Medic Two",     "Ambulance",     "Westfield",  "Available",   "Standby" };
    unitCount = 5;
}

void displayUnitTable(const EmergencyUnit arr[], int n)
{
    cout << "\n" << left
         << setw(6) << "ID" << setw(16) << "Unit Name" << setw(15) << "Type"
         << setw(12) << "Location" << setw(13) << "Availability" << "Response Status\n";
    printLine('-', 80);
    for (int i = 0; i < n; i++)
    {
        cout << setw(6) << arr[i].id
             << setw(16) << fit(arr[i].name, 15)
             << setw(15) << arr[i].type
             << setw(12) << fit(arr[i].location, 11)
             << setw(13) << arr[i].availability
             << arr[i].status << "\n";
    }
    printLine('-', 80);
    cout << "Records shown: " << n << "\n";
}

EmergencyUnit* findUnitById(int id)
{
    for (int i = 0; i < unitCount; i++)
        if (units[i].id == id)
            return &units[i];
    return nullptr;
}

// Keeps availability consistent with the response status
static void syncAvailability(EmergencyUnit* u)
{
    u->availability = (u->status == "Standby") ? "Available" : "Unavailable";
}

static void addUnit()
{
    printHeader("ADD EMERGENCY UNIT");
    if (unitCount >= MAX_RECORDS)
    {
        cout << "[!] Emergency unit list is full (" << MAX_RECORDS << " records). Delete a unit first.\n";
        return;
    }
    int id = readInt("Unit ID (1-99999): ", 1, 99999);
    if (findUnitById(id) != nullptr)
    {
        cout << "[!] Unit ID " << id << " already exists. Record not added.\n";
        return;
    }
    EmergencyUnit u;
    u.id = id;
    u.name = readLine("Unit Name / Call Sign: ");
    u.type = readOption("Unit Type:", UNIT_TYPES, UNIT_TYPE_COUNT);
    u.location = readLine("Station Location: ");
    u.status = readOption("Response Status:", RESPONSE_STATUS, RESPONSE_COUNT);
    syncAvailability(&u);       // pass the ADDRESS of u

    units[unitCount] = u;
    unitCount++;
    cout << "\n[OK] Unit #" << id << " added. Total units: " << unitCount << "\n";
}

static void viewUnits()
{
    printHeader("ALL EMERGENCY UNITS");
    if (unitCount == 0) { cout << "No emergency units recorded yet.\n"; return; }
    displayUnitTable(units, unitCount);
}

static void updateUnit()
{
    printHeader("UPDATE EMERGENCY UNIT");
    if (unitCount == 0) { cout << "No units to update.\n"; return; }
    int id = readInt("Enter Unit ID to update: ", 1, 99999);
    EmergencyUnit* u = findUnitById(id);
    if (u == nullptr) { cout << "[!] Unit ID " << id << " not found.\n"; return; }
    displayUnitTable(u, 1);

    cout << "\nWhat do you want to update?\n"
         << "[1] Unit Name\n[2] Type\n[3] Location\n[4] Response Status\n[5] All fields\n[0] Cancel\n";
    int choice = readInt("Enter your choice: ", 0, 5);
    if (choice == 0) { cout << "Update cancelled.\n"; return; }

    if (choice == 1 || choice == 5) u->name = readLine("New Unit Name: ");
    if (choice == 2 || choice == 5) u->type = readOption("New Type:", UNIT_TYPES, UNIT_TYPE_COUNT);
    if (choice == 3 || choice == 5) u->location = readLine("New Location: ");
    if (choice == 4 || choice == 5) u->status = readOption("New Response Status:", RESPONSE_STATUS, RESPONSE_COUNT);
    syncAvailability(u);

    cout << "\n[OK] Unit #" << id << " updated.\n";
    displayUnitTable(u, 1);
}

static void deleteUnit()
{
    printHeader("DELETE EMERGENCY UNIT");
    if (unitCount == 0) { cout << "No units to delete.\n"; return; }
    int id = readInt("Enter Unit ID to delete: ", 1, 99999);
    int comparisons;
    int index = linearSearchById(units, unitCount, id, comparisons);
    if (index == -1) { cout << "[!] Unit ID " << id << " not found.\n"; return; }

    displayUnitTable(&units[index], 1);
    if (!readYesNo("Are you sure you want to delete this unit?"))
    {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < unitCount - 1; i++)
        units[i] = units[i + 1];
    unitCount--;
    cout << "[OK] Unit #" << id << " removed. Total units: " << unitCount << "\n";
}

// Finds the first AVAILABLE unit of the requested type and dispatches it.
static void dispatchUnit()
{
    printHeader("DISPATCH EMERGENCY UNIT");
    string type = readOption("What kind of unit is needed?", UNIT_TYPES, UNIT_TYPE_COUNT);
    string incident = readLine("Incident location: ");

    EmergencyUnit* chosen = nullptr;
    for (int i = 0; i < unitCount; i++)              // linear search with 2 conditions
    {
        if (units[i].type == type && units[i].availability == "Available")
        {
            chosen = &units[i];
            break;
        }
    }
    if (chosen == nullptr)
    {
        cout << "[!] No available " << type << " unit right now. Please try another unit type.\n";
        return;
    }
    chosen->status = "Dispatched";
    syncAvailability(chosen);
    cout << "\n[OK] " << chosen->name << " (#" << chosen->id << ") dispatched to " << incident << ".\n";
    displayUnitTable(chosen, 1);
}

static void returnUnit()
{
    printHeader("RETURN UNIT TO STANDBY");
    int id = readInt("Enter Unit ID that has returned: ", 1, 99999);
    EmergencyUnit* u = findUnitById(id);
    if (u == nullptr) { cout << "[!] Unit ID " << id << " not found.\n"; return; }
    u->status = "Standby";
    syncAvailability(u);
    cout << "[OK] " << u->name << " is back on standby and available.\n";
}

static void viewAvailable()
{
    printHeader("AVAILABLE UNITS");
    EmergencyUnit list[MAX_RECORDS];
    int n = 0;
    for (int i = 0; i < unitCount; i++)
        if (units[i].availability == "Available")
            list[n++] = units[i];
    if (n == 0) { cout << "No units are available right now.\n"; return; }
    displayUnitTable(list, n);
}

void emergencyMenu()
{
    int choice;
    do
    {
        printHeader("EMERGENCY SERVICE MANAGEMENT");
        cout << "[1] Add Emergency Unit\n"
             << "[2] View Emergency Units\n"
             << "[3] Update Emergency Unit\n"
             << "[4] Delete Emergency Unit\n"
             << "[5] Search Emergency Unit\n"
             << "[6] Sort Emergency Units\n"
             << "[7] Dispatch a Unit\n"
             << "[8] Return Unit to Standby\n"
             << "[9] View Available Units\n"
             << "[0] Back to Main Menu\n";
        choice = readInt("Enter your choice: ", 0, 9);
        switch (choice)
        {
            case 1: addUnit(); break;
            case 2: viewUnits(); break;
            case 3: updateUnit(); break;
            case 4: deleteUnit(); break;
            case 5: moduleSearchMenu(units, unitCount, displayUnitTable, "EMERGENCY UNITS"); break;
            case 6: moduleSortMenu(units, unitCount, displayUnitTable, "EMERGENCY UNITS"); break;
            case 7: dispatchUnit(); break;
            case 8: returnUnit(); break;
            case 9: viewAvailable(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}
