/*
 * File: ex07.c
 * ------------
 * Chapter 10, exercise 7.
 *
 * Checkout-line simulation with a single waiting line served
 * by several cashiers.  It is the program of exercise 6 with
 * one change: all customers wait in the same queue, and in
 * each cycle any cashier that is free calls the customer at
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
 *    calls the next customer from the common line; a busy one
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
 * Type: shopperT
 * --------------
 * What the simulation knows about a customer: a serial number
 * (used only by the event log), the time of arrival and the
 * number of time units of service not yet received.
 */

typedef struct {
    int serial;
    int arrivedAt;
    int serviceLeft;
} shopperT;

/*
 * Type: tallyT
 * ------------
 * The figures collected for the final report.
 */

typedef struct {
    int served;          /* customers who reached a cashier      */
    long waitSum;        /* sum of their waiting times           */
    int waitMax;         /* longest waiting time                 */
    long lengthSum;      /* sum of the line lengths, every cycle */
} tallyT;

/*
 * Option: logEvents
 * -----------------
 * Change this variable to TRUE to have every arrival, start of
 * service and departure listed as it happens.
 */

static bool logEvents = FALSE;

/* Private function prototypes */

static shopperT *NewShopper(int serial, int now);
static void WorkOneCycle(shopperT **cashier, int number, queueADT line,
                         int now, tallyT *tally);
static void ReportResults(tallyT *tally);
static void ShowWhole(string label, int value, string note);
static void ShowReal(string label, double value, string note);

/* Main program */

int main(int argc, char *argv[])
{
    queueADT line;
    shopperT *atCashier[NumCashiers], *shopper;
    tallyT tally = { 0, 0, 0, 0 };
    int now, k, arrivals;

    if (argc > 1) {
        srand(atoi(argv[1]));
    } else {
        Randomize();
    }
    line = NewQueue();
    for (k = 0; k < NumCashiers; k++) {
        atCashier[k] = NULL;
    }
    arrivals = 0;
    for (now = 0; now < SimulationTime; now++) {
        if (RandomChance(ArrivalProbability)) {
            shopper = NewShopper(++arrivals, now);
            Enqueue(line, shopper);
            if (logEvents) {
                printf("[%4d] #%d arrives, joins the line\n",
                       now, shopper->serial);
            }
        }
        for (k = 0; k < NumCashiers; k++) {
            WorkOneCycle(&atCashier[k], k + 1, line, now, &tally);
        }
        tally.lengthSum += QueueLength(line);
    }
    ReportResults(&tally);
    return (0);
}

/*
 * Function: NewShopper
 * Usage: shopper = NewShopper(serial, now);
 * -----------------------------------------
 * Creates the record of a customer who arrives at time now and
 * draws the service time that customer will need.
 */

static shopperT *NewShopper(int serial, int now)
{
    shopperT *shopper;

    shopper = New(shopperT *);
    shopper->serial = serial;
    shopper->arrivedAt = now;
    shopper->serviceLeft = RandomInteger(MinServiceTime, MaxServiceTime);
    return (shopper);
}

/*
 * Function: WorkOneCycle
 * Usage: WorkOneCycle(&atCashier[k], k + 1, line, now, &tally);
 * -------------------------------------------------------------
 * Performs one time cycle for one cashier.  The first argument
 * is the address of the variable that holds the customer at
 * that cashier (NULL for a free cashier); number identifies
 * the cashier in the event log.  A busy cashier either uses up
 * one more unit of the customer's service time or, when none
 * is left, lets the customer go.  A free cashier calls the
 * customer at the head of the common line, if there is one,
 * and the time that customer has waited goes into the tally.
 */

static void WorkOneCycle(shopperT **cashier, int number, queueADT line,
                         int now, tallyT *tally)
{
    shopperT *shopper;
    int waited;

    shopper = *cashier;
    if (shopper != NULL) {
        if (shopper->serviceLeft > 0) {
            shopper->serviceLeft--;
            return;
        }
        if (logEvents) {
            printf("[%4d] #%d is done at cashier %d\n",
                   now, shopper->serial, number);
        }
        FreeBlock(shopper);
        *cashier = NULL;
    } else if (!QueueIsEmpty(line)) {
        shopper = Dequeue(line);
        *cashier = shopper;
        waited = now - shopper->arrivedAt;
        tally->served++;
        tally->waitSum += waited;
        if (waited > tally->waitMax) tally->waitMax = waited;
        if (logEvents) {
            printf("[%4d] #%d is called by cashier %d\n",
                   now, shopper->serial, number);
        }
    }
}

/*
 * Function: ReportResults
 * Usage: ReportResults(&tally);
 * -----------------------------
 * Displays the parameters and the results.
 */

static void ReportResults(tallyT *tally)
{
    double meanWait;

    meanWait = 0;
    if (tally->served > 0) {
        meanWait = (double) tally->waitSum / tally->served;
    }
    printf("Simulation results given the following parameters:\n");
    ShowWhole("  SimulationTime:", SimulationTime, "");
    ShowReal("  ArrivalProbability:", ArrivalProbability, "");
    ShowWhole("  MinServiceTime:", MinServiceTime, "");
    ShowWhole("  MaxServiceTime:", MaxServiceTime, "");
    ShowWhole("  NumCashiers:", NumCashiers, "  (single line)");
    printf("\n");
    ShowWhole("Customers served:", tally->served, "");
    ShowReal("Average waiting time:", meanWait, "");
    ShowWhole("Longest waiting time:", tally->waitMax, "");
    ShowReal("Average line length:",
             (double) tally->lengthSum / SimulationTime, "");
}

/*
 * Functions: ShowWhole, ShowReal
 * Usage: ShowWhole(label, value, note);
 *        ShowReal(label, value, note);
 * -------------------------------------
 * Each displays one line of the report: the label in a column
 * of fixed width, then an integer or a real value, then a note
 * (which may be empty).
 */

static void ShowWhole(string label, int value, string note)
{
    printf("%-22s%4d%s\n", label, value, note);
}

static void ShowReal(string label, double value, string note)
{
    printf("%-22s%7.2f%s\n", label, value, note);
}
