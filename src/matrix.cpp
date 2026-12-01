// ============================================================================
//  matrix.cpp  -  City District Connectivity Matrix (2D ARRAYS)
//
//  Rows    = the district a road STARTS from
//  Columns = the district a road GOES to
//  Value 1 = a direct link exists, 0 = no direct link.
//
//  Operations implemented:
//    * Matrix display ................. nested loops          O(n^2)
//    * Row / column processing ........ links per district    O(n) per row
//    * Matrix addition ................ road + utility links  O(n^2)
//    * Matrix multiplication .......... road x road = 2-step  O(n^3)
//    * Update (add / remove a link) ... keeps it symmetric    O(1)
// ============================================================================
#include <iostream>
#include <iomanip>
#include <string>
#include "../include/matrix.h"
#include "../include/utils.h"

using namespace std;

const string districtCode[DISTRICTS] = { "A", "B", "C", "D", "E" };
const string districtName[DISTRICTS] = { "Downtown", "Northville", "Eastport", "Southgate", "Westfield" };

//                     A  B  C  D  E
int roadMatrix[DISTRICTS][DISTRICTS] = {
                     { 0, 1, 1, 1, 0 },   // A Downtown
                     { 1, 0, 1, 0, 0 },   // B Northville
                     { 1, 1, 0, 0, 0 },   // C Eastport
                     { 1, 0, 0, 0, 1 },   // D Southgate
                     { 0, 0, 0, 1, 0 } }; // E Westfield

int utilityMatrix[DISTRICTS][DISTRICTS] = {
                     { 0, 1, 0, 1, 1 },
                     { 1, 0, 0, 0, 0 },
                     { 0, 0, 0, 1, 0 },
                     { 1, 0, 1, 0, 0 },
                     { 1, 0, 0, 0, 0 } };

static void printLegend()
{
    cout << "Legend: ";
    for (int i = 0; i < DISTRICTS; i++)
        cout << districtCode[i] << "=" << districtName[i] << (i < DISTRICTS - 1 ? ", " : "\n");
}

// Nested loops visit every cell: n rows x n columns = O(n^2)
void displayMatrix(const int m[][DISTRICTS], const string& title)
{
    cout << right;   // numbers right-aligned in each column
    cout << "\n" << title << "\n\n     ";
    for (int j = 0; j < DISTRICTS; j++)
        cout << setw(4) << districtCode[j];
    cout << "\n     ";
    for (int j = 0; j < DISTRICTS; j++)
        cout << "----";
    cout << "\n";
    for (int i = 0; i < DISTRICTS; i++)
    {
        cout << "  " << districtCode[i] << " |";
        for (int j = 0; j < DISTRICTS; j++)
            cout << setw(4) << m[i][j];
        cout << "\n";
    }
    cout << "\n";
    printLegend();
}

// result[i][j] = a[i][j] + b[i][j]
void addMatrices(const int a[][DISTRICTS], const int b[][DISTRICTS], int result[][DISTRICTS])
{
    for (int i = 0; i < DISTRICTS; i++)
        for (int j = 0; j < DISTRICTS; j++)
            result[i][j] = a[i][j] + b[i][j];
}

// result[i][j] = sum over k of a[i][k] * b[k][j]
// For an adjacency matrix, (A x A)[i][j] = number of routes from i to j
// that pass through exactly ONE middle district.
void multiplyMatrices(const int a[][DISTRICTS], const int b[][DISTRICTS], int result[][DISTRICTS])
{
    for (int i = 0; i < DISTRICTS; i++)
        for (int j = 0; j < DISTRICTS; j++)
        {
            result[i][j] = 0;
            for (int k = 0; k < DISTRICTS; k++)
                result[i][j] += a[i][k] * b[k][j];
        }
}

int rowSum(const int m[][DISTRICTS], int row)
{
    int sum = 0;
    for (int j = 0; j < DISTRICTS; j++)
        sum += m[row][j];
    return sum;
}

int columnSum(const int m[][DISTRICTS], int col)
{
    int sum = 0;
    for (int i = 0; i < DISTRICTS; i++)
        sum += m[i][col];
    return sum;
}

// Each two-way link appears twice (m[i][j] and m[j][i]), so count the
// upper triangle only.
int countLinks(const int m[][DISTRICTS])
{
    int links = 0;
    for (int i = 0; i < DISTRICTS; i++)
        for (int j = i + 1; j < DISTRICTS; j++)
            if (m[i][j] > 0)
                links++;
    return links;
}

int mostConnectedDistrict(const int m[][DISTRICTS])
{
    int best = 0;
    for (int i = 1; i < DISTRICTS; i++)
        if (rowSum(m, i) > rowSum(m, best))
            best = i;
    return best;
}

// Lets the user type A-E (or a-e). Returns the row/column index 0..4.
static int readDistrict(const string& prompt)
{
    while (true)
    {
        string s = readLine(prompt);
        if (s.length() == 1)
        {
            char c = s[0];
            if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
            if (c >= 'A' && c < 'A' + DISTRICTS)
                return c - 'A';
        }
        cout << "   [!] Enter a district letter from A to " << (char)('A' + DISTRICTS - 1) << ".\n";
    }
}

static void editRoadLink()
{
    printHeader("ADD / REMOVE ROAD CONNECTION");
    printLegend();
    int from = readDistrict("From district (A-E): ");
    int to = readDistrict("To district (A-E): ");
    if (from == to)
    {
        cout << "[!] A district cannot be connected to itself (diagonal must stay 0).\n";
        return;
    }
    int value = readInt("Set connection (1 = connected, 0 = no road): ", 0, 1);
    roadMatrix[from][to] = value;      // roads are two-way, so update BOTH cells
    roadMatrix[to][from] = value;
    cout << "[OK] " << districtName[from] << " <-> " << districtName[to]
         << (value ? " is now CONNECTED.\n" : " connection REMOVED.\n");
    displayMatrix(roadMatrix, "UPDATED ROAD CONNECTIVITY MATRIX");
}

static void connectionsPerDistrict()
{
    printHeader("ROW / COLUMN PROCESSING");
    cout << left << setw(14) << "District" << setw(12) << "Row Sum" << setw(12) << "Column Sum"
         << "Meaning\n";
    printLine('-', 60);
    for (int i = 0; i < DISTRICTS; i++)
    {
        cout << setw(14) << (districtCode[i] + " " + districtName[i])
             << setw(12) << rowSum(roadMatrix, i)
             << setw(12) << columnSum(roadMatrix, i)
             << rowSum(roadMatrix, i) << " direct road(s)\n";
    }
    printLine('-', 60);
    int best = mostConnectedDistrict(roadMatrix);
    cout << "Total two-way road links : " << countLinks(roadMatrix) << "\n";
    cout << "Most connected district  : " << districtName[best]
         << " (" << rowSum(roadMatrix, best) << " roads)\n";
    cout << "\nRow sum = roads leaving a district, column sum = roads entering it.\n"
         << "They are equal because every road is two-way (symmetric matrix).\n";
}

static void combinedMatrix()
{
    printHeader("MATRIX ADDITION");
    int combined[DISTRICTS][DISTRICTS];
    addMatrices(roadMatrix, utilityMatrix, combined);
    displayMatrix(roadMatrix, "Road Matrix (R)");
    displayMatrix(utilityMatrix, "Utility Line Matrix (U)");
    displayMatrix(combined, "Combined Infrastructure Matrix  (R + U)");
    cout << "\nValue 2 = linked by BOTH road and utility line, 1 = only one, 0 = none.\n";
}

static void twoStepRoutes()
{
    printHeader("MATRIX MULTIPLICATION");
    int routes[DISTRICTS][DISTRICTS];
    multiplyMatrices(roadMatrix, roadMatrix, routes);
    displayMatrix(roadMatrix, "Road Matrix (R)");
    displayMatrix(routes, "Two-Step Routes  (R x R)");
    cout << "\nEach cell shows how many routes go from the row district to the column\n"
         << "district passing through exactly ONE other district.\n"
         << "Diagonal value = number of direct neighbours (go there and come back).\n";
}

static void checkRoute()
{
    printHeader("CHECK ROUTE BETWEEN DISTRICTS");
    printLegend();
    int from = readDistrict("From district (A-E): ");
    int to = readDistrict("To district (A-E): ");
    if (from == to) { cout << "You are already in " << districtName[from] << ".\n"; return; }

    if (roadMatrix[from][to] == 1)
    {
        cout << "[DIRECT] There is a direct road from " << districtName[from]
             << " to " << districtName[to] << ".\n";
        return;
    }
    bool found = false;
    for (int k = 0; k < DISTRICTS; k++)      // look for a middle district k
    {
        if (roadMatrix[from][k] == 1 && roadMatrix[k][to] == 1)
        {
            cout << "[VIA] " << districtName[from] << " -> " << districtName[k]
                 << " -> " << districtName[to] << "\n";
            found = true;
        }
    }
    if (!found)
        cout << "[!] No direct or one-stop route from " << districtName[from]
             << " to " << districtName[to] << ".\n";
}

void matrixMenu()
{
    int choice;
    do
    {
        printHeader("CITY DISTRICT CONNECTIVITY MATRIX");
        cout << "[1] Display Road Connectivity Matrix\n"
             << "[2] Display Utility Connection Matrix\n"
             << "[3] Add / Remove Road Connection\n"
             << "[4] Connections per District (Row/Column Processing)\n"
             << "[5] Combined Infrastructure Matrix (Matrix Addition)\n"
             << "[6] Two-Step Routes (Matrix Multiplication)\n"
             << "[7] Check Route Between Two Districts\n"
             << "[0] Back\n";
        choice = readInt("Enter your choice: ", 0, 7);
        switch (choice)
        {
            case 1: displayMatrix(roadMatrix, "ROAD CONNECTIVITY MATRIX"); break;
            case 2: displayMatrix(utilityMatrix, "UTILITY CONNECTION MATRIX"); break;
            case 3: editRoadLink(); break;
            case 4: connectionsPerDistrict(); break;
            case 5: combinedMatrix(); break;
            case 6: twoStepRoutes(); break;
            case 7: checkRoute(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}
