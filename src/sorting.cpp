#include "roads.h"
#include "algorithms.h"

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
