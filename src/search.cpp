// ============================================================================
//  search.cpp  -  SEARCH & SORT CENTER (menu) + search dispatching
//  The algorithms themselves are in include/algorithms.h
// ============================================================================
#include <iostream>
#include <string>
#include "../include/algorithms.h"
#include "../include/statistics.h"
#include "../include/roads.h"
#include "../include/facilities.h"
#include "../include/emergency.h"
#include "../include/utilities.h"
#include "../include/requests.h"

using namespace std;

int chooseDataset()
{
    cout << "\nWhich records?\n"
         << "   [1] Roads\n   [2] Public Facilities\n   [3] Emergency Units\n"
         << "   [4] Utilities\n   [5] Citizen Requests\n";
    return readInt("   Choose (1-5): ", 1, 5);
}

// method: 1 = Linear Search by ID, 2 = Linear Search by Name, 3 = Binary Search by ID
void centerSearch(int dataset, int method)
{
    switch (dataset)
    {
        case 1:
            if (method == 1) doLinearSearchById(roads, roadCount, displayRoadTable);
            else if (method == 2) doLinearSearchByName(roads, roadCount, displayRoadTable);
            else doBinarySearchById(roads, roadCount, displayRoadTable);
            break;
        case 2:
            if (method == 1) doLinearSearchById(facilities, facilityCount, displayFacilityTable);
            else if (method == 2) doLinearSearchByName(facilities, facilityCount, displayFacilityTable);
            else doBinarySearchById(facilities, facilityCount, displayFacilityTable);
            break;
        case 3:
            if (method == 1) doLinearSearchById(units, unitCount, displayUnitTable);
            else if (method == 2) doLinearSearchByName(units, unitCount, displayUnitTable);
            else doBinarySearchById(units, unitCount, displayUnitTable);
            break;
        case 4:
            if (method == 1) doLinearSearchById(utilities, utilityCount, displayUtilityTable);
            else if (method == 2) doLinearSearchByName(utilities, utilityCount, displayUtilityTable);
            else doBinarySearchById(utilities, utilityCount, displayUtilityTable);
            break;
        case 5:
            if (method == 1) doLinearSearchById(requests, requestCount, displayRequestTable);
            else if (method == 2) doLinearSearchByName(requests, requestCount, displayRequestTable);
            else doBinarySearchById(requests, requestCount, displayRequestTable);
            break;
    }
}

static void explainSearch()
{
    printHeader("LINEAR vs BINARY SEARCH");
    cout << "LINEAR SEARCH  - O(n)\n"
         << "  Checks records one by one from the start. Works on ANY order.\n"
         << "  Worst case: n comparisons (record is last or missing).\n\n"
         << "BINARY SEARCH  - O(log n)\n"
         << "  Needs records SORTED by the key. Checks the middle record and\n"
         << "  throws away the half that cannot contain the key.\n"
         << "  50 records -> at most 6 comparisons (2^6 = 64 >= 50).\n\n"
         << "Binary search is faster on big sorted data, but linear search is\n"
         << "simpler and does not need the data to be sorted first.\n";
}

void searchSortCenter()
{
    int choice;
    do
    {
        printHeader("SEARCH & SORT CENTER");
        cout << "[1] Linear Search\n"
             << "[2] Binary Search\n"
             << "[3] Sort by ID\n"
             << "[4] Sort by Name\n"
             << "[5] Sort by Status\n"
             << "[6] Explain Linear vs Binary Search\n"
             << "[0] Back\n";
        choice = readInt("Enter your choice: ", 0, 6);

        if (choice == 1)
        {
            int dataset = chooseDataset();
            cout << "\n   [1] Search by ID\n   [2] Search by Name\n";
            int by = readInt("   Choose (1-2): ", 1, 2);
            centerSearch(dataset, by);
        }
        else if (choice == 2) centerSearch(chooseDataset(), 3);
        else if (choice >= 3 && choice <= 5) centerSort(chooseDataset(), choice - 2);
        else if (choice == 6) explainSearch();

        if (choice != 0) pauseScreen();
    } while (choice != 0);
}
