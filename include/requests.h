#ifndef REQUESTS_H
#define REQUESTS_H

#include "algorithms.h"

struct Request {
    int id;
    string requester;
    string category;      // Road Repair, Water, Electricity, Waste, Safety, Other
    string location;
    string priority;      // Low, Medium, High
    string status;        // Pending, In Progress, Resolved
};

extern Request requests[MAX];
extern int requestCount;

void printRequestHeader();
void printRequest(Request r);
int findRequest(int id);
void viewRequests();
void addRequest();
void updateRequestStatus();
void deleteRequest();
void searchRequest();
void requestMenu();

#endif
