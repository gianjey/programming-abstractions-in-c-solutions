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
 * Type: strategyT
 * ---------------
 * The two queueing strategies being compared.
 */

typedef enum { FirstComeFirstServed, ShortestJobFirst } strategyT;

/*
 * Type: jobT
 * ----------
 * A print request: when it was issued and how much printing
 * time it still needs.
 */

typedef struct {
    int arrivalTime;
    int printTime;
} *jobT;

/*
 * Type: simDataT
 * --------------
 * The data of one run of the simulation.
 */

typedef struct {
    strategyT strategy;
    queueADT queue;
    jobT activeJob;
    int time;
    int numJobs;
    int numPrinted;
    long totalWaitTime;
    int maxWaitTime;
    long totalQueueLength;
} simDataT;

/* Private function prototypes */

static void RunSimulation(simDataT *sdp, strategyT strategy, int seed);
static void EnqueueJob(simDataT *sdp);
static void ProcessQueue(simDataT *sdp);
static void ReportResults(string title, simDataT *sdp);
static double AverageWait(simDataT *sdp);

/* Main program */

int main(int argc, char *argv[])
{
    simDataT fcfs, sjf;
    int seed;

    seed = (argc > 1) ? atoi(argv[1]) : (int) time(NULL);
    RunSimulation(&fcfs, FirstComeFirstServed, seed);
    RunSimulation(&sjf, ShortestJobFirst, seed);
    printf("Printer queue simulation with the following parameters:\n");
    printf("  SimulationTime:     %4d\n", (int) SimulationTime);
    printf("  ArrivalProbability: %7.2f\n", (double) ArrivalProbability);
    printf("  MinPrintTime:       %4d\n", (int) MinPrintTime);
    printf("  MaxPrintTime:       %4d\n", (int) MaxPrintTime);
    printf("\n");
    ReportResults("First come, first served", &fcfs);
    ReportResults("Shortest job first", &sjf);
    if (AverageWait(&sjf) < AverageWait(&fcfs)) {
        printf("Shortest job first gives the lower average wait.\n");
    } else if (AverageWait(&sjf) > AverageWait(&fcfs)) {
        printf("First come, first served gives the lower average wait.\n");
    } else {
        printf("The two strategies give the same average wait.\n");
    }
    return (0);
}

/*
 * Function: RunSimulation
 * Usage: RunSimulation(&simData, strategy, seed);
 * -----------------------------------------------
 * Runs a complete simulation with the given strategy and seed,
 * leaving the results in the data block.  After SimulationTime
 * no new requests are issued and the loop continues until the
 * queue has been emptied.
 */

static void RunSimulation(simDataT *sdp, strategyT strategy, int seed)
{
    srand(seed);
    sdp->strategy = strategy;
    sdp->queue = NewQueue();
    sdp->activeJob = NULL;
    sdp->numJobs = 0;
    sdp->numPrinted = 0;
    sdp->totalWaitTime = 0;
    sdp->maxWaitTime = 0;
    sdp->totalQueueLength = 0;
    for (sdp->time = 0;
         sdp->time < SimulationTime || !QueueIsEmpty(sdp->queue);
         sdp->time++) {
        if (sdp->time < SimulationTime
            && RandomChance(ArrivalProbability)) {
            EnqueueJob(sdp);
        }
        ProcessQueue(sdp);
        sdp->totalQueueLength += QueueLength(sdp->queue);
    }
    if (sdp->activeJob != NULL) FreeBlock(sdp->activeJob);
    FreeQueue(sdp->queue);
}

/*
 * Function: EnqueueJob
 * Usage: EnqueueJob(&simData);
 * ----------------------------
 * Creates a new print request and adds it to the queue in the
 * way the strategy requires.  Under shortest-job-first the
 * priority is the printing time: a smaller number comes out
 * first, and equal jobs keep their order of arrival.
 */

static void EnqueueJob(simDataT *sdp)
{
    jobT job;

    sdp->numJobs++;
    job = New(jobT);
    job->arrivalTime = sdp->time;
    job->printTime = RandomInteger(MinPrintTime, MaxPrintTime);
    if (sdp->strategy == ShortestJobFirst) {
        PriorityEnqueue(sdp->queue, job, job->printTime);
    } else {
        Enqueue(sdp->queue, job);
    }
}

/*
 * Function: ProcessQueue
 * Usage: ProcessQueue(&simData);
 * ------------------------------
 * Performs one time cycle for the printer.  An idle printer
 * starts the job at the head of the queue and the time that
 * job has waited is recorded.  A busy printer uses up one unit
 * of the job's printing time or, when none is left, finishes
 * the job and becomes idle.
 */

static void ProcessQueue(simDataT *sdp)
{
    jobT job;
    int wait;

    job = sdp->activeJob;
    if (job == NULL) {
        if (!QueueIsEmpty(sdp->queue)) {
            job = Dequeue(sdp->queue);
            sdp->activeJob = job;
            sdp->numPrinted++;
            wait = sdp->time - job->arrivalTime;
            sdp->totalWaitTime += wait;
            if (wait > sdp->maxWaitTime) sdp->maxWaitTime = wait;
        }
    } else if (job->printTime == 0) {
        FreeBlock(job);
        sdp->activeJob = NULL;
    } else {
        job->printTime--;
    }
}

/*
 * Function: ReportResults
 * Usage: ReportResults(title, &simData);
 * --------------------------------------
 * Displays the results of one run.
 */

static void ReportResults(string title, simDataT *sdp)
{
    printf("%s\n", title);
    printf("  Requests issued:      %4d\n", sdp->numJobs);
    printf("  Requests printed:     %4d\n", sdp->numPrinted);
    printf("  Average waiting time: %7.2f\n", AverageWait(sdp));
    printf("  Longest waiting time: %4d\n", sdp->maxWaitTime);
    printf("  Average queue length: %7.2f\n",
           (double) sdp->totalQueueLength / sdp->time);
    printf("\n");
}

/*
 * Function: AverageWait
 * Usage: wait = AverageWait(&simData);
 * ------------------------------------
 * Returns the average time a request spent in the queue.
 */

static double AverageWait(simDataT *sdp)
{
    if (sdp->numPrinted == 0) return (0);
    return ((double) sdp->totalWaitTime / sdp->numPrinted);
}
