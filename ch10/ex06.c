/*
 * File: ex06.c
 * ------------
 * Chapter 10, exercise 6.
 *
 * Checkout-line simulation with several independent waiting
 * lines, one for each cashier, as in a supermarket.  It
 * follows the model of the checkout simulation in the chapter
 * (discrete time, random arrivals, random service times) and
 * reports the same results, but the program itself was written
 * for this repository and is organised around checkout stands:
 * a stand is a waiting line together with the customer who is
 * at its cashier.
 *
 * In each unit of time, up to SimulationTime:
 *
 * 1. With probability ArrivalProbability a new customer
 *    arrives.  The customer joins the stand with the fewest
 *    people, counting the person who is being served; among
 *    equal stands the first one is chosen.  The time the
 *    customer will need at the cashier is a random integer
 *    between MinServiceTime and MaxServiceTime.
 *
 * 2. Every stand goes through one cycle: a free cashier calls
 *    the first customer of its own line; a busy one spends
 *    another time unit with its customer, who leaves when the
 *    service time is used up.
 *
 * At the end the program displays the parameters, the number
 * of customers served, the average time spent waiting in line,
 * the longest wait and the average line length (given both as
 * the total number of people waiting and per line).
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
 * Type: standT
 * ------------
 * A checkout stand: its number (1, 2, ...), the line of
 * customers waiting there and the customer at the cashier
 * (NULL if the cashier is free).
 */

typedef struct {
    int number;
    queueADT waiting;
    shopperT *atCashier;
} standT;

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
static standT *ShortestLine(standT stands[]);
static int PeopleAt(standT *stand);
static void WorkOneCycle(standT *stand, int now, tallyT *tally);
static void ReportResults(tallyT *tally);
static void ShowWhole(string label, int value, string note);
static void ShowReal(string label, double value, string note);

/* Main program */

int main(int argc, char *argv[])
{
    standT stands[NumCashiers], *chosen;
    tallyT tally = { 0, 0, 0, 0 };
    shopperT *shopper;
    int now, k, arrivals;

    if (argc > 1) {
        srand(atoi(argv[1]));
    } else {
        Randomize();
    }
    for (k = 0; k < NumCashiers; k++) {
        stands[k].number = k + 1;
        stands[k].waiting = NewQueue();
        stands[k].atCashier = NULL;
    }
    arrivals = 0;
    for (now = 0; now < SimulationTime; now++) {
        if (RandomChance(ArrivalProbability)) {
            shopper = NewShopper(++arrivals, now);
            chosen = ShortestLine(stands);
            Enqueue(chosen->waiting, shopper);
            if (logEvents) {
                printf("[%4d] #%d arrives, picks stand %d\n",
                       now, shopper->serial, chosen->number);
            }
        }
        for (k = 0; k < NumCashiers; k++) {
            WorkOneCycle(&stands[k], now, &tally);
            tally.lengthSum += QueueLength(stands[k].waiting);
        }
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
 * Function: ShortestLine
 * Usage: stand = ShortestLine(stands);
 * ------------------------------------
 * Returns a pointer to the stand with the fewest customers; if
 * several stands qualify, to the one with the lowest number.
 */

static standT *ShortestLine(standT stands[])
{
    standT *best;
    int k;

    best = &stands[0];
    for (k = 1; k < NumCashiers; k++) {
        if (PeopleAt(&stands[k]) < PeopleAt(best)) {
            best = &stands[k];
        }
    }
    return (best);
}

/*
 * Function: PeopleAt
 * Usage: n = PeopleAt(stand);
 * ---------------------------
 * Returns the number of customers an arriving person sees at a
 * checkout stand: those waiting plus the one being served.
 * Counting the customer at the cashier makes a stand with a
 * free cashier preferable to one that is busy but has nobody
 * waiting.
 */

static int PeopleAt(standT *stand)
{
    int n;

    n = QueueLength(stand->waiting);
    if (stand->atCashier != NULL) n++;
    return (n);
}

/*
 * Function: WorkOneCycle
 * Usage: WorkOneCycle(stand, now, &tally);
 * ----------------------------------------
 * Performs one time cycle for the cashier of a stand.  A busy
 * cashier either uses up one more unit of the customer's
 * service time or, when none is left, lets the customer go and
 * becomes free.  A free cashier calls the next customer of the
 * line, if any, and the time that customer has waited goes
 * into the tally.
 */

static void WorkOneCycle(standT *stand, int now, tallyT *tally)
{
    shopperT *shopper;
    int waited;

    shopper = stand->atCashier;
    if (shopper != NULL) {
        if (shopper->serviceLeft > 0) {
            shopper->serviceLeft--;
            return;
        }
        if (logEvents) {
            printf("[%4d] #%d is done at stand %d\n",
                   now, shopper->serial, stand->number);
        }
        FreeBlock(shopper);
        stand->atCashier = NULL;
    } else if (!QueueIsEmpty(stand->waiting)) {
        shopper = Dequeue(stand->waiting);
        stand->atCashier = shopper;
        waited = now - shopper->arrivedAt;
        tally->served++;
        tally->waitSum += waited;
        if (waited > tally->waitMax) tally->waitMax = waited;
        if (logEvents) {
            printf("[%4d] #%d is called by cashier %d\n",
                   now, shopper->serial, stand->number);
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
    double meanWait, meanLength;

    meanWait = 0;
    if (tally->served > 0) {
        meanWait = (double) tally->waitSum / tally->served;
    }
    meanLength = (double) tally->lengthSum / SimulationTime;
    printf("Simulation results given the following parameters:\n");
    ShowWhole("  SimulationTime:", SimulationTime, "");
    ShowReal("  ArrivalProbability:", ArrivalProbability, "");
    ShowWhole("  MinServiceTime:", MinServiceTime, "");
    ShowWhole("  MaxServiceTime:", MaxServiceTime, "");
    ShowWhole("  NumCashiers:", NumCashiers, "  (one line per cashier)");
    printf("\n");
    ShowWhole("Customers served:", tally->served, "");
    ShowReal("Average waiting time:", meanWait, "");
    ShowWhole("Longest waiting time:", tally->waitMax, "");
    ShowReal("Average line length:", meanLength, "  (all lines together)");
    ShowReal("", meanLength / NumCashiers, "  (per line)");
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
