#include "utilities.h"

Utility *utilities = nullptr;
int utilityCount = 0;
int utilityCapacity = 0;

// =====================================================================
//  MODULE 4: UTILITY MONITORING  (uses DYNAMIC MEMORY)
// =====================================================================

// Creates the dynamic array at the start of the program
void createUtilityArray(int size) {
    utilityCapacity = size;
    utilities = new Utility[utilityCapacity];
}

// When the array is full, make a bigger one (double the size)
void growUtilityArray() {
    int newCapacity = utilityCapacity * 2;
    Utility *bigger = new Utility[newCapacity];    // 1. make a bigger array

    for (int i = 0; i < utilityCount; i++) {       // 2. copy the old records
        bigger[i] = utilities[i];
    }

    delete[] utilities;                            // 3. free the old array
    utilities = bigger;                            // 4. point to the new array
    utilityCapacity = newCapacity;

    cout << "   [Memory] Array was full. New size: " << utilityCapacity << "\n";
}

// Frees the dynamic array before the program ends
void deleteUtilityArray() {
    delete[] utilities;
    utilities = nullptr;
}

string statusFromUsage(int usage) {
    if (usage >= 90) return "Critical";
    if (usage >= 75) return "Warning";
    return "Normal";
}

void insertUtility(Utility u) {
    if (utilityCount == utilityCapacity) {
        growUtilityArray();
    }
    utilities[utilityCount] = u;
    utilityCount++;
}

void loadSampleUtilities() {
    insertUtility({402, "Downtown Water Main", "Water",       "Downtown",   82, "Warning"});
    insertUtility({401, "North Power Grid",    "Electricity", "Northville", 55, "Normal"});
    insertUtility({405, "Eastport Substation", "Electricity", "Eastport",   95, "Critical"});
    insertUtility({403, "City Waste Pickup",   "Waste",       "Southgate",  60, "Normal"});
}

void printUtilityHeader() {
    cout << left << setw(6) << "ID" << setw(22) << "Utility Name" << setw(13) << "Type"
         << setw(12) << "Area" << setw(8) << "Usage" << "Status\n";
    cout << "---------------------------------------------------------------------\n";
}

void printUtility(Utility u) {
    cout << left << setw(6) << u.id << setw(22) << u.name << setw(13) << u.type
         << setw(12) << u.area << setw(8) << (to_string(u.usage) + "%") << u.status << "\n";
}

int findUtility(int id) {
    for (int i = 0; i < utilityCount; i++) {
        if (utilities[i].id == id) return i;
    }
    return -1;
}

string chooseUtilityType() {
    cout << "Type: [1] Water  [2] Electricity  [3] Waste  [4] Internet\n";
    int choice = getNumber("Choose: ", 1, 4);
    if (choice == 1) return "Water";
    if (choice == 2) return "Electricity";
    if (choice == 3) return "Waste";
    return "Internet";
}

void viewUtilities() {
    printTitle("ALL UTILITIES");
    if (utilityCount == 0) {
        cout << "No utilities yet.\n";
        return;
    }
    printUtilityHeader();
    for (int i = 0; i < utilityCount; i++) {
        printUtility(utilities[i]);
    }
    cout << "Total utilities: " << utilityCount << "\n";
}

void addUtility() {
    printTitle("ADD UTILITY");
    int id = getNumber("Utility ID: ", 1, 99999);
    if (findUtility(id) != -1) {
        cout << "[!] Utility ID " << id << " already exists.\n";
        return;
    }
    Utility u;
    u.id = id;
    u.name = getText("Utility Name: ");
    u.type = chooseUtilityType();
    u.area = getText("Area: ");
    u.usage = getNumber("Usage Level (0-100%): ", 0, 100);
    u.status = statusFromUsage(u.usage);
    insertUtility(u);
    cout << "[OK] Utility added with status: " << u.status << "\n";
}

void updateUtility() {
    printTitle("UPDATE UTILITY");
    int index = findUtility(getNumber("Enter Utility ID to update: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Utility not found.\n";
        return;
    }
    Utility *ptr = &utilities[index];
    printUtilityHeader();
    printUtility(*ptr);
    cout << "\n[1] Name  [2] Area  [3] Usage Level  [4] Set as Offline\n";
    int choice = getNumber("What do you want to update? ", 1, 4);
    if (choice == 1) ptr->name = getText("New Name: ");
    if (choice == 2) ptr->area = getText("New Area: ");
    if (choice == 3) {
        ptr->usage = getNumber("New Usage Level (0-100%): ", 0, 100);
        ptr->status = statusFromUsage(ptr->usage);
    }
    if (choice == 4) ptr->status = "Offline";
    cout << "[OK] Utility updated!\n";
}

void deleteUtility() {
    printTitle("DELETE UTILITY");
    int index = findUtility(getNumber("Enter Utility ID to delete: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Utility not found.\n";
        return;
    }
    if (!askYesNo("Delete " + utilities[index].name + "?")) {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < utilityCount - 1; i++) {
        utilities[i] = utilities[i + 1];
    }
    utilityCount--;
    cout << "[OK] Utility deleted! Total utilities: " << utilityCount << "\n";
}

void showMemoryStatus() {
    printTitle("DYNAMIC MEMORY STATUS");
    cout << "Address of the array (utilities) : " << utilities << "\n";
    cout << "Records stored                   : " << utilityCount << "\n";
    cout << "Array size (capacity)            : " << utilityCapacity << "\n";
    cout << "\nWhen the array is full, the program creates a bigger array\n";
    cout << "with new[], copies the records, and frees the old one with delete[].\n";
}

void utilityMenu() {
    int choice;
    do {
        printTitle("UTILITY MONITORING");
        cout << "[1] Add Utility\n[2] View Utilities\n[3] Update Utility\n";
        cout << "[4] Delete Utility\n[5] Dynamic Memory Status\n[0] Back\n";
        choice = getNumber("Enter your choice: ", 0, 5);
        if (choice == 1) addUtility();
        if (choice == 2) viewUtilities();
        if (choice == 3) updateUtility();
        if (choice == 4) deleteUtility();
        if (choice == 5) showMemoryStatus();
        if (choice != 0) pressEnter();
    } while (choice != 0);
}
