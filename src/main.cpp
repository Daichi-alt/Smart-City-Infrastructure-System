/*
    SMART CITY INFRASTRUCTURE SYSTEM
    Data Structures Final Project (C++)

    This program helps a city administrator manage:
      1. Roads and traffic
      2. Public facilities
      3. Emergency units
      4. Utilities (water, electricity, etc.)
      5. Citizen service requests

    Data structures used:
      - struct            : to group the details of one record
      - arrays            : to store many records (max 50 each)
      - pointers          : to point to a record and change it
      - dynamic memory    : utilities use new[] and delete[]
      - 2D array (matrix) : to show which districts are connected by roads
*/

#include "roads.h"
#include "facilities.h"
#include "emergency.h"
#include "utilities.h"
#include "requests.h"
#include "algorithms.h"

// =====================================================================
//  INPUT HELPERS (input validation)
// =====================================================================

// Asks for a whole number. Repeats until the input is valid and in range.
int getNumber(string message, int min, int max) {
    int number;
    while (true) {
        cout << message;
        cin >> number;

        if (cin.eof()) {               // input was closed, end the program
            exit(0);
        }
        if (cin.fail()) {              // user typed letters instead of a number
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "   [!] Invalid input. Please enter a number.\n";
        } else if (number < min || number > max) {
            cin.ignore(1000, '\n');
            cout << "   [!] Please enter a number from " << min << " to " << max << ".\n";
        } else {
            cin.ignore(1000, '\n');    // remove the Enter key left in the input
            return number;
        }
    }
}

// Asks for a line of text. Repeats if the user leaves it empty.
string getText(string message) {
    string text;
    while (true) {
        cout << message;
        getline(cin, text);
        if (cin.eof()) {
            exit(0);
        }
        if (text != "") {
            return text;
        }
        cout << "   [!] This field cannot be empty.\n";
    }
}

// Asks a Yes/No question. Returns true if the answer is Y.
bool askYesNo(string message) {
    while (true) {
        string answer = getText(message + " (Y/N): ");
        if (answer == "Y" || answer == "y") return true;
        if (answer == "N" || answer == "n") return false;
        cout << "   [!] Please type Y or N.\n";
    }
}

// Changes all letters to lowercase (used for searching by name)
string toLowerCase(string text) {
    int length = text.length();
    for (int i = 0; i < length; i++) {
        text[i] = tolower(text[i]);
    }
    return text;
}

void pressEnter() {
    cout << "\nPress Enter to continue...";
    string temp;
    getline(cin, temp);
    if (cin.eof()) exit(0);
}

void printTitle(string title) {
    cout << "\n==================================================\n";
    cout << "   " << title << "\n";
    cout << "==================================================\n";
}

// =====================================================================
//  SAMPLE DATA (so the system already has records to show)
// =====================================================================

void loadSampleData() {
    // Roads
    roads[0] = {104, "Rizal Avenue",      "Downtown",   9, "Fair"};
    roads[1] = {101, "Mabini Street",     "Northville", 4, "Good"};
    roads[2] = {107, "Bonifacio Highway", "Eastport",   8, "Poor"};
    roads[3] = {102, "Luna Road",         "Southgate",  2, "Good"};
    roads[4] = {105, "Quezon Boulevard",  "Downtown",   7, "Under Repair"};
    roads[5] = {103, "Del Pilar Lane",    "Westfield",  5, "Fair"};
    roads[6] = {106, "Aguinaldo Bypass",  "Eastport",   3, "Good"};
    roadCount = 7;

    // Facilities
    facilities[0] = {203, "City General Hospital", "Hospital",          "Downtown",   500,  "Open"};
    facilities[1] = {201, "Northville Elementary", "School",            "Northville", 800,  "Open"};
    facilities[2] = {205, "Eastport Covered Court", "Evacuation Center", "Eastport",  300,  "Open"};
    facilities[3] = {202, "Rizal Memorial Park",   "Park",              "Downtown",   1000, "Under Maintenance"};
    facilities[4] = {204, "City Hall",             "Government Office", "Downtown",   250,  "Open"};
    facilityCount = 5;

    // Emergency units
    units[0] = {302, "Medic One",    "Ambulance",     "Downtown",   "Available",   "Standby"};
    units[1] = {305, "Engine 5",     "Fire Truck",    "Eastport",   "Unavailable", "On Scene"};
    units[2] = {301, "Patrol Bravo", "Police Patrol", "Northville", "Available",   "Standby"};
    units[3] = {304, "Rescue Alpha", "Rescue Team",   "Southgate",  "Unavailable", "Dispatched"};
    units[4] = {303, "Medic Two",    "Ambulance",     "Westfield",  "Available",   "Standby"};
    unitCount = 5;

    // Requests
    requests[0] = {503, "Juan Dela Cruz", "Road Repair", "Rizal Avenue", "High",   "Pending"};
    requests[1] = {501, "Maria Santos",   "Water",       "Downtown",     "Medium", "Resolved"};
    requests[2] = {506, "Pedro Reyes",    "Electricity", "Eastport",     "High",   "In Progress"};
    requests[3] = {502, "Ana Garcia",     "Waste",       "Southgate",    "Low",    "Pending"};
    requests[4] = {505, "Jose Ramos",     "Safety",      "Northville",   "Medium", "Pending"};
    requestCount = 5;
}

// =====================================================================
//  CITY STATISTICS
// =====================================================================

void showStatistics() {
    printTitle("CITY STATISTICS");

    // Use a dynamic array to hold the traffic levels of all roads
    int highTraffic = 0;
    double average = 0;
    if (roadCount > 0) {
        int *trafficData = new int[roadCount];
        for (int i = 0; i < roadCount; i++) {
            trafficData[i] = roads[i].traffic;
        }
        int total = 0;
        for (int i = 0; i < roadCount; i++) {
            total = total + trafficData[i];
            if (trafficData[i] >= 7) highTraffic++;
        }
        average = (double)total / roadCount;
        delete[] trafficData;          // free the memory after using it
        trafficData = nullptr;
    }

    int openFacilities = 0;
    for (int i = 0; i < facilityCount; i++) {
        if (facilities[i].status == "Open") openFacilities++;
    }

    int availableUnits = 0;
    for (int i = 0; i < unitCount; i++) {
        if (units[i].availability == "Available") availableUnits++;
    }

    int criticalUtilities = 0;
    for (int i = 0; i < utilityCount; i++) {
        if (utilities[i].status == "Critical" || utilities[i].status == "Offline") criticalUtilities++;
    }

    int pending = 0, inProgress = 0, resolved = 0;
    for (int i = 0; i < requestCount; i++) {
        if (requests[i].status == "Pending") pending++;
        if (requests[i].status == "In Progress") inProgress++;
        if (requests[i].status == "Resolved") resolved++;
    }

    cout << left;
    cout << setw(30) << "Total Roads" << ": " << roadCount << "\n";
    cout << setw(30) << "High Traffic Roads" << ": " << highTraffic << "\n";
    cout << setw(30) << "Average Traffic Level" << ": " << fixed << setprecision(1) << average << " / 10\n";
    cout << setw(30) << "Public Facilities" << ": " << facilityCount << "\n";
    cout << setw(30) << "Open Facilities" << ": " << openFacilities << "\n";
    cout << setw(30) << "Emergency Units" << ": " << unitCount << "\n";
    cout << setw(30) << "Available Units" << ": " << availableUnits << "\n";
    cout << setw(30) << "Utilities" << ": " << utilityCount << "\n";
    cout << setw(30) << "Critical / Offline Utilities" << ": " << criticalUtilities << "\n";
    cout << setw(30) << "Pending Requests" << ": " << pending << "\n";
    cout << setw(30) << "In Progress Requests" << ": " << inProgress << "\n";
    cout << setw(30) << "Resolved Requests" << ": " << resolved << "\n";
    cout << "==================================================\n";
}

// =====================================================================
//  SYSTEM INFORMATION
// =====================================================================

void pointerDemo() {
    printTitle("POINTER DEMO");
    int value = 100;
    int *ptr = &value;          // ptr stores the address of value

    cout << "value  = " << value << "\n";
    cout << "&value = " << &value << "  (address of value)\n";
    cout << "ptr    = " << ptr << "  (ptr holds the same address)\n";
    cout << "*ptr   = " << *ptr << "  (value at that address)\n";

    *ptr = 250;                 // change value using the pointer
    cout << "\nAfter *ptr = 250, value is now " << value << "\n";
}

void dynamicMemoryDemo() {
    printTitle("DYNAMIC MEMORY DEMO");
    int size = getNumber("How many traffic readings? (1-10): ", 1, 10);

    int *readings = new int[size];          // create array while the program runs
    int total = 0;
    for (int i = 0; i < size; i++) {
        readings[i] = getNumber("Reading " + to_string(i + 1) + " (1-10): ", 1, 10);
        total = total + readings[i];
    }
    cout << "Average: " << fixed << setprecision(2) << (double)total / size << "\n";

    delete[] readings;                       // free the memory
    readings = nullptr;                      // so it does not point to freed memory
    cout << "Memory freed with delete[] and pointer set to nullptr.\n";
}

void systemInfo() {
    int choice;
    do {
        printTitle("SYSTEM INFORMATION");
        cout << "[1] About the System\n[2] Big-O Analysis\n[3] Pointer Demo\n[4] Dynamic Memory Demo\n[0] Back\n";
        choice = getNumber("Enter your choice: ", 0, 4);
        if (choice == 1) {
            printTitle("ABOUT THE SYSTEM");
            cout << "Smart City Infrastructure System\n";
            cout << "Data Structures Final Project - C++\n\n";
            cout << "Group Members:\n";
            cout << "  Alcantara, Lander\n  Barretto, Jomarie\n  Bebo, Mark Joseph S.\n";
            cout << "  Dagdag, Bencyl Nemenzo\n  Esguerra, Paula\n  Jovero, Mykhaylla\n";
            cout << "  Lopez-Carpio, Curt Vanderlei\n  Panda, Abdul Gaffur\n  Pedro, Ken Adrian L.\n";
        }
        if (choice == 2) {
            printTitle("BIG-O ANALYSIS");
            cout << left << setw(26) << "Operation" << "Complexity\n";
            cout << "------------------------------------\n";
            cout << setw(26) << "View records (traversal)" << "O(n)\n";
            cout << setw(26) << "Add record" << "O(1)\n";
            cout << setw(26) << "Delete record" << "O(n)\n";
            cout << setw(26) << "Linear Search" << "O(n)\n";
            cout << setw(26) << "Binary Search" << "O(log n)\n";
            cout << setw(26) << "Bubble Sort" << "O(n^2)\n";
            cout << setw(26) << "Selection Sort" << "O(n^2)\n";
            cout << setw(26) << "Insertion Sort" << "O(n^2)\n";
            cout << setw(26) << "Matrix display/addition" << "O(n^2)\n";
            cout << setw(26) << "Matrix multiplication" << "O(n^3)\n";
        }
        if (choice == 3) pointerDemo();
        if (choice == 4) dynamicMemoryDemo();
        if (choice != 0) pressEnter();
    } while (choice != 0);
}

// =====================================================================
//  MAIN DASHBOARD
// =====================================================================

int main() {
    loadSampleData();
    createUtilityArray(4);
    loadSampleUtilities();

    int choice;
    do {
        cout << "\n=========================================\n";
        cout << "    SMART CITY INFRASTRUCTURE SYSTEM\n";
        cout << "=========================================\n\n";
        cout << "[1] Road & Transportation Management\n";
        cout << "[2] Public Facility Management\n";
        cout << "[3] Emergency Service Management\n";
        cout << "[4] Utility Monitoring\n";
        cout << "[5] Citizen Service Requests\n";
        cout << "[6] City Statistics\n";
        cout << "[7] Search and Sort Records\n";
        cout << "[8] System Information\n";
        cout << "[0] Exit\n\n";
        choice = getNumber("Enter your choice: ", 0, 8);

        switch (choice) {
            case 1: roadMenu(); break;
            case 2: facilityMenu(); break;
            case 3: emergencyMenu(); break;
            case 4: utilityMenu(); break;
            case 5: requestMenu(); break;
            case 6: showStatistics(); pressEnter(); break;
            case 7: searchSortCenter(); break;
            case 8: systemInfo(); break;
        }
    } while (choice != 0);

    deleteUtilityArray();
    cout << "\nThank you for using the Smart City Infrastructure System!\n";
    return 0;
}
