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
 * Type: shopperT
 * --------------
 * What a run needs to know about a customer: the time of
 * arrival and the number of time units of service not yet
 * received.
 */

typedef struct {
    int arrivedAt;
    int serviceLeft;
} shopperT;

/*
 * Type: tallyT
 * ------------
 * The figures collected during one run.
 */

typedef struct {
    int served;          /* customers who reached a cashier */
    long waitSum;        /* sum of their waiting times      */
} tallyT;

/* Private function prototypes */

static void ShowParameters(void);
static double AverageWait(int numCashiers, int seed);
static void LetShopperIn(queueADT line, int now);
static void WorkOneCycle(shopperT **cashier, queueADT line,
                         int now, tallyT *tally);

/* Main program */

int main(int argc, char *argv[])
{
    int seed, cashiers;
    bool found;
    double wait;

    seed = (argc > 1) ? atoi(argv[1]) : (int) time(NULL);
    ShowParameters();
    printf("Cashiers   Average waiting time\n");
    found = FALSE;
    cashiers = 0;
    while (!found && cashiers < MaxCashiers) {
        cashiers++;
        wait = AverageWait(cashiers, seed);
        printf("%5d      %10.2f\n", cashiers, wait);
        found = (wait <= MaxAverageWait);
    }
    printf("\n");
    if (found) {
        printf("Cashiers needed: %d\n", cashiers);
    } else {
        printf("Even %d cashiers are not enough.\n", (int) MaxCashiers);
    }
    return (0);
}

/*
 * Function: ShowParameters
 * Usage: ShowParameters();
 * ------------------------
 * Displays the values of the parameters common to all runs.
 */

static void ShowParameters(void)
{
    printf("Simulation parameters:\n");
    printf("  %-20s%4d\n", "SimulationTime:", (int) SimulationTime);
    printf("  %-20s%7.2f\n", "ArrivalProbability:",
           (double) ArrivalProbability);
    printf("  %-20s%4d\n", "MinServiceTime:", (int) MinServiceTime);
    printf("  %-20s%4d\n", "MaxServiceTime:", (int) MaxServiceTime);
    printf("  %-20s%7.2f\n", "MaxAverageWait:", (double) MaxAverageWait);
    printf("\n");
}

/*
 * Function: AverageWait
 * Usage: wait = AverageWait(numCashiers, seed);
 * ---------------------------------------------
 * Runs one complete simulation with the given number of
 * cashiers, starting the random numbers from seed, and returns
 * the average time the customers spent in line.
 *
 * Customers arrive during the first SimulationTime units;
 * after that the run goes on only as long as somebody is still
 * waiting in line.  Because arrivals are the only events that
 * use random numbers, and they do not depend on the cashiers,
 * every run with the same seed generates the same customers.
 *
 * Before returning, the function releases the storage of the
 * run.  The line is empty by then, so the only customers left
 * are those at a cashier.
 */

static double AverageWait(int numCashiers, int seed)
{
    queueADT line;
    shopperT **atCashier;
    tallyT tally;
    int now, k;

    srand(seed);
    line = NewQueue();
    atCashier = NewArray(numCashiers, shopperT *);
    for (k = 0; k < numCashiers; k++) {
        atCashier[k] = NULL;
    }
    tally.served = 0;
    tally.waitSum = 0;
    now = 0;
    while (now < SimulationTime || !QueueIsEmpty(line)) {
        if (now < SimulationTime && RandomChance(ArrivalProbability)) {
            LetShopperIn(line, now);
        }
        for (k = 0; k < numCashiers; k++) {
            WorkOneCycle(&atCashier[k], line, now, &tally);
        }
        now++;
    }
    for (k = 0; k < numCashiers; k++) {
        if (atCashier[k] != NULL) FreeBlock(atCashier[k]);
    }
    FreeBlock(atCashier);
    FreeQueue(line);
    if (tally.served == 0) return (0);
    return ((double) tally.waitSum / tally.served);
}

/*
 * Function: LetShopperIn
 * Usage: LetShopperIn(line, now);
 * -------------------------------
 * Creates a customer who arrives at time now, with a random
 * service time, and puts that customer at the end of the line.
 */

static void LetShopperIn(queueADT line, int now)
{
    shopperT *shopper;

    shopper = New(shopperT *);
    shopper->arrivedAt = now;
    shopper->serviceLeft = RandomInteger(MinServiceTime, MaxServiceTime);
    Enqueue(line, shopper);
}

/*
 * Function: WorkOneCycle
 * Usage: WorkOneCycle(&atCashier[k], line, now, &tally);
 * ------------------------------------------------------
 * Performs one time cycle for one cashier; the first argument
 * is the address of the variable that holds the customer at
 * that cashier (NULL for a free cashier).  A busy cashier uses
 * up one unit of service time or, when none is left, lets the
 * customer go; a free one calls the next customer in line.
 */

static void WorkOneCycle(shopperT **cashier, queueADT line,
                         int now, tallyT *tally)
{
    shopperT *shopper;

    shopper = *cashier;
    if (shopper != NULL) {
        if (shopper->serviceLeft > 0) {
            shopper->serviceLeft--;
        } else {
            FreeBlock(shopper);
            *cashier = NULL;
        }
    } else if (!QueueIsEmpty(line)) {
        shopper = Dequeue(line);
        *cashier = shopper;
        tally->served++;
        tally->waitSum += now - shopper->arrivedAt;
    }
}
