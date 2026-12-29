/*
 * File: ex06.c
 * ------------
 * Chapter 10, exercise 6.
 *
 * Checkout-line simulation with several independent waiting
 * lines, one for each cashier, as in a supermarket.  The model
 * of time and of a single cashier is the one of the book's
 * checkout simulation; what changes is that an arriving
 * customer looks at all the lines and joins the one with the
 * fewest customers.
 *
 * In each unit of time, up to SimulationTime:
 *
 * 1. With probability ArrivalProbability a new customer
 *    arrives.  The customer joins the line with the fewest
 *    people, counting the person who is being served; among
 *    equal lines the first one is chosen.  The time the
 *    customer will need at the cashier is a random integer
 *    between MinServiceTime and MaxServiceTime.
 *
 * 2. Every cashier goes through one cycle: a free cashier
 *    starts serving the first customer of its own line; a busy
 *    one spends another time unit with its customer, who
 *    leaves when the service time is used up.
 *
 * At the end the program reports the same results as the
 * simulation in the chapter: the number of customers served,
 * the average time spent waiting in line, the longest wait and
 * the average line length (given both as the total number of
 * people waiting and per line).
 *
 * The program normally seeds the random numbers from the
 * clock.  An integer given on the command line is used as the
 * seed instead, so that a run can be repeated; ex06 and ex07
 * draw their random numbers in the same order, so with the
 * same seed they see exactly the same customers.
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
 * Type: lineT
 * -----------
 * One checkout stand: the queue of customers waiting there and
 * the customer at the cashier (NULL if the cashier is free).
 */

typedef struct {
    queueADT queue;
    customerT activeCustomer;
} lineT;

/*
 * Type: simDataT
 * --------------
 * The data of the simulation, passed by reference to every
 * function.
 */

typedef struct {
    lineT lines[NumCashiers];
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
static int ShortestLine(simDataT *sdp);
static int PeopleInLine(lineT *lp);
static void ProcessLine(simDataT *sdp, int k);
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
 * Creates the empty lines and clears the counters.
 */

static void InitializeSimulation(simDataT *sdp)
{
    int k;

    for (k = 0; k < NumCashiers; k++) {
        sdp->lines[k].queue = NewQueue();
        sdp->lines[k].activeCustomer = NULL;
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
 * Runs the simulation loop.  At the end of each time unit the
 * number of people waiting in all the lines is added to the
 * running total used for the average line length.
 */

static void RunSimulation(simDataT *sdp)
{
    int k;

    for (sdp->time = 0; sdp->time < SimulationTime; sdp->time++) {
        if (RandomChance(ArrivalProbability)) {
            EnqueueCustomer(sdp);
        }
        for (k = 0; k < NumCashiers; k++) {
            ProcessLine(sdp, k);
            sdp->totalLineLength += QueueLength(sdp->lines[k].queue);
        }
    }
}

/*
 * Function: EnqueueCustomer
 * Usage: EnqueueCustomer(&simData);
 * ---------------------------------
 * Creates a new customer and puts it in the shortest line.
 */

static void EnqueueCustomer(simDataT *sdp)
{
    customerT c;
    int k;

    sdp->numCustomers++;
    c = New(customerT);
    c->customerNumber = sdp->numCustomers;
    c->arrivalTime = sdp->time;
    c->serviceTime = RandomInteger(MinServiceTime, MaxServiceTime);
    k = ShortestLine(sdp);
    Enqueue(sdp->lines[k].queue, c);
    if (traceFlag) {
        printf("%4d: Customer %d arrives and joins line %d\n",
               sdp->time, c->customerNumber, k + 1);
    }
}

/*
 * Function: ShortestLine
 * Usage: k = ShortestLine(&simData);
 * ----------------------------------
 * Returns the index of the line with the fewest customers; if
 * several lines qualify, the one with the lowest index.
 */

static int ShortestLine(simDataT *sdp)
{
    int k, best;

    best = 0;
    for (k = 1; k < NumCashiers; k++) {
        if (PeopleInLine(&sdp->lines[k]) < PeopleInLine(&sdp->lines[best])) {
            best = k;
        }
    }
    return (best);
}

/*
 * Function: PeopleInLine
 * Usage: n = PeopleInLine(&line);
 * -------------------------------
 * Returns the number of customers an arriving person sees at a
 * checkout stand: those waiting plus the one being served.
 * Counting the customer at the cashier makes a stand with a
 * free cashier preferable to one that is busy but has nobody
 * waiting.
 */

static int PeopleInLine(lineT *lp)
{
    return (QueueLength(lp->queue) + ((lp->activeCustomer == NULL) ? 0 : 1));
}

/*
 * Function: ProcessLine
 * Usage: ProcessLine(&simData, k);
 * --------------------------------
 * Performs one time cycle for cashier k.  A free cashier takes
 * the next customer of its line, if any, and the waiting time
 * of that customer is recorded.  A busy cashier either uses up
 * one more unit of the customer's service time or, when none
 * is left, dismisses the customer and becomes free.
 */

static void ProcessLine(simDataT *sdp, int k)
{
    lineT *lp;
    customerT c;

    lp = &sdp->lines[k];
    c = lp->activeCustomer;
    if (c == NULL) {
        if (!QueueIsEmpty(lp->queue)) {
            c = Dequeue(lp->queue);
            lp->activeCustomer = c;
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
        lp->activeCustomer = NULL;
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
    double averageWait, averageLength;

    averageWait = (sdp->numServed == 0) ? 0
                  : (double) sdp->totalWaitTime / sdp->numServed;
    averageLength = (double) sdp->totalLineLength / SimulationTime;
    printf("Simulation results given the following parameters:\n");
    printf("  SimulationTime:     %4d\n", (int) SimulationTime);
    printf("  ArrivalProbability: %7.2f\n", (double) ArrivalProbability);
    printf("  MinServiceTime:     %4d\n", (int) MinServiceTime);
    printf("  MaxServiceTime:     %4d\n", (int) MaxServiceTime);
    printf("  NumCashiers:        %4d  (one line per cashier)\n",
           (int) NumCashiers);
    printf("\n");
    printf("Customers served:     %4d\n", sdp->numServed);
    printf("Average waiting time: %7.2f\n", averageWait);
    printf("Longest waiting time: %4d\n", sdp->maxWaitTime);
    printf("Average line length:  %7.2f  (all lines together)\n",
           averageLength);
    printf("                      %7.2f  (per line)\n",
           averageLength / NumCashiers);
}
