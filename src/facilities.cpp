#include "facilities.h"

Facility facilities[MAX];
int facilityCount = 0;

// =====================================================================
//  MODULE 2: PUBLIC FACILITY MANAGEMENT
// =====================================================================

void printFacilityHeader() {
    cout << left << setw(6) << "ID" << setw(24) << "Facility Name" << setw(19) << "Type"
         << setw(12) << "Location" << setw(10) << "Capacity" << "Status\n";
    cout << "-----------------------------------------------------------------------------------\n";
}

void printFacility(Facility f) {
    cout << left << setw(6) << f.id << setw(24) << f.name << setw(19) << f.type
         << setw(12) << f.location << setw(10) << f.capacity << f.status << "\n";
}

int findFacility(int id) {
    for (int i = 0; i < facilityCount; i++) {
        if (facilities[i].id == id) return i;
    }
    return -1;
}

string chooseFacilityType() {
    cout << "Type: [1] School  [2] Hospital  [3] Park  [4] Government Office  [5] Evacuation Center\n";
    int choice = getNumber("Choose: ", 1, 5);
    if (choice == 1) return "School";
    if (choice == 2) return "Hospital";
    if (choice == 3) return "Park";
    if (choice == 4) return "Government Office";
    return "Evacuation Center";
}

string chooseFacilityStatus() {
    cout << "Status: [1] Open  [2] Closed  [3] Under Maintenance\n";
    int choice = getNumber("Choose: ", 1, 3);
    if (choice == 1) return "Open";
    if (choice == 2) return "Closed";
    return "Under Maintenance";
}

void viewFacilities() {
    printTitle("ALL PUBLIC FACILITIES");
    if (facilityCount == 0) {
        cout << "No facilities yet.\n";
        return;
    }
    printFacilityHeader();
    for (int i = 0; i < facilityCount; i++) {
        printFacility(facilities[i]);
    }
    cout << "Total facilities: " << facilityCount << "\n";
}

void addFacility() {
    printTitle("ADD FACILITY");
    if (facilityCount == MAX) {
        cout << "[!] The facility list is full.\n";
        return;
    }
    int id = getNumber("Facility ID: ", 1, 99999);
    if (findFacility(id) != -1) {
        cout << "[!] Facility ID " << id << " already exists.\n";
        return;
    }
    Facility f;
    f.id = id;
    f.name = getText("Facility Name: ");
    f.type = chooseFacilityType();
    f.location = getText("Location: ");
    f.capacity = getNumber("Capacity: ", 1, 100000);
    f.status = chooseFacilityStatus();
    facilities[facilityCount] = f;
    facilityCount++;
    cout << "[OK] Facility added! Total facilities: " << facilityCount << "\n";
}

void updateFacility() {
    printTitle("UPDATE FACILITY");
    int index = findFacility(getNumber("Enter Facility ID to update: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Facility not found.\n";
        return;
    }
    Facility *ptr = &facilities[index];
    printFacilityHeader();
    printFacility(*ptr);
    cout << "\n[1] Name  [2] Type  [3] Location  [4] Capacity  [5] Status\n";
    int choice = getNumber("What do you want to update? ", 1, 5);
    if (choice == 1) ptr->name = getText("New Name: ");
    if (choice == 2) ptr->type = chooseFacilityType();
    if (choice == 3) ptr->location = getText("New Location: ");
    if (choice == 4) ptr->capacity = getNumber("New Capacity: ", 1, 100000);
    if (choice == 5) ptr->status = chooseFacilityStatus();
    cout << "[OK] Facility updated!\n";
}

void deleteFacility() {
    printTitle("DELETE FACILITY");
    int index = findFacility(getNumber("Enter Facility ID to delete: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Facility not found.\n";
        return;
    }
    if (!askYesNo("Delete " + facilities[index].name + "?")) {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < facilityCount - 1; i++) {
        facilities[i] = facilities[i + 1];
    }
    facilityCount--;
    cout << "[OK] Facility deleted! Total facilities: " << facilityCount << "\n";
}

void searchFacility() {
    printTitle("SEARCH FACILITY");
    int index = findFacility(getNumber("Enter Facility ID: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Facility not found.\n";
    } else {
        printFacilityHeader();
        printFacility(facilities[index]);
    }
}

void facilityMenu() {
    int choice;
    do {
        printTitle("PUBLIC FACILITY MANAGEMENT");
        cout << "[1] Add Facility\n[2] View Facilities\n[3] Update Facility\n";
        cout << "[4] Delete Facility\n[5] Search Facility\n[0] Back\n";
        choice = getNumber("Enter your choice: ", 0, 5);
        if (choice == 1) addFacility();
        if (choice == 2) viewFacilities();
        if (choice == 3) updateFacility();
        if (choice == 4) deleteFacility();
        if (choice == 5) searchFacility();
        if (choice != 0) pressEnter();
    } while (choice != 0);
}
