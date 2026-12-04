#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "hotel.h"

/* Result used for algorithm performance comparison */
typedef struct
{
    double executionTime;
    long long operations;
} AlgorithmResult;


/* ---------------------------------------------------------
   SEARCHING
   --------------------------------------------------------- */

/* Binary search for room number */
int binarySearchRoom(
    Room roomList[],
    int size,
    int roomNumber
);


/* ---------------------------------------------------------
   SORTING
   --------------------------------------------------------- */

/* Sort rooms according to price */
void mergeSortByPrice(
    Room roomList[],
    int left,
    int right
);

void quickSortByPrice(
    Room roomList[],
    int low,
    int high
);


/* ---------------------------------------------------------
   SMART ROOM RECOMMENDATION
   --------------------------------------------------------- */

/*
   Finds a suitable available room according to:
   - room type
   - guest count
   - maximum budget

   Returns array index or -1 if no room is found.
*/
int recommendRoom(
    Room roomList[],
    int size,
    const char roomType[],
    int guestCountRequired,
    double maxBudget
);


/* ---------------------------------------------------------
   HOUSEKEEPING SCHEDULING
   --------------------------------------------------------- */

/*
   Greedy Activity Selection

   Selects maximum compatible housekeeping tasks
   according to their start and end times.
*/
int optimizeHousekeepingSchedule(
    HousekeepingTask tasks[],
    int taskCount,
    HousekeepingTask selectedTasks[]
);


/* ---------------------------------------------------------
   RESOURCE ALLOCATION
   --------------------------------------------------------- */

/*
   0/1 Knapsack

   Used when hotel resources such as staff-hours
   or budget are limited.
*/
int resourceAllocationKnapsack(
    int capacity,
    int costs[],
    int benefits[],
    int itemCount
);


/* ---------------------------------------------------------
   STRING SEARCHING
   --------------------------------------------------------- */

/* Basic pattern search */
int naiveStringSearch(
    const char text[],
    const char pattern[]
);

/* KMP pattern search */
int kmpStringSearch(
    const char text[],
    const char pattern[]
);


/* ---------------------------------------------------------
   PERFORMANCE TESTING
   --------------------------------------------------------- */

AlgorithmResult testMergeSortPerformance(
    Room roomList[],
    int size
);

AlgorithmResult testQuickSortPerformance(
    Room roomList[],
    int size
);

#endif