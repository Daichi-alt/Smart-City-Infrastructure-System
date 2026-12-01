// ============================================================================
//  requests.cpp  -  Module 5: Citizen Service Requests
//  Demonstrates: static ARRAY of structs, CRUD, status workflow
//  (Pending -> In Progress -> Resolved), priority-based processing.
// ============================================================================
#include <iostream>
#include <iomanip>
#include <string>
#include "../include/requests.h"
#include "../include/algorithms.h"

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
    requests[0] = { 503, "Juan Dela Cruz",  "Road Repair",   "Rizal Avenue",       "High",   "Pending" };
    requests[1] = { 501, "Maria Santos",    "Water",         "Downtown",           "Medium", "Resolved" };
    requests[2] = { 506, "Pedro Reyes",     "Electricity",   "Eastport",           "High",   "In Progress" };
    requests[3] = { 502, "Ana Garcia",      "Waste",         "Southgate",          "Low",    "Pending" };
    requests[4] = { 505, "Jose Ramos",      "Public Safety", "Northville",         "Medium", "Pending" };
    requests[5] = { 504, "Liza Mendoza",    "Road Repair",   "Bonifacio Highway",  "High",   "Resolved" };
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

// Next free ID = largest ID + 1 (a traversal to find the maximum)  O(n)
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
    r.id = nextRequestId();                 // ID is generated automatically
    cout << "Request ID (auto): " << r.id << "\n";
    r.name = readLine("Citizen / Requester Name: ");
    r.category = readOption("Category:", CATEGORIES, CATEGORY_COUNT);
    r.location = readLine("Location of concern: ");
    r.priority = readOption("Priority:", PRIORITIES, PRIORITY_COUNT);
    r.status = "Pending";                   // every new request starts as Pending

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

// Picks the PENDING request with the HIGHEST priority (first one wins a tie)
// and moves it to "In Progress".  O(n)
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
