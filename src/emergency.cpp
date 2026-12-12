#include "emergency.h"

EmergencyUnit units[MAX];
int unitCount = 0;

// =====================================================================
//  MODULE 3: EMERGENCY SERVICE MANAGEMENT
// =====================================================================

void printUnitHeader() {
    cout << left << setw(6) << "ID" << setw(15) << "Unit Name" << setw(15) << "Type"
         << setw(12) << "Location" << setw(14) << "Availability" << "Status\n";
    cout << "-----------------------------------------------------------------------\n";
}

void printUnit(EmergencyUnit u) {
    cout << left << setw(6) << u.id << setw(15) << u.name << setw(15) << u.type
         << setw(12) << u.location << setw(14) << u.availability << u.status << "\n";
}

int findUnit(int id) {
    for (int i = 0; i < unitCount; i++) {
        if (units[i].id == id) return i;
    }
    return -1;
}

string chooseUnitType() {
    cout << "Type: [1] Ambulance  [2] Fire Truck  [3] Police Patrol  [4] Rescue Team\n";
    int choice = getNumber("Choose: ", 1, 4);
    if (choice == 1) return "Ambulance";
    if (choice == 2) return "Fire Truck";
    if (choice == 3) return "Police Patrol";
    return "Rescue Team";
}

void viewUnits() {
    printTitle("ALL EMERGENCY UNITS");
    if (unitCount == 0) {
        cout << "No emergency units yet.\n";
        return;
    }
    printUnitHeader();
    for (int i = 0; i < unitCount; i++) {
        printUnit(units[i]);
    }
    cout << "Total units: " << unitCount << "\n";
}

void addUnit() {
    printTitle("ADD EMERGENCY UNIT");
    if (unitCount == MAX) {
        cout << "[!] The unit list is full.\n";
        return;
    }
    int id = getNumber("Unit ID: ", 1, 99999);
    if (findUnit(id) != -1) {
        cout << "[!] Unit ID " << id << " already exists.\n";
        return;
    }
    EmergencyUnit u;
    u.id = id;
    u.name = getText("Unit Name: ");
    u.type = chooseUnitType();
    u.location = getText("Station Location: ");
    u.availability = "Available";      // new units start as available
    u.status = "Standby";
    units[unitCount] = u;
    unitCount++;
    cout << "[OK] Unit added! Total units: " << unitCount << "\n";
}

void updateUnit() {
    printTitle("UPDATE EMERGENCY UNIT");
    int index = findUnit(getNumber("Enter Unit ID to update: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Unit not found.\n";
        return;
    }
    EmergencyUnit *ptr = &units[index];
    printUnitHeader();
    printUnit(*ptr);
    cout << "\n[1] Name  [2] Type  [3] Location\n";
    int choice = getNumber("What do you want to update? ", 1, 3);
    if (choice == 1) ptr->name = getText("New Name: ");
    if (choice == 2) ptr->type = chooseUnitType();
    if (choice == 3) ptr->location = getText("New Location: ");
    cout << "[OK] Unit updated!\n";
}

void deleteUnit() {
    printTitle("DELETE EMERGENCY UNIT");
    int index = findUnit(getNumber("Enter Unit ID to delete: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Unit not found.\n";
        return;
    }
    if (!askYesNo("Delete " + units[index].name + "?")) {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < unitCount - 1; i++) {
        units[i] = units[i + 1];
    }
    unitCount--;
    cout << "[OK] Unit deleted! Total units: " << unitCount << "\n";
}

// Finds the first available unit of the chosen type and sends it
void dispatchUnit() {
    printTitle("DISPATCH EMERGENCY UNIT");
    string type = chooseUnitType();
    string place = getText("Where is the emergency? ");
    for (int i = 0; i < unitCount; i++) {
        if (units[i].type == type && units[i].availability == "Available") {
            units[i].availability = "Unavailable";
            units[i].status = "Dispatched";
            cout << "[OK] " << units[i].name << " is on the way to " << place << "!\n";
            return;
        }
    }
    cout << "[!] Sorry, no available " << type << " right now.\n";
}

void returnUnit() {
    printTitle("RETURN UNIT TO STANDBY");
    int index = findUnit(getNumber("Enter Unit ID: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Unit not found.\n";
        return;
    }
    units[index].availability = "Available";
    units[index].status = "Standby";
    cout << "[OK] " << units[index].name << " is available again.\n";
}

void emergencyMenu() {
    int choice;
    do {
        printTitle("EMERGENCY SERVICE MANAGEMENT");
        cout << "[1] Add Unit\n[2] View Units\n[3] Update Unit\n[4] Delete Unit\n";
        cout << "[5] Dispatch Unit\n[6] Return Unit to Standby\n[0] Back\n";
        choice = getNumber("Enter your choice: ", 0, 6);
        if (choice == 1) addUnit();
        if (choice == 2) viewUnits();
        if (choice == 3) updateUnit();
        if (choice == 4) deleteUnit();
        if (choice == 5) dispatchUnit();
        if (choice == 6) returnUnit();
        if (choice != 0) pressEnter();
    } while (choice != 0);
}
