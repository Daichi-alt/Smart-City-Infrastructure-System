// ============================================================================
//  sorting.cpp  -  Sort dispatching for the Search & Sort Center
//  The sorting algorithms themselves are in include/algorithms.h:
//     Sort by ID     -> Bubble Sort     O(n^2)  (best O(n) when already sorted)
//     Sort by Name   -> Selection Sort  O(n^2)
//     Sort by Status -> Insertion Sort  O(n^2)  (best O(n) when already sorted)
// ============================================================================
#include "../include/algorithms.h"
#include "../include/roads.h"
#include "../include/facilities.h"
#include "../include/emergency.h"
#include "../include/utilities.h"
#include "../include/requests.h"

// Calls the correct algorithm for one record type
template <typename T>
static void sortBy(T arr[], int n, void (*display)(const T[], int), int key)
{
    if (key == 1) doSortById(arr, n, display);
    else if (key == 2) doSortByName(arr, n, display);
    else doSortByStatus(arr, n, display);
}

// key: 1 = ID, 2 = Name, 3 = Status
void centerSort(int dataset, int key)
{
    switch (dataset)
    {
        case 1: sortBy(roads, roadCount, displayRoadTable, key); break;
        case 2: sortBy(facilities, facilityCount, displayFacilityTable, key); break;
        case 3: sortBy(units, unitCount, displayUnitTable, key); break;
        case 4: sortBy(utilities, utilityCount, displayUtilityTable, key); break;
        case 5: sortBy(requests, requestCount, displayRequestTable, key); break;
    }
}
