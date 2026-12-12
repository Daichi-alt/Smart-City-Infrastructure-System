#include "requests.h"

Request requests[MAX];
int requestCount = 0;

// =====================================================================
//  MODULE 5: CITIZEN SERVICE REQUESTS
// =====================================================================

void printRequestHeader() {
    cout << left << setw(6) << "ID" << setw(17) << "Requester" << setw(13) << "Category"
         << setw(15) << "Location" << setw(10) << "Priority" << "Status\n";
    cout << "---------------------------------------------------------------------\n";
}

void printRequest(Request r) {
    cout << left << setw(6) << r.id << setw(17) << r.requester << setw(13) << r.category
         << setw(15) << r.location << setw(10) << r.priority << r.status << "\n";
}

int findRequest(int id) {
    for (int i = 0; i < requestCount; i++) {
        if (requests[i].id == id) return i;
    }
    return -1;
}

void viewRequests() {
    printTitle("ALL SERVICE REQUESTS");
    if (requestCount == 0) {
        cout << "No requests yet.\n";
        return;
    }
    printRequestHeader();
    for (int i = 0; i < requestCount; i++) {
        printRequest(requests[i]);
    }
    cout << "Total requests: " << requestCount << "\n";
}

void addRequest() {
    printTitle("NEW SERVICE REQUEST");
    if (requestCount == MAX) {
        cout << "[!] The request list is full.\n";
        return;
    }
    // The new ID is the biggest ID + 1
    int newID = 501;
    for (int i = 0; i < requestCount; i++) {
        if (requests[i].id >= newID) newID = requests[i].id + 1;
    }
    Request r;
    r.id = newID;
    cout << "Request ID: " << r.id << "\n";
    r.requester = getText("Your Name: ");
    cout << "Category: [1] Road Repair  [2] Water  [3] Electricity  [4] Waste  [5] Safety  [6] Other\n";
    int c = getNumber("Choose: ", 1, 6);
    if (c == 1) r.category = "Road Repair";
    if (c == 2) r.category = "Water";
    if (c == 3) r.category = "Electricity";
    if (c == 4) r.category = "Waste";
    if (c == 5) r.category = "Safety";
    if (c == 6) r.category = "Other";
    r.location = getText("Location: ");
    cout << "Priority: [1] Low  [2] Medium  [3] High\n";
    int p = getNumber("Choose: ", 1, 3);
    if (p == 1) r.priority = "Low";
    if (p == 2) r.priority = "Medium";
    if (p == 3) r.priority = "High";
    r.status = "Pending";             // every new request starts as Pending
    requests[requestCount] = r;
    requestCount++;
    cout << "[OK] Request #" << r.id << " submitted!\n";
}

void updateRequestStatus() {
    printTitle("UPDATE REQUEST STATUS");
    int index = findRequest(getNumber("Enter Request ID: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Request not found.\n";
        return;
    }
    Request *ptr = &requests[index];
    printRequestHeader();
    printRequest(*ptr);
    cout << "New Status: [1] Pending  [2] In Progress  [3] Resolved\n";
    int s = getNumber("Choose: ", 1, 3);
    if (s == 1) ptr->status = "Pending";
    if (s == 2) ptr->status = "In Progress";
    if (s == 3) ptr->status = "Resolved";
    cout << "[OK] Request #" << ptr->id << " is now " << ptr->status << ".\n";
}

void deleteRequest() {
    printTitle("DELETE REQUEST");
    int index = findRequest(getNumber("Enter Request ID to delete: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Request not found.\n";
        return;
    }
    if (!askYesNo("Delete request #" + to_string(requests[index].id) + "?")) {
        cout << "Delete cancelled.\n";
        return;
    }
    for (int i = index; i < requestCount - 1; i++) {
        requests[i] = requests[i + 1];
    }
    requestCount--;
    cout << "[OK] Request deleted! Total requests: " << requestCount << "\n";
}

void searchRequest() {
    printTitle("SEARCH REQUEST");
    int index = findRequest(getNumber("Enter Request ID: ", 1, 99999));
    if (index == -1) {
        cout << "[!] Request not found.\n";
    } else {
        printRequestHeader();
        printRequest(requests[index]);
    }
}

void requestMenu() {
    int choice;
    do {
        printTitle("CITIZEN SERVICE REQUESTS");
        cout << "[1] New Request\n[2] View Requests\n[3] Update Request Status\n";
        cout << "[4] Delete Request\n[5] Search Request\n[0] Back\n";
        choice = getNumber("Enter your choice: ", 0, 5);
        if (choice == 1) addRequest();
        if (choice == 2) viewRequests();
        if (choice == 3) updateRequestStatus();
        if (choice == 4) deleteRequest();
        if (choice == 5) searchRequest();
        if (choice != 0) pressEnter();
    } while (choice != 0);
}
