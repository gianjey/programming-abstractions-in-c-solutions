/*
 * File: ex08.c
 * ------------
 * Chapter 10, exercise 8.
 *
 * This program uses the single-line, multiple-cashier checkout
 * simulation of exercise 7 to find out how many cashiers a
 * store needs in order to keep the average waiting time at or
 * below the threshold MaxAverageWait.
 *
 * The complete simulation is run with 1 cashier, then with 2,
 * and so on.  Every parameter except the number of cashiers
 * stays the same from run to run; the random number generator
 * is also restarted from the same seed before each run, so
 * every staffing level is tried on exactly the same sequence
 * of customers (arrival times and service times).  The search
 * stops at the first run whose average wait is acceptable, and
 * the program displays the number of cashiers used in it.
 *
 * Customers who are still in line when a run ends would not
 * count in the average, which would make an overloaded store
 * look better than it is.  Each run therefore closes the doors
 * at SimulationTime (no more arrivals) and continues until
 * everybody who arrived has reached a cashier.
 *
 * An integer on the command line is used as the random seed;
 * otherwise the seed comes from the clock.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "genlib.h"
#include "random.h"
#include "queue.h"

/* Simulation parameters */

#define SimulationTime     2000
#define ArrivalProbability 0.40
#define MinServiceTime     5
#define MaxServiceTime     15
#define MaxAverageWait     5.0     /* acceptable average wait */
#define MaxCashiers        100     /* upper limit of the search */

/*
 * Type: customerT
 * ---------------
 * A customer is a pointer to a record holding the arrival time
 * and the service time still required.
 */

typedef struct {
    int arrivalTime;
    int serviceTime;
} *customerT;

/*
 * Type: simDataT
 * --------------
 * The data of one run of the simulation.  The number of
 * cashiers is a variable here, so the array of customers being
 * served (NULL for a free cashier) is allocated dynamically.
 */

typedef struct {
    queueADT queue;
    int numCashiers;
    customerT *activeCustomers;
    int time;
    int numServed;
    long totalWaitTime;
} simDataT;

/* Private function prototypes */

static double AverageWait(int numCashiers, int seed);
static void InitializeSimulation(simDataT *sdp, int numCashiers);
static void RunSimulation(simDataT *sdp);
static void EnqueueCustomer(simDataT *sdp);
static void ProcessCashier(simDataT *sdp, int k);
static void FreeSimulation(simDataT *sdp);

/* Main program */

int main(int argc, char *argv[])
{
    int seed, n;
    double wait;

    seed = (argc > 1) ? atoi(argv[1]) : (int) time(NULL);
    printf("Simulation parameters:\n");
    printf("  SimulationTime:     %4d\n", (int) SimulationTime);
    printf("  ArrivalProbability: %7.2f\n", (double) ArrivalProbability);
    printf("  MinServiceTime:     %4d\n", (int) MinServiceTime);
    printf("  MaxServiceTime:     %4d\n", (int) MaxServiceTime);
    printf("  MaxAverageWait:     %7.2f\n", (double) MaxAverageWait);
    printf("\n");
    printf("Cashiers   Average waiting time\n");
    for (n = 1; n <= MaxCashiers; n++) {
        wait = AverageWait(n, seed);
        printf("%5d      %10.2f\n", n, wait);
        if (wait <= MaxAverageWait) break;
    }
    printf("\n");
    if (n > MaxCashiers) {
        printf("Even %d cashiers are not enough.\n", (int) MaxCashiers);
    } else {
        printf("Cashiers needed: %d\n", n);
    }
    return (0);
}

/*
 * Function: AverageWait
 * Usage: wait = AverageWait(numCashiers, seed);
 * ---------------------------------------------
 * Runs one complete simulation with the given number of
 * cashiers, starting the random numbers from seed, and returns
 * the average time the customers spent in line.
 */

static double AverageWait(int numCashiers, int seed)
{
    simDataT simData;
    double result;

    srand(seed);
    InitializeSimulation(&simData, numCashiers);
    RunSimulation(&simData);
    if (simData.numServed == 0) {
        result = 0;
    } else {
        result = (double) simData.totalWaitTime / simData.numServed;
    }
    FreeSimulation(&simData);
    return (result);
}

/*
 * Function: InitializeSimulation
 * Usage: InitializeSimulation(&simData, numCashiers);
 * ---------------------------------------------------
 * Prepares the data block for a run with numCashiers cashiers.
 */

static void InitializeSimulation(simDataT *sdp, int numCashiers)
{
    int k;

    sdp->queue = NewQueue();
    sdp->numCashiers = numCashiers;
    sdp->activeCustomers = NewArray(numCashiers, customerT);
    for (k = 0; k < numCashiers; k++) {
        sdp->activeCustomers[k] = NULL;
    }
    sdp->numServed = 0;
    sdp->totalWaitTime = 0;
}

/*
 * Function: RunSimulation
 * Usage: RunSimulation(&simData);
 * -------------------------------
 * Runs the simulation.  Customers arrive during the first
 * SimulationTime units; after that the loop goes on only as
 * long as somebody is still waiting in line.  Because arrivals
 * are the only events that use random numbers, and they do not
 * depend on the cashiers, every run with the same seed
 * generates the same customers.
 */

static void RunSimulation(simDataT *sdp)
{
    int k;

    for (sdp->time = 0;
         sdp->time < SimulationTime || !QueueIsEmpty(sdp->queue);
         sdp->time++) {
        if (sdp->time < SimulationTime
            && RandomChance(ArrivalProbability)) {
            EnqueueCustomer(sdp);
        }
        for (k = 0; k < sdp->numCashiers; k++) {
            ProcessCashier(sdp, k);
        }
    }
}

/*
 * Function: EnqueueCustomer
 * Usage: EnqueueCustomer(&simData);
 * ---------------------------------
 * Creates a new customer and puts it at the end of the line.
 */

static void EnqueueCustomer(simDataT *sdp)
{
    customerT c;

    c = New(customerT);
    c->arrivalTime = sdp->time;
    c->serviceTime = RandomInteger(MinServiceTime, MaxServiceTime);
    Enqueue(sdp->queue, c);
}

/*
 * Function: ProcessCashier
 * Usage: ProcessCashier(&simData, k);
 * -----------------------------------
 * Performs one time cycle for cashier k: a free cashier takes
 * the next customer in line; a busy one uses up one unit of
 * service time or, when none is left, dismisses the customer.
 */

static void ProcessCashier(simDataT *sdp, int k)
{
    customerT c;

    c = sdp->activeCustomers[k];
    if (c == NULL) {
        if (!QueueIsEmpty(sdp->queue)) {
            c = Dequeue(sdp->queue);
            sdp->activeCustomers[k] = c;
            sdp->numServed++;
            sdp->totalWaitTime += sdp->time - c->arrivalTime;
        }
    } else if (c->serviceTime == 0) {
        FreeBlock(c);
        sdp->activeCustomers[k] = NULL;
    } else {
        c->serviceTime--;
    }
}

/*
 * Function: FreeSimulation
 * Usage: FreeSimulation(&simData);
 * --------------------------------
 * Releases the storage used by a run: the customers still at a
 * cashier (the line is empty when a run ends), the array and
 * the queue.
 */

static void FreeSimulation(simDataT *sdp)
{
    int k;

    for (k = 0; k < sdp->numCashiers; k++) {
        if (sdp->activeCustomers[k] != NULL) {
            FreeBlock(sdp->activeCustomers[k]);
        }
    }
    FreeBlock(sdp->activeCustomers);
    FreeQueue(sdp->queue);
}
