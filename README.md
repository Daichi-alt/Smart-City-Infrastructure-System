# Smart City Infrastructure System

A console-based C++ system that lets a city administration manage roads and traffic, public facilities, emergency units, utilities and citizen service requests. Built for the Data Structures Milestone 3 / Final Project.

It demonstrates **arrays, pointers, dynamic memory (`new[]` / `delete[]`), linear and binary search, bubble / selection / insertion sort, and a matrix feature** (district connectivity matrix with display, addition, multiplication and row/column processing).

## Repository structure

```
Smart-City-Infrastructure-System/
├── README.md
├── SmartCity_SingleFile.cpp     <- everything in one file (for OnlineGDB)
├── src/
│   ├── main.cpp          Main Dashboard (menu [0]-[8])
│   ├── roads.cpp         Module 1  Road & Transportation (static array)
│   ├── facilities.cpp    Module 2  Public Facilities (static array)
│   ├── emergency.cpp     Module 3  Emergency Services (static array)
│   ├── utilities.cpp     Module 4  Utility Monitoring (DYNAMIC array)
│   ├── requests.cpp      Module 5  Citizen Service Requests (static array)
│   ├── search.cpp        Search & Sort Center menu + search dispatch
│   ├── sorting.cpp       Sort dispatch
│   ├── matrix.cpp        District Connectivity Matrix
│   ├── statistics.cpp    City Statistics + System Information (pointer demo)
│   └── utils.cpp         Input validation & display helpers
├── include/
│   ├── roads.h  facilities.h  emergency.h  utilities.h  requests.h
│   ├── algorithms.h      Linear/Binary Search, Bubble/Selection/Insertion Sort
│   ├── matrix.h  statistics.h  utils.h
├── docs/
│   ├── Technical_Manual.pdf
│   ├── System_Architecture.pdf
│   ├── Test_Report.pdf
│   ├── Big_O_Analysis.pdf
│   └── Final_Presentation.pptx
└── screenshots/                 (sample output of every feature)
```

## How to run (OnlineGDB)

1. Go to **onlinegdb.com** and set **Language** (top right) to **C++**.
2. Delete the sample code in `main.cpp`, paste the whole of `SmartCity_SingleFile.cpp`, and click **Run**.
3. Type your menu choices in the console at the bottom of the page.

The `src/` and `include/` folders hold the same program split into modules (the organised repository structure from the project guidelines). `SmartCity_SingleFile.cpp` is the same program combined into one file.

The program starts with sample records (7 roads, 6 facilities, 5 emergency units, 5 utilities, 6 requests) so every feature can be demonstrated immediately.

## Main menu

```
=========================================
    SMART CITY INFRASTRUCTURE SYSTEM
=========================================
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

## Where each requirement is implemented

| Requirement | Where |
|---|---|
| Arrays (traversal, insertion, update, deletion, search) | `roads.cpp` (`displayRoadTable`, `addRoad`, `updateRoad`, `deleteRoad`) and the same in every module |
| Pointers | `findRoadById()` etc. return `Road*`; `statistics.cpp` `pointerDemo()` (`int *ptr = &value;`); function pointers in `algorithms.h` |
| Dynamic memory | `utilities.cpp` (`new Utility[]`, `growUtilities()`, `freeUtilities()`), `statistics.cpp` (`int *trafficData = new int[roadCount]`) |
| Searching (2 techniques) | `algorithms.h`: `linearSearchById`, `linearSearchByName`, `binarySearchById` |
| Sorting | `algorithms.h`: `bubbleSortById`, `selectionSortByName`, `insertionSortByStatus` |
| Matrix | `matrix.cpp`: display, addition, multiplication, row/column sums, edit links, route check |
| City Statistics | `statistics.cpp` `showCityStatistics()` |
| Search & Sort Center | `search.cpp` `searchSortCenter()` |
| Input validation | `utils.cpp` `readInt`, `readLine`, `readOption`, `readYesNo` |
| Big-O analysis | `docs/Big_O_Analysis.pdf`, `docs/Technical_Manual.pdf` section 7, and in-program at [8] > [2] |

## Group members

1. Alcantara, Lander
2. Barretto, Jomarie
3. Bebo, Mark Joseph S.
4. Dagdag, Bencyl Nemenzo
5. Esguerra, Paula
6. Lhane, Mykhaylla
7. Lopez-Carpio, Curt Vanderlei
8. Panda, Abdul Gaffur
9. Pedro, Ken Adrian L.
