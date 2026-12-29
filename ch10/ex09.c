/*
 * File: ex09.c
 * ------------
 * Chapter 10, exercise 9.
 *
 * Simulation of a printer queue, run twice on the same pattern
 * of print requests in order to compare two ways of ordering
 * the queue:
 *
 *   - first come, first served: requests are added with
 *     Enqueue, as in a traditional queue;
 *   - shortest job first: requests are added with
 *     PriorityEnqueue (exercise 5), using the printing time of
 *     the job as its priority, so that the shortest pending
 *     job is always at the head of the queue.
 *
 * In each unit of time:
 *
 * 1. With probability ArrivalProbability a new print request
 *    is issued.  Its printing time is a random integer between
 *    MinPrintTime and MaxPrintTime.
 *
 * 2. If the printer is idle it takes the request at the head
 *    of the queue; otherwise it spends the time unit on the
 *    current job, which leaves the printer when its printing
 *    time is used up.
 *
 * Requests are issued during the first SimulationTime units.
 * The simulation then continues until the queue is empty, so
 * that both strategies print exactly the same jobs; stopping
 * at SimulationTime would leave the long jobs unprinted (and
 * uncounted) under shortest-job-first and bias the comparison.
 *
 * Both runs start the random numbers from the same seed, and
 * the only random events are the arrivals, so the two runs see
 * identical requests.  An integer on the command line is used
 * as the seed; otherwise the seed comes from the clock.
 * The answer to the question of the exercise is in ex09.md.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "genlib.h"
#include "random.h"
#include "queue.h"

/* Simulation parameters */

#define SimulationTime     2000
#define ArrivalProbability 0.10
#define MinPrintTime       1
#define MaxPrintTime       15

/*
 * Constants: ParameterColumn, ResultColumn
 * ----------------------------------------
 * The widths of the label columns in the two parts of the
 * report.
 */

#define ParameterColumn 20
#define ResultColumn    22

/*
 * Type: strategyT
 * ---------------
 * The two queueing strategies being compared.
 */

typedef enum { FirstComeFirstServed, ShortestJobFirst } strategyT;

/*
 * Type: requestT
 * --------------
 * A print request: when it was issued and how many time units
 * of printing it still needs.
 */

typedef struct {
    int issuedAt;
    int printLeft;
} requestT;

/*
 * Type: outcomeT
 * --------------
 * The results of one run of the simulation.
 */

typedef struct {
    int issued;          /* requests created                      */
    int printed;         /* requests that reached the printer     */
    long waitSum;        /* sum of their waiting times            */
    int waitMax;         /* longest waiting time                  */
    long lengthSum;      /* sum of the queue lengths, every cycle */
    int cycles;          /* duration of the run in time units     */
} outcomeT;

/* Private function prototypes */

static outcomeT Simulate(strategyT strategy, int seed);
static void Submit(queueADT pending, strategyT strategy, int now);
static requestT *Advance(requestT *printing, queueADT pending,
                         int now, outcomeT *outcome);
static double AverageWait(outcomeT *outcome);
static void ShowOutcome(string title, outcomeT *outcome);
static void ShowWhole(int column, string label, int value);
static void ShowReal(int column, string label, double value);

/* Main program */

int main(int argc, char *argv[])
{
    outcomeT inOrder, shortestFirst;
    double difference;
    int seed;

    seed = (argc > 1) ? atoi(argv[1]) : (int) time(NULL);
    inOrder = Simulate(FirstComeFirstServed, seed);
    shortestFirst = Simulate(ShortestJobFirst, seed);
    printf("Printer queue simulation with the following parameters:\n");
    ShowWhole(ParameterColumn, "SimulationTime:", SimulationTime);
    ShowReal(ParameterColumn, "ArrivalProbability:", ArrivalProbability);
    ShowWhole(ParameterColumn, "MinPrintTime:", MinPrintTime);
    ShowWhole(ParameterColumn, "MaxPrintTime:", MaxPrintTime);
    printf("\n");
    ShowOutcome("First come, first served", &inOrder);
    ShowOutcome("Shortest job first", &shortestFirst);
    difference = AverageWait(&shortestFirst) - AverageWait(&inOrder);
    if (difference < 0) {
        printf("Shortest job first gives the lower average wait.\n");
    } else if (difference > 0) {
        printf("First come, first served gives the lower average wait.\n");
    } else {
        printf("The two strategies give the same average wait.\n");
    }
    return (0);
}

/*
 * Function: Simulate
 * Usage: outcome = Simulate(strategy, seed);
 * ------------------------------------------
 * Runs a complete simulation with the given strategy, starting
 * the random numbers from seed, and returns its results.  In
 * each time unit a request may be issued, then the printer
 * goes through one cycle, then the length of the queue is
 * sampled.  After SimulationTime no new requests are issued
 * and the run continues until the queue has been emptied.
 */

static outcomeT Simulate(strategyT strategy, int seed)
{
    outcomeT outcome = { 0, 0, 0, 0, 0, 0 };
    queueADT pending;
    requestT *printing;
    int now;

    srand(seed);
    pending = NewQueue();
    printing = NULL;
    now = 0;
    while (now < SimulationTime || !QueueIsEmpty(pending)) {
        if (now < SimulationTime && RandomChance(ArrivalProbability)) {
            Submit(pending, strategy, now);
            outcome.issued++;
        }
        printing = Advance(printing, pending, now, &outcome);
        outcome.lengthSum += QueueLength(pending);
        now++;
    }
    outcome.cycles = now;
    if (printing != NULL) FreeBlock(printing);
    FreeQueue(pending);
    return (outcome);
}

/*
 * Function: Submit
 * Usage: Submit(pending, strategy, now);
 * --------------------------------------
 * Creates a print request issued at time now, with a random
 * printing time, and adds it to the queue in the way the
 * strategy requires.  Under shortest-job-first the priority is
 * the printing time: a smaller number comes out first, and
 * equal jobs keep their order of arrival.
 */

static void Submit(queueADT pending, strategyT strategy, int now)
{
    requestT *request;

    request = New(requestT *);
    request->issuedAt = now;
    request->printLeft = RandomInteger(MinPrintTime, MaxPrintTime);
    switch (strategy) {
      case ShortestJobFirst:
        PriorityEnqueue(pending, request, request->printLeft);
        break;
      case FirstComeFirstServed:
        Enqueue(pending, request);
        break;
    }
}

/*
 * Function: Advance
 * Usage: printing = Advance(printing, pending, now, &outcome);
 * ------------------------------------------------------------
 * Performs one time cycle for the printer and returns the
 * request it is working on afterwards (NULL if it is idle).
 * A busy printer uses up one unit of the request's printing
 * time or, when none is left, finishes the request and becomes
 * idle.  An idle printer starts the request at the head of the
 * queue, and the time that request has waited is recorded.
 */

static requestT *Advance(requestT *printing, queueADT pending,
                         int now, outcomeT *outcome)
{
    int waited;

    if (printing != NULL) {
        if (printing->printLeft > 0) {
            printing->printLeft--;
            return (printing);
        }
        FreeBlock(printing);
        return (NULL);
    }
    if (QueueIsEmpty(pending)) return (NULL);
    printing = Dequeue(pending);
    waited = now - printing->issuedAt;
    outcome->printed++;
    outcome->waitSum += waited;
    if (waited > outcome->waitMax) outcome->waitMax = waited;
    return (printing);
}

/*
 * Function: AverageWait
 * Usage: wait = AverageWait(&outcome);
 * ------------------------------------
 * Returns the average time a request spent in the queue.
 */

static double AverageWait(outcomeT *outcome)
{
    if (outcome->printed == 0) return (0);
    return ((double) outcome->waitSum / outcome->printed);
}

/*
 * Function: ShowOutcome
 * Usage: ShowOutcome(title, &outcome);
 * ------------------------------------
 * Displays the results of one run under the given title.
 */

static void ShowOutcome(string title, outcomeT *outcome)
{
    printf("%s\n", title);
    ShowWhole(ResultColumn, "Requests issued:", outcome->issued);
    ShowWhole(ResultColumn, "Requests printed:", outcome->printed);
    ShowReal(ResultColumn, "Average waiting time:", AverageWait(outcome));
    ShowWhole(ResultColumn, "Longest waiting time:", outcome->waitMax);
    ShowReal(ResultColumn, "Average queue length:",
             (double) outcome->lengthSum / outcome->cycles);
    printf("\n");
}

/*
 * Functions: ShowWhole, ShowReal
 * Usage: ShowWhole(column, label, value);
 *        ShowReal(column, label, value);
 * ---------------------------------------
 * Each displays one indented line consisting of a label, in a
 * column of the given width, and an integer or a real value.
 */

static void ShowWhole(int column, string label, int value)
{
    printf("  %-*s%4d\n", column, label, value);
}

static void ShowReal(int column, string label, double value)
{
    printf("  %-*s%7.2f\n", column, label, value);
}
