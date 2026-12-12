#include "algorithms.h"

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
