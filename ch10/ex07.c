/*
 * File: ex07.c
 * ------------
 * Chapter 10, exercise 7.
 *
 * Checkout-line simulation with a single waiting line served
 * by several cashiers.  It is the program of exercise 6 with
 * one change: all customers wait in the same queue, and in
 * each cycle any cashier that is free serves the customer at
 * the head of that queue.
 *
 * In each unit of time, up to SimulationTime:
 *
 * 1. With probability ArrivalProbability a new customer
 *    arrives and goes to the end of the line.  The service
 *    time is a random integer between MinServiceTime and
 *    MaxServiceTime.
 *
 * 2. Every cashier goes through one cycle: a free cashier
 *    takes the next customer from the common line; a busy one
 *    spends another time unit with its customer, who leaves
 *    when the service time is used up.
 *
 * The results reported are the number of customers served,
 * the average waiting time, the longest wait and the average
 * line length.
 *
 * As in ex06, an integer on the command line is used as the
 * random seed.  The two programs draw their random numbers in
 * the same order, so with the same seed and the same
 * parameters they are compared on identical customers.  The
 * comparison of the two strategies is in ex07.md.
 */

#include <stdio.h>
#include <stdlib.h>
#include "genlib.h"
#include "random.h"
#include "queue.h"

/* Simulation parameters */

#define SimulationTime     2000
#define ArrivalProbability 0.20
#define MinServiceTime     5
#define MaxServiceTime     15
#define NumCashiers        3

/*
 * Type: customerT
 * ---------------
 * A customer is a pointer to a record holding the customer
 * number (for the debugging trace), the arrival time and the
 * service time still required.
 */

typedef struct {
    int customerNumber;
    int arrivalTime;
    int serviceTime;
} *customerT;

/*
 * Type: simDataT
 * --------------
 * The data of the simulation: the common queue, the customer
 * at each cashier (NULL for a free cashier) and the counters.
 */

typedef struct {
    queueADT queue;
    customerT activeCustomers[NumCashiers];
    int time;
    int numCustomers;
    int numServed;
    long totalWaitTime;
    int maxWaitTime;
    long totalLineLength;
} simDataT;

/*
 * Debugging option: traceFlag
 * ---------------------------
 * Set this variable to TRUE to get a trace of the events.
 */

static bool traceFlag = FALSE;

/* Private function prototypes */

static void InitializeSimulation(simDataT *sdp);
static void RunSimulation(simDataT *sdp);
static void EnqueueCustomer(simDataT *sdp);
static void ProcessCashier(simDataT *sdp, int k);
static void ReportResults(simDataT *sdp);

/* Main program */

int main(int argc, char *argv[])
{
    simDataT simData;

    if (argc > 1) {
        srand(atoi(argv[1]));
    } else {
        Randomize();
    }
    InitializeSimulation(&simData);
    RunSimulation(&simData);
    ReportResults(&simData);
    return (0);
}

/*
 * Function: InitializeSimulation
 * Usage: InitializeSimulation(&simData);
 * --------------------------------------
 * Creates the empty line, frees all cashiers and clears the
 * counters.
 */

static void InitializeSimulation(simDataT *sdp)
{
    int k;

    sdp->queue = NewQueue();
    for (k = 0; k < NumCashiers; k++) {
        sdp->activeCustomers[k] = NULL;
    }
    sdp->numCustomers = 0;
    sdp->numServed = 0;
    sdp->totalWaitTime = 0;
    sdp->maxWaitTime = 0;
    sdp->totalLineLength = 0;
}

/*
 * Function: RunSimulation
 * Usage: RunSimulation(&simData);
 * -------------------------------
 * Runs the simulation loop.  The length of the line is sampled
 * at the end of every time unit.
 */

static void RunSimulation(simDataT *sdp)
{
    int k;

    for (sdp->time = 0; sdp->time < SimulationTime; sdp->time++) {
        if (RandomChance(ArrivalProbability)) {
            EnqueueCustomer(sdp);
        }
        for (k = 0; k < NumCashiers; k++) {
            ProcessCashier(sdp, k);
        }
        sdp->totalLineLength += QueueLength(sdp->queue);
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

    sdp->numCustomers++;
    c = New(customerT);
    c->customerNumber = sdp->numCustomers;
    c->arrivalTime = sdp->time;
    c->serviceTime = RandomInteger(MinServiceTime, MaxServiceTime);
    Enqueue(sdp->queue, c);
    if (traceFlag) {
        printf("%4d: Customer %d arrives and gets in line\n",
               sdp->time, c->customerNumber);
    }
}

/*
 * Function: ProcessCashier
 * Usage: ProcessCashier(&simData, k);
 * -----------------------------------
 * Performs one time cycle for cashier k.  A free cashier takes
 * the customer at the head of the common line, if there is
 * one, and the waiting time of that customer is recorded.  A
 * busy cashier either uses up one more unit of the customer's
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
            if (sdp->time - c->arrivalTime > sdp->maxWaitTime) {
                sdp->maxWaitTime = sdp->time - c->arrivalTime;
            }
            if (traceFlag) {
                printf("%4d: Customer %d reaches cashier %d\n",
                       sdp->time, c->customerNumber, k + 1);
            }
        }
    } else if (c->serviceTime == 0) {
        if (traceFlag) {
            printf("%4d: Customer %d leaves cashier %d\n",
                   sdp->time, c->customerNumber, k + 1);
        }
        FreeBlock(c);
        sdp->activeCustomers[k] = NULL;
    } else {
        c->serviceTime--;
    }
}

/*
 * Function: ReportResults
 * Usage: ReportResults(&simData);
 * -------------------------------
 * Displays the parameters and the results.
 */

static void ReportResults(simDataT *sdp)
{
    double averageWait;

    averageWait = (sdp->numServed == 0) ? 0
                  : (double) sdp->totalWaitTime / sdp->numServed;
    printf("Simulation results given the following parameters:\n");
    printf("  SimulationTime:     %4d\n", (int) SimulationTime);
    printf("  ArrivalProbability: %7.2f\n", (double) ArrivalProbability);
    printf("  MinServiceTime:     %4d\n", (int) MinServiceTime);
    printf("  MaxServiceTime:     %4d\n", (int) MaxServiceTime);
    printf("  NumCashiers:        %4d  (single line)\n", (int) NumCashiers);
    printf("\n");
    printf("Customers served:     %4d\n", sdp->numServed);
    printf("Average waiting time: %7.2f\n", averageWait);
    printf("Longest waiting time: %4d\n", sdp->maxWaitTime);
    printf("Average line length:  %7.2f\n",
           (double) sdp->totalLineLength / SimulationTime);
}
