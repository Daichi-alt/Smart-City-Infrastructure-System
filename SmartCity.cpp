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

#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include <cstdlib>
using namespace std;

const int MAX = 50;          // maximum records for each fixed array
const int DISTRICTS = 5;     // number of districts in the matrix

// =====================================================================
//  STRUCTURES
// =====================================================================

struct Road {
    int id;
    string name;
    string location;
    int traffic;          // 1 (light) to 10 (heavy)
    string condition;     // Good, Fair, Poor, Under Repair
};

struct Facility {
    int id;
    string name;
    string type;          // School, Hospital, Park, Government Office, Evacuation Center
    string location;
    int capacity;
    string status;        // Open, Closed, Under Maintenance
};

struct EmergencyUnit {
    int id;
    string name;
    string type;          // Ambulance, Fire Truck, Police Patrol, Rescue Team
    string location;
    string availability;  // Available, Unavailable
    string status;        // Standby, Dispatched, On Scene
};

struct Utility {
    int id;
    string name;
    string type;          // Water, Electricity, Waste, Internet
    string area;
    int usage;            // 0 to 100 percent
    string status;        // Normal, Warning, Critical, Offline
};

struct Request {
    int id;
    string requester;
    string category;      // Road Repair, Water, Electricity, Waste, Safety, Other
    string location;
    string priority;      // Low, Medium, High
    string status;        // Pending, In Progress, Resolved
};

// =====================================================================
//  GLOBAL DATA
// =====================================================================

// Fixed-size arrays (static arrays)
Road roads[MAX];
int roadCount = 0;

Facility facilities[MAX];
int facilityCount = 0;

EmergencyUnit units[MAX];
int unitCount = 0;

Request requests[MAX];
int requestCount = 0;

// Dynamic array for utilities (created with new, can grow when full)
Utility *utilities = nullptr;
int utilityCount = 0;
int utilityCapacity = 0;

// Matrix: 1 = there is a direct road between two districts, 0 = none
string districtNames[DISTRICTS] = {"Downtown", "Northville", "Eastport", "Southgate", "Westfield"};

int roadMatrix[DISTRICTS][DISTRICTS] = {
    {0, 1, 1, 1, 0},
    {1, 0, 1, 0, 0},
    {1, 1, 0, 0, 0},
    {1, 0, 0, 0, 1},
    {0, 0, 0, 1, 0}
};

// Matrix: 1 = there is a water/power line between two districts
int utilityMatrix[DISTRICTS][DISTRICTS] = {
    {0, 1, 0, 1, 1},
    {1, 0, 0, 0, 0},
    {0, 0, 0, 1, 0},
    {1, 0, 1, 0, 0},
    {1, 0, 0, 0, 0}
};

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

// =====================================================================
//  SORTING ALGORITHMS (used on the roads)
// =====================================================================

// BUBBLE SORT by ID - compare two neighbors and swap if they are in the wrong order
void bubbleSortByID() {
    for (int i = 0; i < roadCount - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < roadCount - 1 - i; j++) {
            if (roads[j].id > roads[j + 1].id) {
                Road temp = roads[j];
                roads[j] = roads[j + 1];
                roads[j + 1] = temp;
                swapped = true;
            }
        }
        if (swapped == false) {
            break;      // no swaps means the array is already sorted
        }
    }
}

// SELECTION SORT by Name - find the smallest name and put it in front
void selectionSortByName() {
    for (int i = 0; i < roadCount - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < roadCount; j++) {
            if (roads[j].name < roads[minIndex].name) {
                minIndex = j;
            }
        }
        Road temp = roads[i];
        roads[i] = roads[minIndex];
        roads[minIndex] = temp;
    }
}

// INSERTION SORT by Condition - insert each road in its correct place
void insertionSortByCondition() {
    for (int i = 1; i < roadCount; i++) {
        Road key = roads[i];
        int j = i - 1;
        while (j >= 0 && roads[j].condition > key.condition) {
            roads[j + 1] = roads[j];
            j--;
        }
        roads[j + 1] = key;
    }
}

void sortRoads() {
    printTitle("SORT ROADS");
    cout << "[1] By ID (Bubble Sort)\n[2] By Name (Selection Sort)\n[3] By Condition (Insertion Sort)\n";
    int choice = getNumber("Choose: ", 1, 3);
    if (choice == 1) bubbleSortByID();
    if (choice == 2) selectionSortByName();
    if (choice == 3) insertionSortByCondition();
    cout << "[OK] Roads sorted!\n";
    viewRoads();
}

// =====================================================================
//  MATRIX: DISTRICT CONNECTIVITY
// =====================================================================

void displayMatrix(int matrix[DISTRICTS][DISTRICTS], string title) {
    cout << "\n" << title << "\n\n";
    cout << setw(12) << " ";
    for (int j = 0; j < DISTRICTS; j++) {
        cout << setw(11) << districtNames[j];
    }
    cout << "\n";
    for (int i = 0; i < DISTRICTS; i++) {
        cout << left << setw(12) << districtNames[i] << right;
        for (int j = 0; j < DISTRICTS; j++) {
            cout << setw(11) << matrix[i][j];
        }
        cout << left << "\n";
    }
}

// Row processing: the sum of a row = number of roads of that district
void roadsPerDistrict() {
    printTitle("ROADS PER DISTRICT (ROW SUM)");
    int most = 0;
    int mostIndex = 0;
    for (int i = 0; i < DISTRICTS; i++) {
        int total = 0;
        for (int j = 0; j < DISTRICTS; j++) {
            total = total + roadMatrix[i][j];
        }
        cout << left << setw(12) << districtNames[i] << ": " << total << " road(s)\n";
        if (total > most) {
            most = total;
            mostIndex = i;
        }
    }
    cout << "\nMost connected district: " << districtNames[mostIndex] << "\n";
}

// Matrix addition: road matrix + utility matrix
void matrixAddition() {
    printTitle("MATRIX ADDITION (ROADS + UTILITY LINES)");
    int result[DISTRICTS][DISTRICTS];
    for (int i = 0; i < DISTRICTS; i++) {
        for (int j = 0; j < DISTRICTS; j++) {
            result[i][j] = roadMatrix[i][j] + utilityMatrix[i][j];
        }
    }
    displayMatrix(roadMatrix, "Road Matrix:");
    displayMatrix(utilityMatrix, "Utility Line Matrix:");
    displayMatrix(result, "Result (Road + Utility):");
    cout << "\n2 = connected by road AND utility line, 1 = only one, 0 = none\n";
}

// Matrix multiplication: road matrix x road matrix = routes with one stop
void matrixMultiplication() {
    printTitle("MATRIX MULTIPLICATION (ROADS x ROADS)");
    int result[DISTRICTS][DISTRICTS];
    for (int i = 0; i < DISTRICTS; i++) {
        for (int j = 0; j < DISTRICTS; j++) {
            result[i][j] = 0;
            for (int k = 0; k < DISTRICTS; k++) {
                result[i][j] = result[i][j] + roadMatrix[i][k] * roadMatrix[k][j];
            }
        }
    }
    displayMatrix(result, "Result (Road x Road):");
    cout << "\nEach number = how many ways to go from one district to another\n";
    cout << "passing through exactly ONE other district.\n";
}

int chooseDistrict(string message) {
    cout << message << "\n";
    for (int i = 0; i < DISTRICTS; i++) {
        cout << "   [" << i + 1 << "] " << districtNames[i] << "\n";
    }
    return getNumber("Choose: ", 1, DISTRICTS) - 1;
}

void editConnection() {
    printTitle("ADD / REMOVE ROAD CONNECTION");
    int a = chooseDistrict("From district:");
    int b = chooseDistrict("To district:");
    if (a == b) {
        cout << "[!] A district cannot connect to itself.\n";
        return;
    }
    int value = getNumber("Enter 1 to connect or 0 to remove: ", 0, 1);
    roadMatrix[a][b] = value;     // roads are two-way,
    roadMatrix[b][a] = value;     // so we update both sides
    cout << "[OK] Connection updated!\n";
    displayMatrix(roadMatrix, "Road Matrix:");
}

void matrixMenu() {
    int choice;
    do {
        printTitle("CITY ROAD CONNECTIVITY MATRIX");
        cout << "[1] Display Road Matrix\n";
        cout << "[2] Roads per District (Row Sum)\n";
        cout << "[3] Matrix Addition\n";
        cout << "[4] Matrix Multiplication\n";
        cout << "[5] Add / Remove Road Connection\n";
        cout << "[0] Back\n";
        choice = getNumber("Enter your choice: ", 0, 5);
        if (choice == 1) displayMatrix(roadMatrix, "Road Matrix (1 = connected, 0 = not connected):");
        if (choice == 2) roadsPerDistrict();
        if (choice == 3) matrixAddition();
        if (choice == 4) matrixMultiplication();
        if (choice == 5) editConnection();
        if (choice != 0) pressEnter();
    } while (choice != 0);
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

// =====================================================================
//  MODULE 5: CITIZEN SERVICE REQUESTS
// =====================================================================

void printRequestHeader() {
    cout << left << setw(6) << "ID" << setw(17) << "Requester" << setw(13) << "Category"
         << setw(15) << "Location" << setw(10) << "Priority" << "Status\n";
    cout << "---------------------------------------------------------------------\n";
}

void printRequest(Request r) {
    cout << left << setw(6) << r.id << setw(17) << r.requester << setw(13) << r.category
         << setw(15) << r.location << setw(10) << r.priority << r.status << "\n";
}

int findRequest(int id) {
    for (int i = 0; i < requestCount; i++) {
        if (requests[i].id == id) return i;
    }
    return -1;
}

void viewRequests() {
    printTitle("ALL SERVICE REQUESTS");
    if (requestCount == 0) {
        cout << "No requests yet.\n";
        return;
    }
    printRequestHeader();
    for (int i = 0; i < requestCount; i++) {
        printRequest(requests[i]);
    }
    cout << "Total requests: " << requestCount << "\n";
}

void addRequest() {
    printTitle("NEW SERVICE REQUEST");
    if (requestCount == MAX) {
        cout << "[!] The request list is full.\n";
        return;
    }
    // The new ID is the biggest ID + 1
    int newID = 501;
    for (int i = 0; i < requestCount; i++) {
        if (requests[i].id >= newID) newID = requests[i].id + 1;
    }
    Request r;
    r.id = newID;
    cout << "Request ID: " << r.id << "\n";
    r.requester = getText("Your Name: ");
    cout << "Category: [1] Road Repair  [2] Water  [3] Electricity  [4] Waste  [5] Safety  [6] Other\n";
    int c = getNumber("Choose: ", 1, 6);
    if (c == 1) r.category = "Road Repair";
    if (c == 2) r.category = "Water";
    if (c == 3) r.category = "Electricity";
    if (c == 4) r.category = "Waste";
    if (c == 5) r.category = "Safety";
    if (c == 6) r.category = "Other";
    r.location = getText("Location: ");
    cout << "Priority: [1] Low  [2] Medium  [3] High\n";
    int p = getNumber("Choose: ", 1, 3);
    if (p == 1) r.priority = "Low";
    if (p == 2) r.priority = "Medium";
    if (p == 3) r.priority = "High";
    r.status = "Pending";             // every new request starts as Pending
    requests[requestCount] = r;
    requestCount++;
    cout << "[OK] Request #" << r.id << " submitted!\n";
}

void updateRequestStatus() {
    printTitle("UPDATE REQUEST STATUS");
    int index = findRequest(getNumber("Enter Request ID: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Request not found.\n";
        return;
    }
    Request *ptr = &requests[index];
    printRequestHeader();
    printRequest(*ptr);
    cout << "New Status: [1] Pending  [2] In Progress  [3] Resolved\n";
    int s = getNumber("Choose: ", 1, 3);
    if (s == 1) ptr->status = "Pending";
    if (s == 2) ptr->status = "In Progress";
    if (s == 3) ptr->status = "Resolved";
    cout << "[OK] Request #" << ptr->id << " is now " << ptr->status << ".\n";
}

void deleteRequest() {
    printTitle("DELETE REQUEST");
    int index = findRequest(getNumber("Enter Request ID to delete: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Request not found.\n";
        return;
    }
    if (!askYesNo("Delete request #" + to_string(requests[index].id) + "?")) {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < requestCount - 1; i++) {
        requests[i] = requests[i + 1];
    }
    requestCount--;
    cout << "[OK] Request deleted! Total requests: " << requestCount << "\n";
}

void searchRequest() {
    printTitle("SEARCH REQUEST");
    int index = findRequest(getNumber("Enter Request ID: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Request not found.\n";
    } else {
        printRequestHeader();
        printRequest(requests[index]);
    }
}

void requestMenu() {
    int choice;
    do {
        printTitle("CITIZEN SERVICE REQUESTS");
        cout << "[1] New Request\n[2] View Requests\n[3] Update Request Status\n";
        cout << "[4] Delete Request\n[5] Search Request\n[0] Back\n";
        choice = getNumber("Enter your choice: ", 0, 5);
        if (choice == 1) addRequest();
        if (choice == 2) viewRequests();
        if (choice == 3) updateRequestStatus();
        if (choice == 4) deleteRequest();
        if (choice == 5) searchRequest();
        if (choice != 0) pressEnter();
    } while (choice != 0);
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
//  SEARCH & SORT CENTER (works on the road records)
// =====================================================================

// Linear search by name (shows all roads that contain the word)
void linearSearchByName() {
    string key = toLowerCase(getText("Enter road name (or part of it): "));
    int found = 0;
    printRoadHeader();
    for (int i = 0; i < roadCount; i++) {
        string name = toLowerCase(roads[i].name);
        if (name.find(key) != string::npos) {     // the word is inside the name
            printRoad(roads[i]);
            found++;
        }
    }
    cout << found << " road(s) found.\n";
}

// BINARY SEARCH by ID - the roads must be sorted by ID first
int binarySearchRoad(int id) {
    int low = 0;
    int high = roadCount - 1;
    int step = 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        cout << "   Step " << step << ": checking index " << mid << " (ID " << roads[mid].id << ")\n";
        step++;
        if (roads[mid].id == id) {
            return mid;                 // found
        } else if (roads[mid].id < id) {
            low = mid + 1;              // search the right half
        } else {
            high = mid - 1;             // search the left half
        }
    }
    return -1;                          // not found
}

void searchSortCenter() {
    int choice;
    do {
        printTitle("SEARCH & SORT CENTER");
        cout << "[1] Linear Search\n";
        cout << "[2] Binary Search\n";
        cout << "[3] Sort by ID\n";
        cout << "[4] Sort by Name\n";
        cout << "[5] Sort by Status\n";
        cout << "[0] Back\n";
        choice = getNumber("Enter your choice: ", 0, 5);

        if (choice == 1) {
            cout << "[1] Search by ID  [2] Search by Name\n";
            int type = getNumber("Choose: ", 1, 2);
            if (type == 1) {
                searchRoad();
            } else {
                linearSearchByName();
            }
        }
        if (choice == 2) {
            cout << "Binary search needs sorted data, so the roads are sorted by ID first.\n";
            bubbleSortByID();
            int id = getNumber("Enter Road ID: ", 1, 99999);
            int index = binarySearchRoad(id);
            if (index == -1) {
                cout << "[!] Road ID " << id << " was not found.\n";
            } else {
                cout << "Found at index " << index << ":\n";
                printRoadHeader();
                printRoad(roads[index]);
            }
        }
        if (choice == 3) {
            bubbleSortByID();
            cout << "Sorted by ID using Bubble Sort.\n";
            viewRoads();
        }
        if (choice == 4) {
            selectionSortByName();
            cout << "Sorted by Name using Selection Sort.\n";
            viewRoads();
        }
        if (choice == 5) {
            insertionSortByCondition();
            cout << "Sorted by Status (Condition) using Insertion Sort.\n";
            viewRoads();
        }
        if (choice != 0) pressEnter();
    } while (choice != 0);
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
