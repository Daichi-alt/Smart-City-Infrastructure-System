#ifndef UTILS_H
#define UTILS_H
#include <string>
const int MAX_RECORDS = 50;
int readInt(const std::string& prompt, int minVal, int maxVal);
std::string readLine(const std::string& prompt);
std::string readOption(const std::string& prompt, const std::string options[], int count);
bool readYesNo(const std::string& prompt);
void printHeader(const std::string& title);
void printLine(char ch, int width);
void pauseScreen();
std::string fit(const std::string& text, int width);
std::string toLower(std::string text);
bool containsIgnoreCase(const std::string& text, const std::string& key);
#endif

#ifndef ALGORITHMS_H
#define ALGORITHMS_H
#include <iostream>
#include <string>
template <typename T>
int linearSearchById(const T arr[], int n, int key, int& comparisons)
{
    comparisons = 0;
    for (int i = 0; i < n; i++)
    {
        comparisons++;
        if (arr[i].id == key)
            return i;
    }
    return -1;
}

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
            matchIndex[found] = i;
            found++;
        }
    }
    return found;
}

template <typename T>
int binarySearchById(const T arr[], int n, int key, int& comparisons, bool trace)
{
    int low = 0;
    int high = n - 1;
    comparisons = 0;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        comparisons++;
        if (trace)
            std::cout << "   Step " << comparisons << ": low=" << low
                      << "  mid=" << mid << "  high=" << high
                      << "  -> checking ID " << arr[mid].id << "\n";
        if (arr[mid].id == key)
            return mid;
        else if (arr[mid].id < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

template <typename T>
bool isSortedById(const T arr[], int n)
{
    for (int i = 1; i < n; i++)
        if (arr[i - 1].id > arr[i].id)
            return false;
    return true;
}

template <typename T>
void swapRecords(T& a, T& b)
{
    T temp = a;
    a = b;
    b = temp;
}

template <typename T>
void bubbleSortById(T arr[], int n, int& comparisons, int& swaps)
{
    comparisons = 0;
    swaps = 0;
    for (int pass = 0; pass < n - 1; pass++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++)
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
            break;
    }
}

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
                arr[j + 1] = arr[j];
                shifts++;
                j--;
            }
            else
                break;
        }
        arr[j + 1] = key;
    }
}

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
        display(&arr[index], 1);
    }
}

template <typename T>
void doLinearSearchByName(const T arr[], int n, void (*display)(const T[], int))
{
    if (n == 0) { std::cout << "\n   [!] No records to search.\n"; return; }
    std::string key = readLine("\nEnter name (or part of the name) to search: ");
    int* matchIndex = new int[n];
    int comparisons = 0;
    int found = linearSearchByName(arr, n, key, matchIndex, comparisons);
    std::cout << "\n   Algorithm   : Linear Search (name contains \"" << key << "\")  -  O(n)\n";
    std::cout << "   Comparisons : " << comparisons << " of " << n << " records\n";
    if (found == 0)
        std::cout << "   Result      : No record matched.\n";
    else
    {
        std::cout << "   Result      : " << found << " match(es)\n";
        T* results = new T[found];
        for (int i = 0; i < found; i++)
            results[i] = arr[matchIndex[i]];
        display(results, found);
        delete[] results;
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

int chooseDataset();
void centerSearch(int dataset, int method);
void centerSort(int dataset, int key);
#endif

#ifndef MATRIX_H
#define MATRIX_H
#include <string>
const int DISTRICTS = 5;
extern const std::string districtCode[DISTRICTS];
extern const std::string districtName[DISTRICTS];
extern int roadMatrix[DISTRICTS][DISTRICTS];
extern int utilityMatrix[DISTRICTS][DISTRICTS];
void displayMatrix(const int m[][DISTRICTS], const std::string& title);
void addMatrices(const int a[][DISTRICTS], const int b[][DISTRICTS],
                 int result[][DISTRICTS]);
void multiplyMatrices(const int a[][DISTRICTS], const int b[][DISTRICTS],
                      int result[][DISTRICTS]);
int rowSum(const int m[][DISTRICTS], int row);
int columnSum(const int m[][DISTRICTS], int col);
int countLinks(const int m[][DISTRICTS]);
int mostConnectedDistrict(const int m[][DISTRICTS]);
void matrixMenu();
#endif

#ifndef ROADS_H
#define ROADS_H
#include <string>
struct Road
{
    int id;
    std::string name;
    std::string location;
    int trafficLevel;
    std::string status;
};

const int HIGH_TRAFFIC = 7;
extern Road roads[MAX_RECORDS];
extern int roadCount;
void loadSampleRoads();
void roadMenu();
void displayRoadTable(const Road arr[], int n);
Road* findRoadById(int id);
std::string trafficLabel(int level);
#endif

#ifndef FACILITIES_H
#define FACILITIES_H
#include <string>
struct Facility
{
    int id;
    std::string name;
    std::string type;
    std::string location;
    int capacity;
    std::string status;
};

extern Facility facilities[MAX_RECORDS];
extern int facilityCount;
void loadSampleFacilities();
void facilityMenu();
void displayFacilityTable(const Facility arr[], int n);
Facility* findFacilityById(int id);
#endif

#ifndef EMERGENCY_H
#define EMERGENCY_H
#include <string>
struct EmergencyUnit
{
    int id;
    std::string name;
    std::string type;
    std::string location;
    std::string availability;
    std::string status;
};

extern EmergencyUnit units[MAX_RECORDS];
extern int unitCount;
void loadSampleUnits();
void emergencyMenu();
void displayUnitTable(const EmergencyUnit arr[], int n);
EmergencyUnit* findUnitById(int id);
#endif

#ifndef UTILITIES_H
#define UTILITIES_H
#include <string>
struct Utility
{
    int id;
    std::string name;
    std::string type;
    std::string area;
    std::string status;
    int usageLevel;
};

extern Utility* utilities;
extern int utilityCount;
extern int utilityCapacity;
void initUtilities(int startCapacity);
void growUtilities();
void freeUtilities();
void loadSampleUtilities();
void utilityMenu();
void displayUtilityTable(const Utility arr[], int n);
Utility* findUtilityById(int id);
#endif

#ifndef REQUESTS_H
#define REQUESTS_H
#include <string>
struct Request
{
    int id;
    std::string name;
    std::string category;
    std::string location;
    std::string priority;
    std::string status;
};

extern Request requests[MAX_RECORDS];
extern int requestCount;
void loadSampleRequests();
void requestMenu();
void displayRequestTable(const Request arr[], int n);
Request* findRequestById(int id);
#endif

#ifndef STATISTICS_H
#define STATISTICS_H
void showCityStatistics();
void searchSortCenter();
void showSystemInfo();
#endif

#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;
static void checkEndOfInput()
{
    if (cin.eof())
    {
        cout << "\n\nInput ended. Closing the system...\n";
        exit(0);
    }
}

int readInt(const string& prompt, int minVal, int maxVal)
{
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;
        checkEndOfInput();
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "   [!] Invalid input. Please enter a whole number.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (value < minVal || value > maxVal)
        {
            cout << "   [!] Out of range. Enter a number from "
                 << minVal << " to " << maxVal << ".\n";
            continue;
        }
        return value;
    }
}

string readLine(const string& prompt)
{
    string text;
    while (true)
    {
        cout << prompt;
        getline(cin, text);
        checkEndOfInput();
        size_t start = text.find_first_not_of(" \t\r");
        size_t end = text.find_last_not_of(" \t\r");
        if (start == string::npos)
        {
            cout << "   [!] This field cannot be empty.\n";
            continue;
        }
        return text.substr(start, end - start + 1);
    }
}

string readOption(const string& prompt, const string options[], int count)
{
    cout << prompt << "\n";
    for (int i = 0; i < count; i++)
        cout << "      [" << (i + 1) << "] " << options[i] << "\n";
    int choice = readInt("   Choose (1-" + to_string(count) + "): ", 1, count);
    return options[choice - 1];
}

bool readYesNo(const string& prompt)
{
    while (true)
    {
        string answer = readLine(prompt + " (Y/N): ");
        if (answer == "Y" || answer == "y") return true;
        if (answer == "N" || answer == "n") return false;
        cout << "   [!] Please type Y or N.\n";
    }
}

void printLine(char ch, int width)
{
    for (int i = 0; i < width; i++)
        cout << ch;
    cout << "\n";
}

void printHeader(const string& title)
{
    cout << "\n";
    printLine('=', 60);
    int pad = (60 - (int)title.length()) / 2;
    if (pad < 0) pad = 0;
    cout << string(pad, ' ') << title << "\n";
    printLine('=', 60);
}

void pauseScreen()
{
    cout << "\nPress Enter to continue...";
    string dummy;
    getline(cin, dummy);
    checkEndOfInput();
}

string fit(const string& text, int width)
{
    if ((int)text.length() <= width)
        return text;
    return text.substr(0, width - 2) + "..";
}

string toLower(string text)
{
    for (size_t i = 0; i < text.length(); i++)
        if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] = text[i] - 'A' + 'a';
    return text;
}

bool containsIgnoreCase(const string& text, const string& key)
{
    return toLower(text).find(toLower(key)) != string::npos;
}

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
const string districtCode[DISTRICTS] = { "A", "B", "C", "D", "E" };
const string districtName[DISTRICTS] = { "Downtown", "Northville", "Eastport", "Southgate", "Westfield" };
int roadMatrix[DISTRICTS][DISTRICTS] = {
                     { 0, 1, 1, 1, 0 },
                     { 1, 0, 1, 0, 0 },
                     { 1, 1, 0, 0, 0 },
                     { 1, 0, 0, 0, 1 },
                     { 0, 0, 0, 1, 0 } };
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

void displayMatrix(const int m[][DISTRICTS], const string& title)
{
    cout << right;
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

void addMatrices(const int a[][DISTRICTS], const int b[][DISTRICTS], int result[][DISTRICTS])
{
    for (int i = 0; i < DISTRICTS; i++)
        for (int j = 0; j < DISTRICTS; j++)
            result[i][j] = a[i][j] + b[i][j];
}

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
    roadMatrix[from][to] = value;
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
    for (int k = 0; k < DISTRICTS; k++)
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

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
Road roads[MAX_RECORDS];
int roadCount = 0;
static const string ROAD_CONDITIONS[] = { "Good", "Fair", "Poor", "Under Repair" };
static const int CONDITION_COUNT = 4;
void loadSampleRoads()
{
    roads[0] = { 104, "Rizal Avenue", "Downtown", 9, "Fair" };
    roads[1] = { 101, "Mabini Street", "Northville", 4, "Good" };
    roads[2] = { 107, "Bonifacio Highway", "Eastport", 8, "Poor" };
    roads[3] = { 102, "Luna Road", "Southgate", 2, "Good" };
    roads[4] = { 105, "Quezon Boulevard", "Downtown", 7, "Under Repair" };
    roads[5] = { 103, "Del Pilar Lane", "Westfield", 5, "Fair" };
    roads[6] = { 106, "Aguinaldo Bypass", "Eastport", 3, "Good" };
    roadCount = 7;
}

string trafficLabel(int level)
{
    if (level >= HIGH_TRAFFIC) return "High";
    if (level >= 4) return "Moderate";
    return "Light";
}

void displayRoadTable(const Road arr[], int n)
{
    cout << "\n" << left
         << setw(6) << "ID" << setw(22) << "Road Name" << setw(14) << "Location"
         << setw(15) << "Traffic" << "Condition\n";
    printLine('-', 70);
    for (int i = 0; i < n; i++)
    {
        cout << setw(6) << arr[i].id
             << setw(22) << fit(arr[i].name, 21)
             << setw(14) << fit(arr[i].location, 13)
             << setw(15) << (to_string(arr[i].trafficLevel) + " (" + trafficLabel(arr[i].trafficLevel) + ")")
             << arr[i].status << "\n";
    }
    printLine('-', 70);
    cout << "Records shown: " << n << "\n";
}

Road* findRoadById(int id)
{
    for (int i = 0; i < roadCount; i++)
        if (roads[i].id == id)
            return &roads[i];
    return nullptr;
}

static void addRoad()
{
    printHeader("ADD ROAD");
    if (roadCount >= MAX_RECORDS)
    {
        cout << "[!] Road list is full (" << MAX_RECORDS << " records). Delete a road first.\n";
        return;
    }
    int id = readInt("Road ID (1-99999): ", 1, 99999);
    if (findRoadById(id) != nullptr)
    {
        cout << "[!] Road ID " << id << " already exists. Record not added.\n";
        return;
    }
    Road r;
    r.id = id;
    r.name = readLine("Road Name: ");
    r.location = readLine("Location/District: ");
    r.trafficLevel = readInt("Traffic Level (1 = light ... 10 = heavy): ", 1, 10);
    r.status = readOption("Road Condition:", ROAD_CONDITIONS, CONDITION_COUNT);
    roads[roadCount] = r;
    roadCount++;
    cout << "\n[OK] Road #" << id << " added. Total roads: " << roadCount << "\n";
}

static void viewRoads()
{
    printHeader("ALL ROADS");
    if (roadCount == 0) { cout << "No roads recorded yet.\n"; return; }
    displayRoadTable(roads, roadCount);
}

static void updateRoad()
{
    printHeader("UPDATE ROAD");
    if (roadCount == 0) { cout << "No roads to update.\n"; return; }
    int id = readInt("Enter Road ID to update: ", 1, 99999);
    Road* r = findRoadById(id);
    if (r == nullptr)
    {
        cout << "[!] Road ID " << id << " not found.\n";
        return;
    }
    displayRoadTable(r, 1);
    cout << "\nWhat do you want to update?\n"
         << "[1] Road Name\n[2] Location\n[3] Traffic Level\n[4] Road Condition\n[5] All fields\n[0] Cancel\n";
    int choice = readInt("Enter your choice: ", 0, 5);
    if (choice == 0) { cout << "Update cancelled.\n"; return; }
    if (choice == 1 || choice == 5) r->name = readLine("New Road Name: ");
    if (choice == 2 || choice == 5) r->location = readLine("New Location: ");
    if (choice == 3 || choice == 5) r->trafficLevel = readInt("New Traffic Level (1-10): ", 1, 10);
    if (choice == 4 || choice == 5) r->status = readOption("New Road Condition:", ROAD_CONDITIONS, CONDITION_COUNT);
    cout << "\n[OK] Road #" << id << " updated.\n";
    displayRoadTable(r, 1);
}

static void deleteRoad()
{
    printHeader("DELETE ROAD");
    if (roadCount == 0) { cout << "No roads to delete.\n"; return; }
    int id = readInt("Enter Road ID to delete: ", 1, 99999);
    int comparisons;
    int index = linearSearchById(roads, roadCount, id, comparisons);
    if (index == -1)
    {
        cout << "[!] Road ID " << id << " not found.\n";
        return;
    }
    displayRoadTable(&roads[index], 1);
    if (!readYesNo("Are you sure you want to delete this road?"))
    {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < roadCount - 1; i++)
        roads[i] = roads[i + 1];
    roadCount--;
    cout << "[OK] Road #" << id << " removed. Total roads: " << roadCount << "\n";
}

void roadMenu()
{
    int choice;
    do
    {
        printHeader("ROAD & TRANSPORTATION MANAGEMENT");
        cout << "[1] Add Road\n"
             << "[2] View Roads\n"
             << "[3] Update Road\n"
             << "[4] Delete Road\n"
             << "[5] Search Road\n"
             << "[6] Sort Roads\n"
             << "[7] City Road Connectivity Matrix\n"
             << "[0] Back to Main Menu\n";
        choice = readInt("Enter your choice: ", 0, 7);
        switch (choice)
        {
            case 1: addRoad(); break;
            case 2: viewRoads(); break;
            case 3: updateRoad(); break;
            case 4: deleteRoad(); break;
            case 5: moduleSearchMenu(roads, roadCount, displayRoadTable, "ROADS"); break;
            case 6: moduleSortMenu(roads, roadCount, displayRoadTable, "ROADS"); break;
            case 7: matrixMenu(); break;
        }
        if (choice != 0 && choice != 7) pauseScreen();
    } while (choice != 0);
}

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
Facility facilities[MAX_RECORDS];
int facilityCount = 0;
static const string FACILITY_TYPES[] = { "School", "Hospital", "Park", "Government Office", "Evacuation Center" };
static const int FACILITY_TYPE_COUNT = 5;
static const string FACILITY_STATUS[] = { "Open", "Closed", "Under Maintenance", "Full" };
static const int FACILITY_STATUS_COUNT = 4;
void loadSampleFacilities()
{
    facilities[0] = { 203, "City General Hospital", "Hospital", "Downtown", 500, "Open" };
    facilities[1] = { 201, "Northville Elementary", "School", "Northville", 800, "Open" };
    facilities[2] = { 205, "Eastport Covered Court", "Evacuation Center", "Eastport", 300, "Open" };
    facilities[3] = { 202, "Rizal Memorial Park", "Park", "Downtown", 1000, "Under Maintenance" };
    facilities[4] = { 204, "City Hall", "Government Office", "Downtown", 250, "Open" };
    facilities[5] = { 206, "Southgate National High", "School", "Southgate", 1200, "Closed" };
    facilityCount = 6;
}

void displayFacilityTable(const Facility arr[], int n)
{
    cout << "\n" << left
         << setw(6) << "ID" << setw(25) << "Facility Name" << setw(19) << "Type"
         << setw(12) << "Location" << setw(9) << "Capacity" << "Status\n";
    printLine('-', 88);
    for (int i = 0; i < n; i++)
    {
        cout << setw(6) << arr[i].id
             << setw(25) << fit(arr[i].name, 24)
             << setw(19) << fit(arr[i].type, 18)
             << setw(12) << fit(arr[i].location, 11)
             << setw(9) << arr[i].capacity
             << arr[i].status << "\n";
    }
    printLine('-', 88);
    cout << "Records shown: " << n << "\n";
}

Facility* findFacilityById(int id)
{
    for (int i = 0; i < facilityCount; i++)
        if (facilities[i].id == id)
            return &facilities[i];
    return nullptr;
}

static void addFacility()
{
    printHeader("ADD PUBLIC FACILITY");
    if (facilityCount >= MAX_RECORDS)
    {
        cout << "[!] Facility list is full (" << MAX_RECORDS << " records). Delete a facility first.\n";
        return;
    }
    int id = readInt("Facility ID (1-99999): ", 1, 99999);
    if (findFacilityById(id) != nullptr)
    {
        cout << "[!] Facility ID " << id << " already exists. Record not added.\n";
        return;
    }
    Facility f;
    f.id = id;
    f.name = readLine("Facility Name: ");
    f.type = readOption("Facility Type:", FACILITY_TYPES, FACILITY_TYPE_COUNT);
    f.location = readLine("Location/District: ");
    f.capacity = readInt("Capacity (persons, 1-100000): ", 1, 100000);
    f.status = readOption("Status:", FACILITY_STATUS, FACILITY_STATUS_COUNT);
    facilities[facilityCount] = f;
    facilityCount++;
    cout << "\n[OK] Facility #" << id << " added. Total facilities: " << facilityCount << "\n";
}

static void viewFacilities()
{
    printHeader("ALL PUBLIC FACILITIES");
    if (facilityCount == 0) { cout << "No facilities recorded yet.\n"; return; }
    displayFacilityTable(facilities, facilityCount);
}

static void updateFacility()
{
    printHeader("UPDATE FACILITY");
    if (facilityCount == 0) { cout << "No facilities to update.\n"; return; }
    int id = readInt("Enter Facility ID to update: ", 1, 99999);
    Facility* f = findFacilityById(id);
    if (f == nullptr) { cout << "[!] Facility ID " << id << " not found.\n"; return; }
    displayFacilityTable(f, 1);
    cout << "\nWhat do you want to update?\n"
         << "[1] Name\n[2] Type\n[3] Location\n[4] Capacity\n[5] Status\n[6] All fields\n[0] Cancel\n";
    int choice = readInt("Enter your choice: ", 0, 6);
    if (choice == 0) { cout << "Update cancelled.\n"; return; }
    if (choice == 1 || choice == 6) f->name = readLine("New Name: ");
    if (choice == 2 || choice == 6) f->type = readOption("New Type:", FACILITY_TYPES, FACILITY_TYPE_COUNT);
    if (choice == 3 || choice == 6) f->location = readLine("New Location: ");
    if (choice == 4 || choice == 6) f->capacity = readInt("New Capacity (1-100000): ", 1, 100000);
    if (choice == 5 || choice == 6) f->status = readOption("New Status:", FACILITY_STATUS, FACILITY_STATUS_COUNT);
    cout << "\n[OK] Facility #" << id << " updated.\n";
    displayFacilityTable(f, 1);
}

static void deleteFacility()
{
    printHeader("DELETE FACILITY");
    if (facilityCount == 0) { cout << "No facilities to delete.\n"; return; }
    int id = readInt("Enter Facility ID to delete: ", 1, 99999);
    int comparisons;
    int index = linearSearchById(facilities, facilityCount, id, comparisons);
    if (index == -1) { cout << "[!] Facility ID " << id << " not found.\n"; return; }
    displayFacilityTable(&facilities[index], 1);
    if (!readYesNo("Are you sure you want to delete this facility?"))
    {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < facilityCount - 1; i++)
        facilities[i] = facilities[i + 1];
    facilityCount--;
    cout << "[OK] Facility #" << id << " removed. Total facilities: " << facilityCount << "\n";
}

static void viewByType()
{
    printHeader("FACILITIES BY TYPE");
    string type = readOption("Show which type?", FACILITY_TYPES, FACILITY_TYPE_COUNT);
    Facility matches[MAX_RECORDS];
    int found = 0;
    int totalCapacity = 0;
    for (int i = 0; i < facilityCount; i++)
    {
        if (facilities[i].type == type)
        {
            matches[found++] = facilities[i];
            totalCapacity += facilities[i].capacity;
        }
    }
    if (found == 0) { cout << "No " << type << " facilities found.\n"; return; }
    displayFacilityTable(matches, found);
    cout << "Total capacity of " << type << " facilities: " << totalCapacity << " persons\n";
}

void facilityMenu()
{
    int choice;
    do
    {
        printHeader("PUBLIC FACILITY MANAGEMENT");
        cout << "[1] Add Facility\n"
             << "[2] View Facilities\n"
             << "[3] Update Facility\n"
             << "[4] Delete Facility\n"
             << "[5] Search Facility\n"
             << "[6] Sort Facilities\n"
             << "[7] View Facilities by Type\n"
             << "[0] Back to Main Menu\n";
        choice = readInt("Enter your choice: ", 0, 7);
        switch (choice)
        {
            case 1: addFacility(); break;
            case 2: viewFacilities(); break;
            case 3: updateFacility(); break;
            case 4: deleteFacility(); break;
            case 5: moduleSearchMenu(facilities, facilityCount, displayFacilityTable, "FACILITIES"); break;
            case 6: moduleSortMenu(facilities, facilityCount, displayFacilityTable, "FACILITIES"); break;
            case 7: viewByType(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
EmergencyUnit units[MAX_RECORDS];
int unitCount = 0;
static const string UNIT_TYPES[] = { "Ambulance", "Fire Truck", "Police Patrol", "Rescue Team" };
static const int UNIT_TYPE_COUNT = 4;
static const string RESPONSE_STATUS[] = { "Standby", "Dispatched", "On Scene", "Returning" };
static const int RESPONSE_COUNT = 4;
void loadSampleUnits()
{
    units[0] = { 302, "Medic One", "Ambulance", "Downtown", "Available", "Standby" };
    units[1] = { 305, "Engine 5", "Fire Truck", "Eastport", "Unavailable", "On Scene" };
    units[2] = { 301, "Patrol Bravo", "Police Patrol", "Northville", "Available", "Standby" };
    units[3] = { 304, "Rescue Alpha", "Rescue Team", "Southgate", "Unavailable", "Dispatched" };
    units[4] = { 303, "Medic Two", "Ambulance", "Westfield", "Available", "Standby" };
    unitCount = 5;
}

void displayUnitTable(const EmergencyUnit arr[], int n)
{
    cout << "\n" << left
         << setw(6) << "ID" << setw(16) << "Unit Name" << setw(15) << "Type"
         << setw(12) << "Location" << setw(13) << "Availability" << "Response Status\n";
    printLine('-', 80);
    for (int i = 0; i < n; i++)
    {
        cout << setw(6) << arr[i].id
             << setw(16) << fit(arr[i].name, 15)
             << setw(15) << arr[i].type
             << setw(12) << fit(arr[i].location, 11)
             << setw(13) << arr[i].availability
             << arr[i].status << "\n";
    }
    printLine('-', 80);
    cout << "Records shown: " << n << "\n";
}

EmergencyUnit* findUnitById(int id)
{
    for (int i = 0; i < unitCount; i++)
        if (units[i].id == id)
            return &units[i];
    return nullptr;
}

static void syncAvailability(EmergencyUnit* u)
{
    u->availability = (u->status == "Standby") ? "Available" : "Unavailable";
}

static void addUnit()
{
    printHeader("ADD EMERGENCY UNIT");
    if (unitCount >= MAX_RECORDS)
    {
        cout << "[!] Emergency unit list is full (" << MAX_RECORDS << " records). Delete a unit first.\n";
        return;
    }
    int id = readInt("Unit ID (1-99999): ", 1, 99999);
    if (findUnitById(id) != nullptr)
    {
        cout << "[!] Unit ID " << id << " already exists. Record not added.\n";
        return;
    }
    EmergencyUnit u;
    u.id = id;
    u.name = readLine("Unit Name / Call Sign: ");
    u.type = readOption("Unit Type:", UNIT_TYPES, UNIT_TYPE_COUNT);
    u.location = readLine("Station Location: ");
    u.status = readOption("Response Status:", RESPONSE_STATUS, RESPONSE_COUNT);
    syncAvailability(&u);
    units[unitCount] = u;
    unitCount++;
    cout << "\n[OK] Unit #" << id << " added. Total units: " << unitCount << "\n";
}

static void viewUnits()
{
    printHeader("ALL EMERGENCY UNITS");
    if (unitCount == 0) { cout << "No emergency units recorded yet.\n"; return; }
    displayUnitTable(units, unitCount);
}

static void updateUnit()
{
    printHeader("UPDATE EMERGENCY UNIT");
    if (unitCount == 0) { cout << "No units to update.\n"; return; }
    int id = readInt("Enter Unit ID to update: ", 1, 99999);
    EmergencyUnit* u = findUnitById(id);
    if (u == nullptr) { cout << "[!] Unit ID " << id << " not found.\n"; return; }
    displayUnitTable(u, 1);
    cout << "\nWhat do you want to update?\n"
         << "[1] Unit Name\n[2] Type\n[3] Location\n[4] Response Status\n[5] All fields\n[0] Cancel\n";
    int choice = readInt("Enter your choice: ", 0, 5);
    if (choice == 0) { cout << "Update cancelled.\n"; return; }
    if (choice == 1 || choice == 5) u->name = readLine("New Unit Name: ");
    if (choice == 2 || choice == 5) u->type = readOption("New Type:", UNIT_TYPES, UNIT_TYPE_COUNT);
    if (choice == 3 || choice == 5) u->location = readLine("New Location: ");
    if (choice == 4 || choice == 5) u->status = readOption("New Response Status:", RESPONSE_STATUS, RESPONSE_COUNT);
    syncAvailability(u);
    cout << "\n[OK] Unit #" << id << " updated.\n";
    displayUnitTable(u, 1);
}

static void deleteUnit()
{
    printHeader("DELETE EMERGENCY UNIT");
    if (unitCount == 0) { cout << "No units to delete.\n"; return; }
    int id = readInt("Enter Unit ID to delete: ", 1, 99999);
    int comparisons;
    int index = linearSearchById(units, unitCount, id, comparisons);
    if (index == -1) { cout << "[!] Unit ID " << id << " not found.\n"; return; }
    displayUnitTable(&units[index], 1);
    if (!readYesNo("Are you sure you want to delete this unit?"))
    {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < unitCount - 1; i++)
        units[i] = units[i + 1];
    unitCount--;
    cout << "[OK] Unit #" << id << " removed. Total units: " << unitCount << "\n";
}

static void dispatchUnit()
{
    printHeader("DISPATCH EMERGENCY UNIT");
    string type = readOption("What kind of unit is needed?", UNIT_TYPES, UNIT_TYPE_COUNT);
    string incident = readLine("Incident location: ");
    EmergencyUnit* chosen = nullptr;
    for (int i = 0; i < unitCount; i++)
    {
        if (units[i].type == type && units[i].availability == "Available")
        {
            chosen = &units[i];
            break;
        }
    }
    if (chosen == nullptr)
    {
        cout << "[!] No available " << type << " unit right now. Please try another unit type.\n";
        return;
    }
    chosen->status = "Dispatched";
    syncAvailability(chosen);
    cout << "\n[OK] " << chosen->name << " (#" << chosen->id << ") dispatched to " << incident << ".\n";
    displayUnitTable(chosen, 1);
}

static void returnUnit()
{
    printHeader("RETURN UNIT TO STANDBY");
    int id = readInt("Enter Unit ID that has returned: ", 1, 99999);
    EmergencyUnit* u = findUnitById(id);
    if (u == nullptr) { cout << "[!] Unit ID " << id << " not found.\n"; return; }
    u->status = "Standby";
    syncAvailability(u);
    cout << "[OK] " << u->name << " is back on standby and available.\n";
}

static void viewAvailable()
{
    printHeader("AVAILABLE UNITS");
    EmergencyUnit list[MAX_RECORDS];
    int n = 0;
    for (int i = 0; i < unitCount; i++)
        if (units[i].availability == "Available")
            list[n++] = units[i];
    if (n == 0) { cout << "No units are available right now.\n"; return; }
    displayUnitTable(list, n);
}

void emergencyMenu()
{
    int choice;
    do
    {
        printHeader("EMERGENCY SERVICE MANAGEMENT");
        cout << "[1] Add Emergency Unit\n"
             << "[2] View Emergency Units\n"
             << "[3] Update Emergency Unit\n"
             << "[4] Delete Emergency Unit\n"
             << "[5] Search Emergency Unit\n"
             << "[6] Sort Emergency Units\n"
             << "[7] Dispatch a Unit\n"
             << "[8] Return Unit to Standby\n"
             << "[9] View Available Units\n"
             << "[0] Back to Main Menu\n";
        choice = readInt("Enter your choice: ", 0, 9);
        switch (choice)
        {
            case 1: addUnit(); break;
            case 2: viewUnits(); break;
            case 3: updateUnit(); break;
            case 4: deleteUnit(); break;
            case 5: moduleSearchMenu(units, unitCount, displayUnitTable, "EMERGENCY UNITS"); break;
            case 6: moduleSortMenu(units, unitCount, displayUnitTable, "EMERGENCY UNITS"); break;
            case 7: dispatchUnit(); break;
            case 8: returnUnit(); break;
            case 9: viewAvailable(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
Utility* utilities = nullptr;
int utilityCount = 0;
int utilityCapacity = 0;
static const string UTILITY_TYPES[] = { "Water", "Electricity", "Waste Management", "Internet", "Gas" };
static const int UTILITY_TYPE_COUNT = 5;
static const string UTILITY_STATUS[] = { "Normal", "Warning", "Critical", "Offline" };
static const int UTILITY_STATUS_COUNT = 4;
static const int MAX_UTILITIES = 1000;
void initUtilities(int startCapacity)
{
    utilityCapacity = startCapacity;
    utilities = new Utility[utilityCapacity];
    utilityCount = 0;
}

void growUtilities()
{
    int newCapacity = utilityCapacity * 2;
    Utility* bigger = new Utility[newCapacity];
    for (int i = 0; i < utilityCount; i++)
        bigger[i] = utilities[i];
    delete[] utilities;
    utilities = bigger;
    bigger = nullptr;
    cout << "   [Memory] Utility array was full. Capacity grew from "
         << utilityCapacity << " to " << newCapacity << " records.\n";
    utilityCapacity = newCapacity;
}

void freeUtilities()
{
    if (utilities != nullptr)
    {
        delete[] utilities;
        utilities = nullptr;
    }
    utilityCount = 0;
    utilityCapacity = 0;
}

static string statusFromUsage(int usage)
{
    if (usage >= 90) return "Critical";
    if (usage >= 75) return "Warning";
    return "Normal";
}

static void insertUtility(const Utility& u)
{
    if (utilityCount == utilityCapacity)
        growUtilities();
    utilities[utilityCount] = u;
    utilityCount++;
}

void loadSampleUtilities()
{
    insertUtility({ 402, "Downtown Water Main", "Water", "Downtown", "Warning", 82 });
    insertUtility({ 401, "North Power Grid", "Electricity", "Northville", "Normal", 55 });
    insertUtility({ 405, "Eastport Substation", "Electricity", "Eastport", "Critical", 95 });
    insertUtility({ 403, "City Waste Collection", "Waste Management", "Southgate", "Normal", 60 });
    insertUtility({ 404, "Westfield Reservoir", "Water", "Westfield", "Offline", 0 });
}

static string usageBar(int usage)
{
    int filled = usage / 10;
    string bar = "[";
    for (int i = 0; i < 10; i++)
        bar += (i < filled) ? '#' : '-';
    return bar + "]";
}

void displayUtilityTable(const Utility arr[], int n)
{
    cout << "\n" << left
         << setw(6) << "ID" << setw(23) << "Utility Name" << setw(18) << "Type"
         << setw(12) << "Area" << setw(10) << "Status" << "Usage\n";
    printLine('-', 88);
    for (int i = 0; i < n; i++)
    {
        cout << setw(6) << arr[i].id
             << setw(23) << fit(arr[i].name, 22)
             << setw(18) << arr[i].type
             << setw(12) << fit(arr[i].area, 11)
             << setw(10) << arr[i].status
             << usageBar(arr[i].usageLevel) << " " << arr[i].usageLevel << "%\n";
    }
    printLine('-', 88);
    cout << "Records shown: " << n << "\n";
}

Utility* findUtilityById(int id)
{
    Utility* p = utilities;
    for (int i = 0; i < utilityCount; i++)
    {
        if ((p + i)->id == id)
            return p + i;
    }
    return nullptr;
}

static void addUtility()
{
    printHeader("ADD UTILITY");
    if (utilityCount >= MAX_UTILITIES)
    {
        cout << "[!] Utility limit reached (" << MAX_UTILITIES << ").\n";
        return;
    }
    int id = readInt("Utility ID (1-99999): ", 1, 99999);
    if (findUtilityById(id) != nullptr)
    {
        cout << "[!] Utility ID " << id << " already exists. Record not added.\n";
        return;
    }
    Utility u;
    u.id = id;
    u.name = readLine("Utility Name: ");
    u.type = readOption("Utility Type:", UTILITY_TYPES, UTILITY_TYPE_COUNT);
    u.area = readLine("Area/District served: ");
    u.usageLevel = readInt("Usage Level (0-100 %): ", 0, 100);
    if (readYesNo("Is this utility currently OFFLINE?"))
        u.status = "Offline";
    else
        u.status = statusFromUsage(u.usageLevel);
    insertUtility(u);
    cout << "\n[OK] Utility #" << id << " added with status '" << u.status
         << "'. Stored " << utilityCount << " of " << utilityCapacity << " slots.\n";
}

static void viewUtilities()
{
    printHeader("ALL UTILITIES");
    if (utilityCount == 0) { cout << "No utilities recorded yet.\n"; return; }
    displayUtilityTable(utilities, utilityCount);
}

static void updateUtility()
{
    printHeader("UPDATE UTILITY");
    if (utilityCount == 0) { cout << "No utilities to update.\n"; return; }
    int id = readInt("Enter Utility ID to update: ", 1, 99999);
    Utility* u = findUtilityById(id);
    if (u == nullptr) { cout << "[!] Utility ID " << id << " not found.\n"; return; }
    displayUtilityTable(u, 1);
    cout << "\nWhat do you want to update?\n"
         << "[1] Name\n[2] Type\n[3] Area\n[4] Usage Level (status updates automatically)\n"
         << "[5] Status (manual)\n[6] All fields\n[0] Cancel\n";
    int choice = readInt("Enter your choice: ", 0, 6);
    if (choice == 0) { cout << "Update cancelled.\n"; return; }
    if (choice == 1 || choice == 6) u->name = readLine("New Name: ");
    if (choice == 2 || choice == 6) u->type = readOption("New Type:", UTILITY_TYPES, UTILITY_TYPE_COUNT);
    if (choice == 3 || choice == 6) u->area = readLine("New Area: ");
    if (choice == 4 || choice == 6)
    {
        u->usageLevel = readInt("New Usage Level (0-100 %): ", 0, 100);
        u->status = statusFromUsage(u->usageLevel);
    }
    if (choice == 5 || choice == 6) u->status = readOption("New Status:", UTILITY_STATUS, UTILITY_STATUS_COUNT);
    cout << "\n[OK] Utility #" << id << " updated.\n";
    displayUtilityTable(u, 1);
}

static void deleteUtility()
{
    printHeader("DELETE UTILITY");
    if (utilityCount == 0) { cout << "No utilities to delete.\n"; return; }
    int id = readInt("Enter Utility ID to delete: ", 1, 99999);
    int comparisons;
    int index = linearSearchById(utilities, utilityCount, id, comparisons);
    if (index == -1) { cout << "[!] Utility ID " << id << " not found.\n"; return; }
    displayUtilityTable(&utilities[index], 1);
    if (!readYesNo("Are you sure you want to delete this utility?"))
    {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < utilityCount - 1; i++)
        utilities[i] = utilities[i + 1];
    utilityCount--;
    cout << "[OK] Utility #" << id << " removed. Total utilities: " << utilityCount << "\n";
}

static void usageAlerts()
{
    printHeader("UTILITY USAGE ALERTS");
    if (utilityCount == 0) { cout << "No utilities recorded yet.\n"; return; }
    int* usage = new int[utilityCount];
    for (int i = 0; i < utilityCount; i++)
        usage[i] = utilities[i].usageLevel;
    int total = 0, alerts = 0;
    for (int i = 0; i < utilityCount; i++)
    {
        total += usage[i];
        if (utilities[i].status == "Critical" || utilities[i].status == "Warning"
            || utilities[i].status == "Offline")
        {
            cout << "  [ALERT] " << left << setw(23) << utilities[i].name
                 << setw(10) << utilities[i].status << usage[i] << "% used\n";
            alerts++;
        }
    }
    if (alerts == 0) cout << "  All utilities are operating normally.\n";
    cout << "\n  Average usage: " << fixed << setprecision(1) << (double)total / utilityCount << "%\n";
    cout.unsetf(ios::fixed);
    delete[] usage;
    usage = nullptr;
}

static void memoryStatus()
{
    printHeader("UTILITY MEMORY STATUS");
    cout << "Pointer 'utilities' holds address : " << utilities << "\n"
         << "Records stored (utilityCount)     : " << utilityCount << "\n"
         << "Slots allocated (utilityCapacity) : " << utilityCapacity << "\n"
         << "Size of one Utility record        : " << sizeof(Utility) << " bytes\n"
         << "Heap memory reserved for array    : " << utilityCapacity * sizeof(Utility) << " bytes\n";
    if (utilityCount > 0)
    {
        cout << "\nAddress of each record (pointer arithmetic):\n";
        for (int i = 0; i < utilityCount; i++)
            cout << "  utilities + " << i << " = " << (utilities + i)
                 << "  -> ID " << (*(utilities + i)).id << "\n";
    }
    cout << "\nWhen the array is full, a new array twice as big is made with new[],\n"
         << "records are copied, and the old one is released with delete[].\n";
}

void utilityMenu()
{
    int choice;
    do
    {
        printHeader("UTILITY MONITORING");
        cout << "[1] Add Utility\n"
             << "[2] View Utilities\n"
             << "[3] Update Utility\n"
             << "[4] Delete Utility\n"
             << "[5] Search Utility\n"
             << "[6] Sort Utilities\n"
             << "[7] Usage Alerts Report\n"
             << "[8] Dynamic Memory Status\n"
             << "[9] Utility Connection Matrix\n"
             << "[0] Back to Main Menu\n";
        choice = readInt("Enter your choice: ", 0, 9);
        switch (choice)
        {
            case 1: addUtility(); break;
            case 2: viewUtilities(); break;
            case 3: updateUtility(); break;
            case 4: deleteUtility(); break;
            case 5: moduleSearchMenu(utilities, utilityCount, displayUtilityTable, "UTILITIES"); break;
            case 6: moduleSortMenu(utilities, utilityCount, displayUtilityTable, "UTILITIES"); break;
            case 7: usageAlerts(); break;
            case 8: memoryStatus(); break;
            case 9: matrixMenu(); break;
        }
        if (choice != 0 && choice != 9) pauseScreen();
    } while (choice != 0);
}

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
Request requests[MAX_RECORDS];
int requestCount = 0;
static const string CATEGORIES[] = { "Road Repair", "Water", "Electricity", "Waste", "Public Safety", "Other" };
static const int CATEGORY_COUNT = 6;
static const string PRIORITIES[] = { "Low", "Medium", "High" };
static const int PRIORITY_COUNT = 3;
static const string REQUEST_STATUS[] = { "Pending", "In Progress", "Resolved" };
static const int REQUEST_STATUS_COUNT = 3;
void loadSampleRequests()
{
    requests[0] = { 503, "Juan Dela Cruz", "Road Repair", "Rizal Avenue", "High", "Pending" };
    requests[1] = { 501, "Maria Santos", "Water", "Downtown", "Medium", "Resolved" };
    requests[2] = { 506, "Pedro Reyes", "Electricity", "Eastport", "High", "In Progress" };
    requests[3] = { 502, "Ana Garcia", "Waste", "Southgate", "Low", "Pending" };
    requests[4] = { 505, "Jose Ramos", "Public Safety", "Northville", "Medium", "Pending" };
    requests[5] = { 504, "Liza Mendoza", "Road Repair", "Bonifacio Highway", "High", "Resolved" };
    requestCount = 6;
}

void displayRequestTable(const Request arr[], int n)
{
    cout << "\n" << left
         << setw(6) << "ID" << setw(19) << "Requester" << setw(15) << "Category"
         << setw(20) << "Location" << setw(9) << "Priority" << "Status\n";
    printLine('-', 82);
    for (int i = 0; i < n; i++)
    {
        cout << setw(6) << arr[i].id
             << setw(19) << fit(arr[i].name, 18)
             << setw(15) << arr[i].category
             << setw(20) << fit(arr[i].location, 19)
             << setw(9) << arr[i].priority
             << arr[i].status << "\n";
    }
    printLine('-', 82);
    cout << "Records shown: " << n << "\n";
}

Request* findRequestById(int id)
{
    for (int i = 0; i < requestCount; i++)
        if (requests[i].id == id)
            return &requests[i];
    return nullptr;
}

static int nextRequestId()
{
    int maxId = 500;
    for (int i = 0; i < requestCount; i++)
        if (requests[i].id > maxId)
            maxId = requests[i].id;
    return maxId + 1;
}

static void addRequest()
{
    printHeader("NEW CITIZEN SERVICE REQUEST");
    if (requestCount >= MAX_RECORDS)
    {
        cout << "[!] Request list is full (" << MAX_RECORDS << " records). Delete resolved requests first.\n";
        return;
    }
    Request r;
    r.id = nextRequestId();
    cout << "Request ID (auto): " << r.id << "\n";
    r.name = readLine("Citizen / Requester Name: ");
    r.category = readOption("Category:", CATEGORIES, CATEGORY_COUNT);
    r.location = readLine("Location of concern: ");
    r.priority = readOption("Priority:", PRIORITIES, PRIORITY_COUNT);
    r.status = "Pending";
    requests[requestCount] = r;
    requestCount++;
    cout << "\n[OK] Request #" << r.id << " filed as Pending. Total requests: " << requestCount << "\n";
}

static void viewRequests()
{
    printHeader("ALL SERVICE REQUESTS");
    if (requestCount == 0) { cout << "No requests recorded yet.\n"; return; }
    displayRequestTable(requests, requestCount);
}

static void updateRequest()
{
    printHeader("UPDATE SERVICE REQUEST");
    if (requestCount == 0) { cout << "No requests to update.\n"; return; }
    int id = readInt("Enter Request ID to update: ", 1, 99999);
    Request* r = findRequestById(id);
    if (r == nullptr) { cout << "[!] Request ID " << id << " not found.\n"; return; }
    displayRequestTable(r, 1);
    cout << "\nWhat do you want to update?\n"
         << "[1] Requester Name\n[2] Category\n[3] Location\n[4] Priority\n[5] Status\n[6] All fields\n[0] Cancel\n";
    int choice = readInt("Enter your choice: ", 0, 6);
    if (choice == 0) { cout << "Update cancelled.\n"; return; }
    if (choice == 1 || choice == 6) r->name = readLine("New Requester Name: ");
    if (choice == 2 || choice == 6) r->category = readOption("New Category:", CATEGORIES, CATEGORY_COUNT);
    if (choice == 3 || choice == 6) r->location = readLine("New Location: ");
    if (choice == 4 || choice == 6) r->priority = readOption("New Priority:", PRIORITIES, PRIORITY_COUNT);
    if (choice == 5 || choice == 6) r->status = readOption("New Status:", REQUEST_STATUS, REQUEST_STATUS_COUNT);
    cout << "\n[OK] Request #" << id << " updated.\n";
    displayRequestTable(r, 1);
}

static void deleteRequest()
{
    printHeader("DELETE SERVICE REQUEST");
    if (requestCount == 0) { cout << "No requests to delete.\n"; return; }
    int id = readInt("Enter Request ID to delete: ", 1, 99999);
    int comparisons;
    int index = linearSearchById(requests, requestCount, id, comparisons);
    if (index == -1) { cout << "[!] Request ID " << id << " not found.\n"; return; }
    displayRequestTable(&requests[index], 1);
    if (!readYesNo("Are you sure you want to delete this request?"))
    {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < requestCount - 1; i++)
        requests[i] = requests[i + 1];
    requestCount--;
    cout << "[OK] Request #" << id << " removed. Total requests: " << requestCount << "\n";
}

static int priorityRank(const string& p)
{
    if (p == "High") return 3;
    if (p == "Medium") return 2;
    return 1;
}

static void processNextRequest()
{
    printHeader("PROCESS NEXT REQUEST");
    Request* best = nullptr;
    for (int i = 0; i < requestCount; i++)
    {
        if (requests[i].status == "Pending")
        {
            if (best == nullptr || priorityRank(requests[i].priority) > priorityRank(best->priority))
                best = &requests[i];
        }
    }
    if (best == nullptr) { cout << "There are no pending requests. Great job!\n"; return; }
    best->status = "In Progress";
    cout << "[OK] Now working on request #" << best->id << " (" << best->priority << " priority):\n";
    displayRequestTable(best, 1);
}

static void resolveRequest()
{
    printHeader("RESOLVE REQUEST");
    int id = readInt("Enter Request ID to mark as Resolved: ", 1, 99999);
    Request* r = findRequestById(id);
    if (r == nullptr) { cout << "[!] Request ID " << id << " not found.\n"; return; }
    if (r->status == "Resolved") { cout << "Request #" << id << " is already resolved.\n"; return; }
    r->status = "Resolved";
    cout << "[OK] Request #" << id << " marked as Resolved.\n";
}

static void viewByStatus()
{
    printHeader("REQUESTS BY STATUS");
    string status = readOption("Show which status?", REQUEST_STATUS, REQUEST_STATUS_COUNT);
    Request list[MAX_RECORDS];
    int n = 0;
    for (int i = 0; i < requestCount; i++)
        if (requests[i].status == status)
            list[n++] = requests[i];
    if (n == 0) { cout << "No " << status << " requests.\n"; return; }
    displayRequestTable(list, n);
}

void requestMenu()
{
    int choice;
    do
    {
        printHeader("CITIZEN SERVICE REQUESTS");
        cout << "[1] File New Request\n"
             << "[2] View Requests\n"
             << "[3] Update Request\n"
             << "[4] Delete Request\n"
             << "[5] Search Request\n"
             << "[6] Sort Requests\n"
             << "[7] Process Next Request (highest priority)\n"
             << "[8] Mark Request as Resolved\n"
             << "[9] View Requests by Status\n"
             << "[0] Back to Main Menu\n";
        choice = readInt("Enter your choice: ", 0, 9);
        switch (choice)
        {
            case 1: addRequest(); break;
            case 2: viewRequests(); break;
            case 3: updateRequest(); break;
            case 4: deleteRequest(); break;
            case 5: moduleSearchMenu(requests, requestCount, displayRequestTable, "REQUESTS"); break;
            case 6: moduleSortMenu(requests, requestCount, displayRequestTable, "REQUESTS"); break;
            case 7: processNextRequest(); break;
            case 8: resolveRequest(); break;
            case 9: viewByStatus(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

#include <iostream>
#include <string>
using namespace std;
int chooseDataset()
{
    cout << "\nWhich records?\n"
         << "   [1] Roads\n   [2] Public Facilities\n   [3] Emergency Units\n"
         << "   [4] Utilities\n   [5] Citizen Requests\n";
    return readInt("   Choose (1-5): ", 1, 5);
}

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

template <typename T>
static void sortBy(T arr[], int n, void (*display)(const T[], int), int key)
{
    if (key == 1) doSortById(arr, n, display);
    else if (key == 2) doSortByName(arr, n, display);
    else doSortByStatus(arr, n, display);
}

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

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
static const string GROUP_NAME = "GROUP __";
static const int MEMBER_COUNT = 9;
static const string MEMBERS[MEMBER_COUNT] = {
    "Member 1 - Project Leader / System Integration      : ____________________",
    "Member 2 - Data Management Dev (Roads, Facilities)  : ____________________",
    "Member 3 - Data Management Dev (Emergency, Requests): ____________________",
    "Member 4 - Algorithm Developer (Searching)          : ____________________",
    "Member 5 - Algorithm Developer (Sorting, Big-O)     : ____________________",
    "Member 6 - Memory & Pointer Developer               : ____________________",
    "Member 7 - Matrix & Analytics Developer             : ____________________",
    "Member 8 - QA / Testing Lead                        : ____________________",
    "Member 9 - Documentation / Presentation Lead        : ____________________" };
static void statRow(const string& label, const string& value)
{
    cout << "  " << left << setw(32) << label << ": " << value << "\n";
}

void showCityStatistics()
{
    int highTraffic = 0, needsRepair = 0;
    double avgTraffic = 0.0;
    string busiest = "-";
    if (roadCount > 0)
    {
        int* trafficData = new int[roadCount];
        for (int i = 0; i < roadCount; i++)
            trafficData[i] = roads[i].trafficLevel;
        int sum = 0, maxIndex = 0;
        for (int i = 0; i < roadCount; i++)
        {
            sum += trafficData[i];
            if (trafficData[i] >= HIGH_TRAFFIC) highTraffic++;
            if (trafficData[i] > trafficData[maxIndex]) maxIndex = i;
        }
        avgTraffic = (double)sum / roadCount;
        busiest = roads[maxIndex].name + " (" + to_string(trafficData[maxIndex]) + "/10)";
        delete[] trafficData;
        trafficData = nullptr;
    }
    for (int i = 0; i < roadCount; i++)
        if (roads[i].status == "Poor" || roads[i].status == "Under Repair")
            needsRepair++;
    int openFacilities = 0, totalCapacity = 0, evacCapacity = 0;
    for (int i = 0; i < facilityCount; i++)
    {
        if (facilities[i].status == "Open") openFacilities++;
        totalCapacity += facilities[i].capacity;
        if (facilities[i].type == "Evacuation Center") evacCapacity += facilities[i].capacity;
    }
    int available = 0;
    for (int i = 0; i < unitCount; i++)
        if (units[i].availability == "Available") available++;
    int critical = 0, warning = 0, offline = 0;
    for (int i = 0; i < utilityCount; i++)
    {
        if (utilities[i].status == "Critical") critical++;
        else if (utilities[i].status == "Warning") warning++;
        else if (utilities[i].status == "Offline") offline++;
    }
    int pending = 0, inProgress = 0, resolved = 0, urgent = 0;
    for (int i = 0; i < requestCount; i++)
    {
        if (requests[i].status == "Pending")
        {
            pending++;
            if (requests[i].priority == "High") urgent++;
        }
        else if (requests[i].status == "In Progress") inProgress++;
        else if (requests[i].status == "Resolved") resolved++;
    }
    printHeader("CITY STATISTICS");
    cout << fixed << setprecision(1);
    cout << " ROADS & TRANSPORTATION\n";
    statRow("Total Roads", to_string(roadCount));
    statRow("High Traffic Roads (level >= 7)", to_string(highTraffic));
    cout << "  " << left << setw(32) << "Average Traffic Level" << ": " << avgTraffic << " / 10\n";
    statRow("Busiest Road", busiest);
    statRow("Roads Needing Repair", to_string(needsRepair));
    cout << "\n PUBLIC FACILITIES\n";
    statRow("Public Facilities", to_string(facilityCount));
    statRow("Open Facilities", to_string(openFacilities));
    statRow("Total Capacity", to_string(totalCapacity) + " persons");
    statRow("Evacuation Capacity", to_string(evacCapacity) + " persons");
    cout << "\n EMERGENCY SERVICES\n";
    statRow("Emergency Units", to_string(unitCount));
    statRow("Available Units", to_string(available));
    statRow("Deployed / Busy Units", to_string(unitCount - available));
    cout << "\n UTILITIES\n";
    statRow("Monitored Utilities", to_string(utilityCount));
    statRow("Critical / Warning / Offline",
            to_string(critical) + " / " + to_string(warning) + " / " + to_string(offline));
    cout << "\n CITIZEN SERVICE REQUESTS\n";
    statRow("Total Requests", to_string(requestCount));
    statRow("Pending Requests", to_string(pending));
    statRow("In Progress Requests", to_string(inProgress));
    statRow("Resolved Requests", to_string(resolved));
    statRow("High-Priority Pending", to_string(urgent));
    if (requestCount > 0)
        cout << "  " << left << setw(32) << "Resolution Rate" << ": "
             << (100.0 * resolved / requestCount) << "%\n";
    cout << "\n DISTRICT CONNECTIVITY (matrix)\n";
    int best = mostConnectedDistrict(roadMatrix);
    statRow("Two-way Road Links", to_string(countLinks(roadMatrix)));
    statRow("Most Connected District", districtName[best] + " (" + to_string(rowSum(roadMatrix, best)) + " roads)");
    printLine('=', 60);
    cout.unsetf(ios::fixed);
    cout << setprecision(6);
}

static void aboutSystem()
{
    printHeader("ABOUT THE SYSTEM");
    cout << "Smart City Infrastructure System  v1.0\n"
         << "A console program for city administrators to monitor roads, public\n"
         << "facilities, emergency units, utilities and citizen service requests.\n\n"
         << "Language : C++ (C++11 or later)\n"
         << GROUP_NAME << "\n";
    for (int i = 0; i < MEMBER_COUNT; i++)
        cout << "  " << MEMBERS[i] << "\n";
}

static void bigOTable()
{
    printHeader("DATA STRUCTURES & BIG-O ANALYSIS");
    cout << "Data structures used:\n"
         << "  Static arrays of structs : roads, facilities, units, requests (50 each)\n"
         << "  Dynamic array (new[])    : utilities (grows x2 when full)\n"
         << "  Temporary dynamic arrays : trafficData, usage, search results\n"
         << "  2D arrays (matrices)     : roadMatrix, utilityMatrix (5 x 5)\n"
         << "  Pointers                 : find...ById() return Record*, function pointers\n\n";
    cout << left << setw(26) << "Operation" << setw(24) << "Algorithm" << "Complexity\n";
    printLine('-', 62);
    const string rows[][3] = {
        { "Record traversal", "Sequential traversal", "O(n)" },
        { "Add record (at end)", "Array insertion", "O(1)*" },
        { "Delete record", "Shift elements left", "O(n)" },
        { "Update record", "Find by ID + modify", "O(n)" },
        { "Linear Search", "Linear Search", "O(n)" },
        { "Binary Search", "Binary Search", "O(log n)" },
        { "Sort by ID", "Bubble Sort", "O(n^2)" },
        { "Sort by Name", "Selection Sort", "O(n^2)" },
        { "Sort by Status", "Insertion Sort", "O(n^2)" },
        { "Grow utility array", "Copy to new array", "O(n)" },
        { "Matrix display/addition", "Nested loops", "O(n^2)" },
        { "Matrix multiplication", "Triple nested loops", "O(n^3)" },
        { "Row / column sum", "Single loop", "O(n)" },
        { "City statistics", "Traversal of all data", "O(n)" } };
    for (int i = 0; i < 14; i++)
        cout << setw(26) << rows[i][0] << setw(24) << rows[i][1] << rows[i][2] << "\n";
    printLine('-', 62);
    cout << "* plus O(n) duplicate-ID check before inserting.\n";
}

static void pointerDemo()
{
    printHeader("POINTER DEMONSTRATION");
    int value = 100;
    int* ptr = &value;
    cout << "int value = 100;\nint *ptr = &value;\n\n";
    cout << "  value   (the data)              = " << value << "\n";
    cout << "  &value  (address of value)      = " << &value << "\n";
    cout << "  ptr     (address stored in ptr) = " << ptr << "\n";
    cout << "  *ptr    (DEREFERENCE: data at that address) = " << *ptr << "\n";
    cout << "  &ptr    (ptr has its own address too)       = " << &ptr << "\n";
    *ptr = 250;
    cout << "\n*ptr = 250;   ->  value is now " << value << "\n";
    if (roadCount > 0)
    {
        Road* rp = &roads[0];
        cout << "\nRoad *rp = &roads[0];\n"
             << "  rp->name = " << rp->name << "   (same as (*rp).name)\n"
             << "  rp       = " << rp << "\n";
        if (roadCount > 1)
            cout << "  rp + 1   = " << (rp + 1) << "   (moved " << sizeof(Road)
                 << " bytes = one Road record)\n"
                 << "  (rp + 1)->name = " << (rp + 1)->name << "\n";
    }
    int* empty = nullptr;
    cout << "\nint *empty = nullptr;   // points to nothing\n"
         << "  empty == nullptr ? " << (empty == nullptr ? "true" : "false") << "\n"
         << "  Always check 'if (empty != nullptr)' before using *empty.\n"
         << "  Our find...ById() functions return nullptr when a record is not found.\n";
}

static void dynamicMemoryDemo()
{
    printHeader("DYNAMIC MEMORY DEMONSTRATION");
    int size = readInt("How many traffic readings to store? (1-20): ", 1, 20);
    int* trafficData = new int[size];
    cout << "\nint *trafficData = new int[" << size << "];\n"
         << "  Array starts at address " << trafficData << "\n\n";
    for (int i = 0; i < size; i++)
        trafficData[i] = readInt("  Traffic reading " + to_string(i + 1) + " (1-10): ", 1, 10);
    int sum = 0;
    for (int i = 0; i < size; i++)
        sum += *(trafficData + i);
    cout << "\n  Average traffic = " << fixed << setprecision(2) << (double)sum / size << "\n";
    cout.unsetf(ios::fixed);
    cout << setprecision(6);
    delete[] trafficData;
    trafficData = nullptr;
    cout << "\ndelete[] trafficData;   -> memory returned to the system\n"
         << "trafficData = nullptr;  -> pointer is now "
         << (trafficData == nullptr ? "nullptr (safe)" : "NOT null") << "\n\n"
         << "Why delete[]?  Memory from new[] is NOT freed automatically. Without\n"
         << "delete[] the program leaks memory. We use delete[] (with brackets)\n"
         << "because the memory was allocated as an ARRAY with new[].\n";
}

void showSystemInfo()
{
    int choice;
    do
    {
        printHeader("SYSTEM INFORMATION");
        cout << "[1] About the System & Team\n"
             << "[2] Data Structures & Big-O Analysis\n"
             << "[3] Pointer Demonstration\n"
             << "[4] Dynamic Memory Demonstration\n"
             << "[0] Back\n";
        choice = readInt("Enter your choice: ", 0, 4);
        switch (choice)
        {
            case 1: aboutSystem(); break;
            case 2: bigOTable(); break;
            case 3: pointerDemo(); break;
            case 4: dynamicMemoryDemo(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}

#include <iostream>
#include <cstdlib>
using namespace std;
static void showMainMenu()
{
    cout << "\n=========================================\n"
         << "    SMART CITY INFRASTRUCTURE SYSTEM\n"
         << "=========================================\n\n"
         << "[1] Road & Transportation Management\n"
         << "[2] Public Facility Management\n"
         << "[3] Emergency Service Management\n"
         << "[4] Utility Monitoring\n"
         << "[5] Citizen Service Requests\n"
         << "[6] City Statistics\n"
         << "[7] Search and Sort Records\n"
         << "[8] System Information\n"
         << "[0] Exit\n\n";
}

int main()
{
    atexit(freeUtilities);
    initUtilities(5);
    loadSampleRoads();
    loadSampleFacilities();
    loadSampleUnits();
    loadSampleUtilities();
    loadSampleRequests();
    int choice;
    do
    {
        showMainMenu();
        choice = readInt("Enter your choice: ", 0, 8);
        switch (choice)
        {
            case 1: roadMenu(); break;
            case 2: facilityMenu(); break;
            case 3: emergencyMenu(); break;
            case 4: utilityMenu(); break;
            case 5: requestMenu(); break;
            case 6: showCityStatistics(); pauseScreen(); break;
            case 7: searchSortCenter(); break;
            case 8: showSystemInfo(); break;
            case 0: break;
        }
    } while (choice != 0);
    freeUtilities();
    cout << "\nAll dynamic memory released. Thank you for using the\n"
         << "Smart City Infrastructure System. Goodbye!\n";
    return 0;
}
