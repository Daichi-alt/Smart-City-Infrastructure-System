// ============================================================================
//  requests.h  -  Module 5: Citizen Service Requests
// ============================================================================
#ifndef REQUESTS_H
#define REQUESTS_H

#include <string>
#include "utils.h"

struct Request
{
    int id;                 // Request ID
    std::string name;       // Citizen / Requester name
    std::string category;   // Road Repair, Water, Electricity, Waste, Public Safety, Other
    std::string location;
    std::string priority;   // Low, Medium, High
    std::string status;     // Pending, In Progress, Resolved
};

extern Request requests[MAX_RECORDS];
extern int requestCount;

void loadSampleRequests();
void requestMenu();
void displayRequestTable(const Request arr[], int n);
Request* findRequestById(int id);

#endif
