// ============================================================================
//  algorithms.h  -  Searching and Sorting algorithms (written by hand)
//  Smart City Infrastructure System
//
//  Every record type (Road, Facility, EmergencyUnit, Utility, Request) has the
//  same three key fields:   int id;   std::string name;   std::string status;
//
//  So each algorithm is written ONCE as a function TEMPLATE. The compiler makes
//  a copy of the algorithm for each record type that uses it. This means the
//  same Bubble Sort code sorts roads, facilities, units, utilities and requests.
//
//  NOTE: We do NOT use std::sort or std::find. Every step is coded manually so
//  it can be explained during the defense. Templates must live in the header
//  file because the compiler needs the full code when it creates each copy.
// ============================================================================
#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <iostream>
#include <string>
#include "utils.h"

// ============================================================================
//  SEARCHING
// ============================================================================

// ----------------------------------------------------------------------------
// LINEAR SEARCH by ID                                    Time complexity: O(n)
// Checks each element one by one from index 0 until the ID is found.
// Works on UNSORTED data. Returns the index, or -1 if not found.
// 'comparisons' counts how many elements were checked.
// ----------------------------------------------------------------------------
template <typename T>
int linearSearchById(const T arr[], int n, int key, int& comparisons)
{
    comparisons = 0;
    for (int i = 0; i < n; i++)
    {
        comparisons++;
        if (arr[i].id == key)
            return i;          // found: stop immediately
    }
    return -1;                 // checked everything, not found
}

// ----------------------------------------------------------------------------
// LINEAR SEARCH by NAME (case-insensitive, partial match) Time complexity: O(n)
// Prints EVERY record whose name contains the key. Returns number of matches.
// ----------------------------------------------------------------------------
template <typename T>
int linearSearchByName(const T arr[], int n, const std::string& key,
                       int matchIndex[], int& comparisons)
{
    comparisons = 0;
    int found = 0;
    for (int i = 0; i < n; i++)
    {
        comparisons++;
        if (containsIgnoreCase(arr[i].name, key))
        {
            matchIndex[found] = i;   // remember where the match is
            found++;
        }
    }
    return found;
}

// ----------------------------------------------------------------------------
// BINARY SEARCH by ID                                Time complexity: O(log n)
// REQUIREMENT: the array MUST already be sorted by ID (ascending).
// Look at the middle element:
//   - equal   -> found
//   - smaller -> the key can only be in the RIGHT half
//   - bigger  -> the key can only be in the LEFT half
// Each step throws away half of the remaining elements.
// If 'trace' is true, every step is printed so the process can be shown.
// ----------------------------------------------------------------------------
template <typename T>
int binarySearchById(const T arr[], int n, int key, int& comparisons, bool trace)
{
    int low = 0;
    int high = n - 1;
    comparisons = 0;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;   // avoids overflow of (low+high)
        comparisons++;

        if (trace)
            std::cout << "   Step " << comparisons << ": low=" << low
                      << "  mid=" << mid << "  high=" << high
                      << "  -> checking ID " << arr[mid].id << "\n";

        if (arr[mid].id == key)
            return mid;                 // found
        else if (arr[mid].id < key)
            low = mid + 1;              // search right half
        else
            high = mid - 1;             // search left half
    }
    return -1;                          // not found
}

// Checks if the array is sorted by ID (needed before binary search). O(n)
template <typename T>
bool isSortedById(const T arr[], int n)
{
    for (int i = 1; i < n; i++)
        if (arr[i - 1].id > arr[i].id)
            return false;
    return true;
}

// ============================================================================
//  SORTING
// ============================================================================

// Swaps two records. Uses references so the ORIGINAL records are changed.
template <typename T>
void swapRecords(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

// ----------------------------------------------------------------------------
// BUBBLE SORT by ID (ascending)
//   Worst / Average: O(n^2)     Best (already sorted): O(n)
// Repeatedly compares neighbours and swaps them if they are in the wrong order.
// After each pass, the largest remaining ID "bubbles up" to the end.
// Optimisation: if a whole pass makes no swaps, the array is already sorted,
// so we stop early (that is why the best case is O(n)).
// ----------------------------------------------------------------------------
template <typename T>
void bubbleSortById(T arr[], int n, int& comparisons, int& swaps)
{
    comparisons = 0;
    swaps = 0;
    for (int pass = 0; pass < n - 1; pass++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++)   // last 'pass' items are done
        {
            comparisons++;
            if (arr[j].id > arr[j + 1].id)
            {
                swapRecords(arr[j], arr[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        if (!swapped)
            break;          // no swaps -> already sorted -> stop early
    }
}

// ----------------------------------------------------------------------------
// SELECTION SORT by NAME (A to Z, case-insensitive)
//   Best / Average / Worst: O(n^2)   (always scans the rest of the array)
// For each position i, find the SMALLEST name in the unsorted part
// (i..n-1) and swap it into position i.
// ----------------------------------------------------------------------------
template <typename T>
void selectionSortByName(T arr[], int n, int& comparisons, int& swaps)
{
    comparisons = 0;
    swaps = 0;
    for (int i = 0; i < n - 1; i++)
    {
        int minIndex = i;
        for (int j = i + 1; j < n; j++)
        {
            comparisons++;
            if (toLower(arr[j].name) < toLower(arr[minIndex].name))
                minIndex = j;
        }
        if (minIndex != i)
        {
            swapRecords(arr[i], arr[minIndex]);
            swaps++;
        }
    }
}

// ----------------------------------------------------------------------------
// INSERTION SORT by STATUS (A to Z), ties keep their original order (stable)
//   Worst / Average: O(n^2)     Best (already sorted): O(n)
// Like sorting playing cards in your hand: take the next record ("key") and
// shift bigger records one place to the right until the key's spot is found.
// ----------------------------------------------------------------------------
template <typename T>
void insertionSortByStatus(T arr[], int n, int& comparisons, int& shifts)
{
    comparisons = 0;
    shifts = 0;
    for (int i = 1; i < n; i++)
    {
        T key = arr[i];
        int j = i - 1;
        while (j >= 0)
        {
            comparisons++;
            if (toLower(arr[j].status) > toLower(key.status))
            {
                arr[j + 1] = arr[j];   // shift right
                shifts++;
                j--;
            }
            else
                break;
        }
        arr[j + 1] = key;              // insert in the gap
    }
}

// ============================================================================
//  INTERACTIVE SEARCH / SORT OPERATIONS
//  Used by every module's "Search" and "Sort" option AND by the
//  Search & Sort Center. 'display' is a FUNCTION POINTER: it points to the
//  table-printing function of the module (e.g. displayRoadTable), so the same
//  code can print any type of record.
// ============================================================================

template <typename T>
void doLinearSearchById(const T arr[], int n, void (*display)(const T[], int))
{
    if (n == 0) { std::cout << "\n   [!] No records to search.\n"; return; }
    int key = readInt("\nEnter ID to search: ", 0, 999999);
    int comparisons = 0;
    int index = linearSearchById(arr, n, key, comparisons);

    std::cout << "\n   Algorithm   : Linear Search  -  O(n)\n";
    std::cout << "   Comparisons : " << comparisons << " of " << n << " records\n";
    if (index == -1)
        std::cout << "   Result      : ID " << key << " was NOT found.\n";
    else
    {
        std::cout << "   Result      : Found at index " << index << "\n";
        display(&arr[index], 1);   // &arr[index] = address of that one record
    }
}

template <typename T>
void doLinearSearchByName(const T arr[], int n, void (*display)(const T[], int))
{
    if (n == 0) { std::cout << "\n   [!] No records to search.\n"; return; }
    std::string key = readLine("\nEnter name (or part of the name) to search: ");

    int* matchIndex = new int[n];          // dynamic array sized to the data
    int comparisons = 0;
    int found = linearSearchByName(arr, n, key, matchIndex, comparisons);

    std::cout << "\n   Algorithm   : Linear Search (name contains \"" << key << "\")  -  O(n)\n";
    std::cout << "   Comparisons : " << comparisons << " of " << n << " records\n";
    if (found == 0)
        std::cout << "   Result      : No record matched.\n";
    else
    {
        std::cout << "   Result      : " << found << " match(es)\n";
        T* results = new T[found];         // copy matches into a temporary array
        for (int i = 0; i < found; i++)
            results[i] = arr[matchIndex[i]];
        display(results, found);
        delete[] results;                  // release temporary memory
        results = nullptr;
    }
    delete[] matchIndex;
    matchIndex = nullptr;
}

template <typename T>
void doBinarySearchById(T arr[], int n, void (*display)(const T[], int))
{
    if (n == 0) { std::cout << "\n   [!] No records to search.\n"; return; }

    if (!isSortedById(arr, n))
    {
        int c, s;
        std::cout << "\n   NOTE: Binary Search only works on data SORTED by ID.\n"
                  << "         Sorting the records by ID first (Bubble Sort)...\n";
        bubbleSortById(arr, n, c, s);
    }
    int key = readInt("\nEnter ID to search: ", 0, 999999);
    int comparisons = 0;
    std::cout << "\n   Binary Search trace:\n";
    int index = binarySearchById(arr, n, key, comparisons, true);

    std::cout << "\n   Algorithm   : Binary Search  -  O(log n)\n";
    std::cout << "   Comparisons : " << comparisons << " (linear search could need up to "
              << n << ")\n";
    if (index == -1)
        std::cout << "   Result      : ID " << key << " was NOT found.\n";
    else
    {
        std::cout << "   Result      : Found at index " << index << "\n";
        display(&arr[index], 1);
    }
}

template <typename T>
void doSortById(T arr[], int n, void (*display)(const T[], int))
{
    if (n < 2) { std::cout << "\n   [!] Need at least 2 records to sort.\n"; return; }
    int comparisons, swaps;
    bubbleSortById(arr, n, comparisons, swaps);
    std::cout << "\n   Algorithm   : Bubble Sort by ID (ascending)  -  O(n^2), best case O(n)\n";
    std::cout << "   Comparisons : " << comparisons << "   Swaps: " << swaps << "\n";
    if (swaps == 0)
        std::cout << "   (Data was already sorted - stopped after 1 pass.)\n";
    display(arr, n);
}

template <typename T>
void doSortByName(T arr[], int n, void (*display)(const T[], int))
{
    if (n < 2) { std::cout << "\n   [!] Need at least 2 records to sort.\n"; return; }
    int comparisons, swaps;
    selectionSortByName(arr, n, comparisons, swaps);
    std::cout << "\n   Algorithm   : Selection Sort by Name (A-Z)  -  O(n^2)\n";
    std::cout << "   Comparisons : " << comparisons << "   Swaps: " << swaps << "\n";
    display(arr, n);
}

template <typename T>
void doSortByStatus(T arr[], int n, void (*display)(const T[], int))
{
    if (n < 2) { std::cout << "\n   [!] Need at least 2 records to sort.\n"; return; }
    int comparisons, shifts;
    insertionSortByStatus(arr, n, comparisons, shifts);
    std::cout << "\n   Algorithm   : Insertion Sort by Status (A-Z)  -  O(n^2), best case O(n)\n";
    std::cout << "   Comparisons : " << comparisons << "   Shifts: " << shifts << "\n";
    display(arr, n);
}

// Search sub-menu used inside each module
template <typename T>
void moduleSearchMenu(T arr[], int n, void (*display)(const T[], int), const std::string& what)
{
    printHeader("SEARCH " + what);
    std::cout << "[1] Linear Search by ID\n"
              << "[2] Linear Search by Name\n"
              << "[3] Binary Search by ID\n"
              << "[0] Back\n";
    int choice = readInt("Enter your choice: ", 0, 3);
    if (choice == 1) doLinearSearchById(arr, n, display);
    else if (choice == 2) doLinearSearchByName(arr, n, display);
    else if (choice == 3) doBinarySearchById(arr, n, display);
}

// Sort sub-menu used inside each module
template <typename T>
void moduleSortMenu(T arr[], int n, void (*display)(const T[], int), const std::string& what)
{
    printHeader("SORT " + what);
    std::cout << "[1] Sort by ID      (Bubble Sort)\n"
              << "[2] Sort by Name    (Selection Sort)\n"
              << "[3] Sort by Status  (Insertion Sort)\n"
              << "[0] Back\n";
    int choice = readInt("Enter your choice: ", 0, 3);
    if (choice == 1) doSortById(arr, n, display);
    else if (choice == 2) doSortByName(arr, n, display);
    else if (choice == 3) doSortByStatus(arr, n, display);
}

// ============================================================================
//  SEARCH & SORT CENTER helpers (defined in search.cpp and sorting.cpp)
//  dataset: 1 = Roads, 2 = Facilities, 3 = Emergency Units,
//           4 = Utilities, 5 = Citizen Requests
// ============================================================================
int  chooseDataset();                        // search.cpp
void centerSearch(int dataset, int method);  // search.cpp  (1 linear ID, 2 linear name, 3 binary)
void centerSort(int dataset, int key);       // sorting.cpp (1 ID, 2 Name, 3 Status)

#endif
