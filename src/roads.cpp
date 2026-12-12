#include "roads.h"
#include "algorithms.h"

Road roads[MAX];
int roadCount = 0;

// =====================================================================
//  MODULE 1: ROAD & TRANSPORTATION MANAGEMENT
// =====================================================================

string trafficLabel(int traffic) {
    if (traffic >= 7) return "High";
    if (traffic >= 4) return "Moderate";
    return "Light";
}

void printRoadHeader() {
    cout << left << setw(6) << "ID" << setw(20) << "Road Name" << setw(12) << "Location"
         << setw(15) << "Traffic" << "Condition\n";
    cout << "-----------------------------------------------------------------\n";
}

void printRoad(Road r) {
    cout << left << setw(6) << r.id << setw(20) << r.name << setw(12) << r.location
         << setw(15) << (to_string(r.traffic) + " (" + trafficLabel(r.traffic) + ")")
         << r.condition << "\n";
}

// Traversal: visit every road from index 0 to roadCount - 1
void viewRoads() {
    printTitle("ALL ROADS");
    if (roadCount == 0) {
        cout << "No roads yet.\n";
        return;
    }
    printRoadHeader();
    for (int i = 0; i < roadCount; i++) {
        printRoad(roads[i]);
    }
    cout << "Total roads: " << roadCount << "\n";
}

// LINEAR SEARCH by ID - returns the index, or -1 if not found
int linearSearchRoad(int id) {
    for (int i = 0; i < roadCount; i++) {
        if (roads[i].id == id) {
            return i;
        }
    }
    return -1;
}

string chooseCondition() {
    cout << "Road Condition: [1] Good  [2] Fair  [3] Poor  [4] Under Repair\n";
    int choice = getNumber("Choose: ", 1, 4);
    if (choice == 1) return "Good";
    if (choice == 2) return "Fair";
    if (choice == 3) return "Poor";
    return "Under Repair";
}

// INSERTION: add the new road at the end of the array
void addRoad() {
    printTitle("ADD ROAD");
    if (roadCount == MAX) {
        cout << "[!] The road list is full. Delete a road first.\n";
        return;
    }
    int id = getNumber("Road ID: ", 1, 99999);
    if (linearSearchRoad(id) != -1) {
        cout << "[!] Road ID " << id << " already exists.\n";
        return;
    }
    Road r;
    r.id = id;
    r.name = getText("Road Name: ");
    r.location = getText("Location: ");
    r.traffic = getNumber("Traffic Level (1-10): ", 1, 10);
    r.condition = chooseCondition();

    roads[roadCount] = r;
    roadCount++;
    cout << "[OK] Road added! Total roads: " << roadCount << "\n";
}

// UPDATING: use a pointer to change the road inside the array
void updateRoad() {
    printTitle("UPDATE ROAD");
    int id = getNumber("Enter Road ID to update: ", 1, 99999);
    int index = linearSearchRoad(id);
    if (index == -1) {
        cout << "[!] Road not found.\n";
        return;
    }

    Road *ptr = &roads[index];     // ptr holds the address of the road
    printRoadHeader();
    printRoad(*ptr);

    cout << "\n[1] Name  [2] Location  [3] Traffic Level  [4] Condition\n";
    int choice = getNumber("What do you want to update? ", 1, 4);
    if (choice == 1) ptr->name = getText("New Name: ");
    if (choice == 2) ptr->location = getText("New Location: ");
    if (choice == 3) ptr->traffic = getNumber("New Traffic Level (1-10): ", 1, 10);
    if (choice == 4) ptr->condition = chooseCondition();

    cout << "[OK] Road updated!\n";
    printRoadHeader();
    printRoad(*ptr);
}

// DELETION: move every road after the deleted one one step to the left
void deleteRoad() {
    printTitle("DELETE ROAD");
    int id = getNumber("Enter Road ID to delete: ", 1, 99999);
    int index = linearSearchRoad(id);
    if (index == -1) {
        cout << "[!] Road not found.\n";
        return;
    }
    printRoadHeader();
    printRoad(roads[index]);
    if (!askYesNo("Delete this road?")) {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < roadCount - 1; i++) {
        roads[i] = roads[i + 1];
    }
    roadCount--;
    cout << "[OK] Road deleted! Total roads: " << roadCount << "\n";
}

void searchRoad() {
    printTitle("SEARCH ROAD");
    int id = getNumber("Enter Road ID: ", 1, 99999);
    int index = linearSearchRoad(id);
    if (index == -1) {
        cout << "[!] Road ID " << id << " was not found.\n";
    } else {
        cout << "Found at index " << index << ":\n";
        printRoadHeader();
        printRoad(roads[index]);
    }
}

void roadMenu() {
    int choice;
    do {
        printTitle("ROAD & TRANSPORTATION MANAGEMENT");
        cout << "[1] Add Road\n";
        cout << "[2] View Roads\n";
        cout << "[3] Update Road\n";
        cout << "[4] Delete Road\n";
        cout << "[5] Search Road\n";
        cout << "[6] Sort Roads\n";
        cout << "[7] Road Connectivity Matrix\n";
        cout << "[0] Back\n";
        choice = getNumber("Enter your choice: ", 0, 7);
        if (choice == 1) addRoad();
        if (choice == 2) viewRoads();
        if (choice == 3) updateRoad();
        if (choice == 4) deleteRoad();
        if (choice == 5) searchRoad();
        if (choice == 6) sortRoads();
        if (choice == 7) matrixMenu();
        if (choice != 0 && choice != 7) pressEnter();
    } while (choice != 0);
}
