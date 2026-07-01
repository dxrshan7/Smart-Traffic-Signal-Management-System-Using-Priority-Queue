#include <stdio.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#define sleep(x) Sleep((x) * 1000)
#else
#include <unistd.h>
#endif

#define MAX 100

// Vehicle Structur
typedef struct
{
    int id;
    char type[20];
    int priority;
    time_t arrivalTime;
} Vehicle;

// Priority Queue Structure
typedef struct
{
    Vehicle data[MAX];
    int size;
} PriorityQueue;

// Function Prototypes
void initQueue(PriorityQueue *pq);
void insertVehiclePQ(PriorityQueue *pq, Vehicle v);
Vehicle removeVehiclePQ(PriorityQueue *pq);
int isEmptyPQ(PriorityQueue *pq);
void displayPQ(PriorityQueue *pq);

int getPriority(char type[]);
void addVehicle(PriorityQueue lanes[], int lane, int id, char type[]);
void displayAllLanes(PriorityQueue lanes[]);
void processSignal(PriorityQueue lanes[]);

// Initialize Queue
void initQueue(PriorityQueue *pq)
{
    pq->size = 0;
}

// Insert Vehicle in Priority Order
void insertVehiclePQ(PriorityQueue *pq, Vehicle v)
{
    if (pq->size >= MAX)
    {
        printf("Queue Full!\n");
        return;
    }

    int i = pq->size - 1;

    while (i >= 0 && pq->data[i].priority > v.priority)
    {
        pq->data[i + 1] = pq->data[i];
        i--;
    }

    pq->data[i + 1] = v;
    pq->size++;
}

// Remove Highest Priority Vehicle
Vehicle removeVehiclePQ(PriorityQueue *pq)
{
    Vehicle v = pq->data[0];

    for (int i = 0; i < pq->size - 1; i++)
    {
        pq->data[i] = pq->data[i + 1];
    }

    pq->size--;

    return v;
}

// Check if Queue is Empty
int isEmptyPQ(PriorityQueue *pq)
{
    return pq->size == 0;
}

// Display Queue
void displayPQ(PriorityQueue *pq)
{
    for (int i = 0; i < pq->size; i++)
    {
        printf("ID:%d  Type:%s  Priority:%d\n",
               pq->data[i].id,
               pq->data[i].type,
               pq->data[i].priority);
    }
}

// Assign Priority
int getPriority(char type[])
{
    if (strcmp(type, "ambulance") == 0)
        return 1;
    if (strcmp(type, "truck") == 0)
        return 2;
    if (strcmp(type, "bus") == 0)
        return 3;
    if (strcmp(type, "car") == 0)
        return 4;
    if (strcmp(type, "bike") == 0)
        return 5;
    return 6;
}

// Add Vehicle to Lane
void addVehicle(PriorityQueue lanes[], int lane, int id, char type[])
{
    if (lane < 0 || lane >= 4)
    {
        printf("Invalid Lane!\n");
        return;
    }

    Vehicle v;

    v.id = id;
    strcpy(v.type, type);
    v.priority = getPriority(type);
    v.arrivalTime = time(NULL);

    insertVehiclePQ(&lanes[lane], v);
}

// Display All Lanes
void displayAllLanes(PriorityQueue lanes[])
{
    for (int i = 0; i < 4; i++)
    {
        printf("\nLane %d\n", i);

        if (isEmptyPQ(&lanes[i]))
            printf("Empty\n");
        else
            displayPQ(&lanes[i]);
    }
}

// Process Traffic Signal
void processSignal(PriorityQueue lanes[])
{
    int bestLane = -1;
    int bestPriority = 100;

    for (int i = 0; i < 4; i++)
    {
        if (!isEmptyPQ(&lanes[i]))
        {
            if (lanes[i].data[0].priority < bestPriority)
            {
                bestPriority = lanes[i].data[0].priority;
                bestLane = i;
            }
        }
    }

    if (bestLane == -1)
    {
        printf("\nNo vehicles waiting.\n");
        return;
    }

    printf("\n====================================\n");
    printf("GREEN Signal -> Lane %d\n", bestLane);

    time_t start = time(NULL);

    while (time(NULL) - start < 5)
    {
        if (isEmptyPQ(&lanes[bestLane]))
            break;

        Vehicle v = removeVehiclePQ(&lanes[bestLane]);

        printf("Vehicle Passed: ID:%d  Type:%s\n",
               v.id,
               v.type);

        sleep(1);
    }

    printf("RED Signal -> Lane %d\n", bestLane);
}

int main()
{
    PriorityQueue lanes[4];

    for (int i = 0; i < 4; i++)
        initQueue(&lanes[i]);

    // Add Vehicles
    addVehicle(lanes, 0, 1, "car");
    addVehicle(lanes, 0, 2, "bike");

    addVehicle(lanes, 1, 3, "bus");
    addVehicle(lanes, 1, 4, "car");

    addVehicle(lanes, 2, 5, "ambulance");
    addVehicle(lanes, 2, 6, "truck");

    addVehicle(lanes, 3, 7, "car");
    addVehicle(lanes, 3, 8, "bike");

    printf("=========== INITIAL TRAFFIC STATE ===========\n");

    displayAllLanes(lanes);

    printf("\n=========== SIGNAL PROCESS START ===========\n");

    while (1)
    {
        int allEmpty = 1;

        for (int i = 0; i < 4; i++)
        {
            if (!isEmptyPQ(&lanes[i]))
            {
                allEmpty = 0;
                break;
            }
        }

        if (allEmpty)
            break;

        processSignal(lanes);
    }

    printf("\n====================================\n");
    printf("All vehicles have crossed.\n");
    printf("Traffic simulation completed.\n");

    return 0;
     
}