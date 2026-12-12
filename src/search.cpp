#include "roads.h"
#include "algorithms.h"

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
