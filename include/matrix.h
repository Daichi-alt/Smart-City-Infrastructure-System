// ============================================================================
//  matrix.h  -  City District Connectivity Matrix (2D arrays)
//  Smart City Infrastructure System
//
//  The city has 5 districts. Two 5x5 ADJACENCY MATRICES are used:
//    roadMatrix[i][j]    = 1 if a direct ROAD connects district i and j
//    utilityMatrix[i][j] = 1 if a UTILITY LINE (water/power) connects i and j
//  Row = "from" district, Column = "to" district. Roads are two-way, so the
//  matrix is symmetric (m[i][j] == m[j][i]) and the diagonal is 0.
// ============================================================================
#ifndef MATRIX_H
#define MATRIX_H

#include <string>

const int DISTRICTS = 5;

extern const std::string districtCode[DISTRICTS];   // "A".."E"
extern const std::string districtName[DISTRICTS];   // "Downtown", ...
extern int roadMatrix[DISTRICTS][DISTRICTS];
extern int utilityMatrix[DISTRICTS][DISTRICTS];

// ---- matrix operations ----
void displayMatrix(const int m[][DISTRICTS], const std::string& title);    // O(n^2)
void addMatrices(const int a[][DISTRICTS], const int b[][DISTRICTS],
                 int result[][DISTRICTS]);                                  // O(n^2)
void multiplyMatrices(const int a[][DISTRICTS], const int b[][DISTRICTS],
                      int result[][DISTRICTS]);                             // O(n^3)
int  rowSum(const int m[][DISTRICTS], int row);                            // O(n)
int  columnSum(const int m[][DISTRICTS], int col);                         // O(n)
int  countLinks(const int m[][DISTRICTS]);                                 // O(n^2)
int  mostConnectedDistrict(const int m[][DISTRICTS]);                      // O(n^2)

// ---- menu ----
void matrixMenu();

#endif
