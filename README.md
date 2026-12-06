# Smart City Infrastructure System

A console-based C++ program for our Data Structures Final Project. It helps a city administrator manage roads and traffic, public facilities, emergency units, utilities and citizen service requests.

It uses **structs, arrays, pointers, dynamic memory (`new[]` / `delete[]`), linear and binary search, bubble / selection / insertion sort, and a matrix** (district road connections).

## How to run (OnlineGDB)

**Easy way (one file):**
1. Go to **onlinegdb.com** and set **Language** to **C++**.
2. Delete the sample code, paste all of `SmartCity.cpp`, and click **Run**.

**Multi-file way (src + include):**
1. On OnlineGDB (Language: C++), replace the code in `main.cpp` with our `src/main.cpp`.
2. Click the **+** (New File) button and add every file from `src/` and `include/` with the same names.
3. Click **Run**.

## Files

```
Smart-City-Infrastructure-System/
├── README.md
├── src/
│   ├── main.cpp          <- dashboard, input helpers, statistics, system info
│   ├── roads.cpp         <- Module 1: Roads
│   ├── facilities.cpp    <- Module 2: Public Facilities
│   ├── emergency.cpp     <- Module 3: Emergency Units
│   ├── utilities.cpp     <- Module 4: Utilities (dynamic memory)
│   ├── requests.cpp      <- Module 5: Citizen Requests
│   ├── search.cpp        <- linear and binary search
│   ├── sorting.cpp       <- bubble, selection, insertion sort
│   └── matrix.cpp        <- district matrix operations
├── include/
│   ├── roads.h
│   ├── facilities.h
│   ├── emergency.h
│   ├── utilities.h
│   ├── requests.h
│   └── algorithms.h
├── docs/
│   ├── Technical_Manual.pdf
│   ├── System_Architecture.pdf
│   ├── Test_Report.pdf
│   ├── Big_O_Analysis.pdf
│   └── Final_Presentation.pptx
├── screenshots/          <- pictures of every feature
├── SmartCity.cpp             <- whole program in one file (for OnlineGDB)
└── SmartCity_NoComments.cpp  <- same program without comments
```

## Main menu

```
[1] Road & Transportation Management
[2] Public Facility Management
[3] Emergency Service Management
[4] Utility Monitoring
[5] Citizen Service Requests
[6] City Statistics
[7] Search and Sort Records
[8] System Information
[0] Exit
```

## Where each requirement is in the code

| Requirement | Function(s) | File |
|---|---|---|
| Arrays (traversal, insertion, update, deletion, search) | `viewRoads`, `addRoad`, `updateRoad`, `deleteRoad`, `linearSearchRoad` | `src/roads.cpp` |
| Pointers | `updateRoad` (`Road *ptr = &roads[index];`), `pointerDemo` | `src/roads.cpp`, `src/main.cpp` |
| Dynamic memory | `createUtilityArray`, `growUtilityArray`, `deleteUtilityArray`, `showStatistics` | `src/utilities.cpp`, `src/main.cpp` |
| Searching | `linearSearchRoad`, `linearSearchByName`, `binarySearchRoad` | `src/roads.cpp`, `src/search.cpp` |
| Sorting | `bubbleSortByID`, `selectionSortByName`, `insertionSortByCondition` | `src/sorting.cpp` |
| Matrix | `displayMatrix`, `roadsPerDistrict`, `matrixAddition`, `matrixMultiplication` | `src/matrix.cpp` |
| Statistics | `showStatistics` | `src/main.cpp` |
| Input validation | `getNumber`, `getText`, `askYesNo` | `src/main.cpp` |

## Group members

1. Alcantara, Lander
2. Barretto, Jomarie
3. Bebo, Mark Joseph S.
4. Dagdag, Bencyl Nemenzo
5. Esguerra, Paula
6. Jovero, Mykhaylla
7. Lopez-Carpio, Curt Vanderlei
8. Panda, Abdul Gaffur
9. Pedro, Ken Adrian L.
