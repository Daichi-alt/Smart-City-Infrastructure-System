#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <iostream>
#include <string>
#include <iomanip>
#include <cctype>
#include <cstdlib>
using namespace std;

const int MAX = 50;
const int DISTRICTS = 5;

// Input helpers (main.cpp)
int getNumber(string message, int min, int max);
string getText(string message);
bool askYesNo(string message);
string toLowerCase(string text);
void pressEnter();
void printTitle(string title);

extern string districtNames[DISTRICTS];
extern int roadMatrix[DISTRICTS][DISTRICTS];
extern int utilityMatrix[DISTRICTS][DISTRICTS];

// Sorting (sorting.cpp)
void bubbleSortByID();
void selectionSortByName();
void insertionSortByCondition();
void sortRoads();

// Searching (search.cpp)
void linearSearchByName();
int binarySearchRoad(int id);
void searchSortCenter();

// Matrix (matrix.cpp)
void displayMatrix(int matrix[DISTRICTS][DISTRICTS], string title);
void roadsPerDistrict();
void matrixAddition();
void matrixMultiplication();
int chooseDistrict(string message);
void editConnection();
void matrixMenu();

#endif
