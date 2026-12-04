#include "algorithms.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static long long mergeOperations = 0;
static long long quickOperations = 0;


/* ---------------------------------------------------------
   BINARY SEARCH
   --------------------------------------------------------- */

int binarySearchRoom(
    Room roomList[],
    int size,
    int roomNumber
)
{
    int low = 0;
    int high = size - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (roomList[mid].roomNumber == roomNumber)
            return mid;

        if (roomList[mid].roomNumber < roomNumber)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}


/* ---------------------------------------------------------
   MERGE SORT
   --------------------------------------------------------- */

static void mergeRooms(
    Room roomList[],
    int left,
    int mid,
    int right
)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Room *first;
    Room *second;

    int i;
    int j;
    int k;

    first = (Room *)malloc(n1 * sizeof(Room));
    second = (Room *)malloc(n2 * sizeof(Room));

    if (first == NULL || second == NULL)
    {
        free(first);
        free(second);
        return;
    }

    for (i = 0; i < n1; i++)
        first[i] = roomList[left + i];

    for (j = 0; j < n2; j++)
        second[j] = roomList[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2)
    {
        mergeOperations++;

        if (first[i].price <= second[j].price)
        {
            roomList[k] = first[i];
            i++;
        }
        else
        {
            roomList[k] = second[j];
            j++;
        }

        k++;
    }

    while (i < n1)
    {
        roomList[k] = first[i];
        i++;
        k++;
        mergeOperations++;
    }

    while (j < n2)
    {
        roomList[k] = second[j];
        j++;
        k++;
        mergeOperations++;
    }

    free(first);
    free(second);
}


void mergeSortByPrice(
    Room roomList[],
    int left,
    int right
)
{
    int mid;

    if (left >= right)
        return;

    mid = left + (right - left) / 2;

    mergeSortByPrice(
        roomList,
        left,
        mid
    );

    mergeSortByPrice(
        roomList,
        mid + 1,
        right
    );

    mergeRooms(
        roomList,
        left,
        mid,
        right
    );
}


/* ---------------------------------------------------------
   QUICK SORT
   --------------------------------------------------------- */

static void swapRooms(Room *a, Room *b)
{
    Room temp;

    temp = *a;
    *a = *b;
    *b = temp;
}


static int partitionRooms(
    Room roomList[],
    int low,
    int high
)
{
    double pivot;
    int i;
    int j;

    pivot = roomList[high].price;
    i = low - 1;

    for (j = low; j < high; j++)
    {
        quickOperations++;

        if (roomList[j].price <= pivot)
        {
            i++;

            swapRooms(
                &roomList[i],
                &roomList[j]
            );
        }
    }

    swapRooms(
        &roomList[i + 1],
        &roomList[high]
    );

    return i + 1;
}


void quickSortByPrice(
    Room roomList[],
    int low,
    int high
)
{
    int pivotIndex;

    if (low < high)
    {
        pivotIndex =
            partitionRooms(
                roomList,
                low,
                high
            );

        quickSortByPrice(
            roomList,
            low,
            pivotIndex - 1
        );

        quickSortByPrice(
            roomList,
            pivotIndex + 1,
            high
        );
    }
}


/* ---------------------------------------------------------
   SMART ROOM RECOMMENDATION
   --------------------------------------------------------- */

int recommendRoom(
    Room roomList[],
    int size,
    const char roomType[],
    int guestCountRequired,
    double maxBudget
)
{
    int i;
    int bestIndex = -1;
    double bestPrice = -1.0;

    if (roomType == NULL ||
        guestCountRequired <= 0 ||
        maxBudget <= 0)
    {
        return -1;
    }

    for (i = 0; i < size; i++)
    {
        if (roomList[i].status != ROOM_AVAILABLE)
            continue;

        if (strcmp(roomList[i].type, roomType) != 0)
            continue;

        if (roomList[i].capacity < guestCountRequired)
            continue;

        if (roomList[i].price > maxBudget)
            continue;

        /*
           Among valid rooms, choose the best room
           closest to the guest's maximum budget.
        */

        if (roomList[i].price > bestPrice)
        {
            bestPrice = roomList[i].price;
            bestIndex = i;
        }
    }

    return bestIndex;
}


/* ---------------------------------------------------------
   HOUSEKEEPING - GREEDY ACTIVITY SELECTION
   --------------------------------------------------------- */

static void sortTasksByEndTime(
    HousekeepingTask tasks[],
    int count
)
{
    int i;
    int j;

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (tasks[j].endTime >
                tasks[j + 1].endTime)
            {
                HousekeepingTask temp;

                temp = tasks[j];
                tasks[j] = tasks[j + 1];
                tasks[j + 1] = temp;
            }
        }
    }
}


int optimizeHousekeepingSchedule(
    HousekeepingTask tasks[],
    int taskCount,
    HousekeepingTask selectedTasks[]
)
{
    HousekeepingTask *copy;
    int selectedCount;
    int lastEndTime;
    int i;

    if (tasks == NULL ||
        selectedTasks == NULL ||
        taskCount <= 0)
    {
        return 0;
    }

    copy = (HousekeepingTask *)
        malloc(taskCount * sizeof(HousekeepingTask));

    if (copy == NULL)
        return 0;

    for (i = 0; i < taskCount; i++)
        copy[i] = tasks[i];

    sortTasksByEndTime(
        copy,
        taskCount
    );

    selectedCount = 0;

    /*
       Ignore tasks which are already completed.
    */

    for (i = 0; i < taskCount; i++)
    {
        if (!copy[i].completed)
        {
            selectedTasks[selectedCount] = copy[i];
            selectedCount++;
            lastEndTime = copy[i].endTime;
            break;
        }
    }

    if (selectedCount == 0)
    {
        free(copy);
        return 0;
    }

    for (i = i + 1; i < taskCount; i++)
    {
        if (!copy[i].completed &&
            copy[i].startTime >= lastEndTime)
        {
            selectedTasks[selectedCount] =
                copy[i];

            selectedCount++;

            lastEndTime =
                copy[i].endTime;
        }
    }

    free(copy);

    return selectedCount;
}


/* ---------------------------------------------------------
   0/1 KNAPSACK
   --------------------------------------------------------- */

int resourceAllocationKnapsack(
    int capacity,
    int costs[],
    int benefits[],
    int itemCount
)
{
    int **dp;
    int i;
    int w;
    int answer;

    if (capacity <= 0 ||
        itemCount <= 0 ||
        costs == NULL ||
        benefits == NULL)
    {
        return 0;
    }

    dp = (int **)
        malloc((itemCount + 1) * sizeof(int *));

    if (dp == NULL)
        return 0;

    for (i = 0; i <= itemCount; i++)
    {
        dp[i] =
            (int *)
            malloc((capacity + 1) * sizeof(int));

        if (dp[i] == NULL)
        {
            int j;

            for (j = 0; j < i; j++)
                free(dp[j]);

            free(dp);

            return 0;
        }
    }

    for (i = 0; i <= itemCount; i++)
    {
        for (w = 0; w <= capacity; w++)
        {
            if (i == 0 || w == 0)
            {
                dp[i][w] = 0;
            }

            else if (costs[i - 1] <= w)
            {
                int include;
                int exclude;

                include =
                    benefits[i - 1] +
                    dp[i - 1]
                      [w - costs[i - 1]];

                exclude =
                    dp[i - 1][w];

                if (include > exclude)
                    dp[i][w] = include;
                else
                    dp[i][w] = exclude;
            }

            else
            {
                dp[i][w] =
                    dp[i - 1][w];
            }
        }
    }

    answer =
        dp[itemCount][capacity];

    for (i = 0; i <= itemCount; i++)
        free(dp[i]);

    free(dp);

    return answer;
}


/* ---------------------------------------------------------
   NAIVE STRING SEARCH
   --------------------------------------------------------- */

int naiveStringSearch(
    const char text[],
    const char pattern[]
)
{
    int textLength;
    int patternLength;
    int i;
    int j;

    if (text == NULL ||
        pattern == NULL)
    {
        return -1;
    }

    textLength = strlen(text);
    patternLength = strlen(pattern);

    if (patternLength == 0)
        return 0;

    if (patternLength > textLength)
        return -1;

    for (i = 0;
         i <= textLength - patternLength;
         i++)
    {
        j = 0;

        while (
            j < patternLength &&
            text[i + j] == pattern[j]
        )
        {
            j++;
        }

        if (j == patternLength)
            return i;
    }

    return -1;
}


/* ---------------------------------------------------------
   KMP STRING SEARCH
   --------------------------------------------------------- */

static void buildLPS(
    const char pattern[],
    int patternLength,
    int lps[]
)
{
    int length = 0;
    int i = 1;

    lps[0] = 0;

    while (i < patternLength)
    {
        if (pattern[i] == pattern[length])
        {
            length++;
            lps[i] = length;
            i++;
        }

        else
        {
            if (length != 0)
            {
                length =
                    lps[length - 1];
            }

            else
            {
                lps[i] = 0;
                i++;
            }
        }
    }
}


int kmpStringSearch(
    const char text[],
    const char pattern[]
)
{
    int textLength;
    int patternLength;

    int *lps;

    int i = 0;
    int j = 0;

    if (text == NULL ||
        pattern == NULL)
    {
        return -1;
    }

    textLength = strlen(text);
    patternLength = strlen(pattern);

    if (patternLength == 0)
        return 0;

    if (patternLength > textLength)
        return -1;

    lps =
        (int *)
        malloc(patternLength * sizeof(int));

    if (lps == NULL)
        return -1;

    buildLPS(
        pattern,
        patternLength,
        lps
    );

    while (i < textLength)
    {
        if (text[i] == pattern[j])
        {
            i++;
            j++;
        }

        if (j == patternLength)
        {
            int result =
                i - j;

            free(lps);

            return result;
        }

        if (
            i < textLength &&
            text[i] != pattern[j]
        )
        {
            if (j != 0)
            {
                j =
                    lps[j - 1];
            }
            else
            {
                i++;
            }
        }
    }

    free(lps);

    return -1;
}


/* ---------------------------------------------------------
   PERFORMANCE TESTING
   --------------------------------------------------------- */

AlgorithmResult testMergeSortPerformance(
    Room roomList[],
    int size
)
{
    AlgorithmResult result;

    Room *copy;

    clock_t start;
    clock_t finish;

    int i;

    result.executionTime = 0.0;
    result.operations = 0;

    if (roomList == NULL ||
        size <= 0)
    {
        return result;
    }

    copy =
        (Room *)
        malloc(size * sizeof(Room));

    if (copy == NULL)
        return result;

    for (i = 0; i < size; i++)
        copy[i] = roomList[i];

    mergeOperations = 0;

    start = clock();

    mergeSortByPrice(
        copy,
        0,
        size - 1
    );

    finish = clock();

    result.executionTime =
        (double)(finish - start) /
        CLOCKS_PER_SEC;

    result.operations =
        mergeOperations;

    free(copy);

    return result;
}


AlgorithmResult testQuickSortPerformance(
    Room roomList[],
    int size
)
{
    AlgorithmResult result;

    Room *copy;

    clock_t start;
    clock_t finish;

    int i;

    result.executionTime = 0.0;
    result.operations = 0;

    if (roomList == NULL ||
        size <= 0)
    {
        return result;
    }

    copy =
        (Room *)
        malloc(size * sizeof(Room));

    if (copy == NULL)
        return result;

    for (i = 0; i < size; i++)
        copy[i] = roomList[i];

    quickOperations = 0;

    start = clock();

    quickSortByPrice(
        copy,
        0,
        size - 1
    );

    finish = clock();

    result.executionTime =
        (double)(finish - start) /
        CLOCKS_PER_SEC;

    result.operations =
        quickOperations;

    free(copy);

    return result;
}