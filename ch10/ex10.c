/*
 * File: ex10.c
 * ------------
 * Chapter 10, exercise 10.
 *
 * Simulation of the mousetrap experiment (a model of a chain
 * reaction).  The floor of a box is covered with NTraps
 * mousetraps, each loaded with BallsPerTrap ping-pong balls.
 * One more ball is dropped into the box and falls on a trap,
 * which springs and throws its balls into the air; when those
 * land they may set off other traps, and so on.
 *
 * The model, as specified by the exercise:
 *
 * o A falling ball always lands on a trap chosen at random
 *   among all the traps.  A loaded trap releases its balls; a
 *   trap that has already sprung does nothing.
 *
 * o A ball that has landed stops and plays no further part.
 *
 * o Each ball thrown by a trap lands after a number of cycles
 *   chosen at random, independently for each ball, between
 *   MinFlightTime and MaxFlightTime.
 *
 * The balls in the air are kept in a queue ordered by landing
 * time, using PriorityEnqueue from exercise 5 with the landing
 * time as the priority.  The ball at the head of the queue is
 * therefore always the next one to land, and in each cycle the
 * program only has to remove the balls whose time has come.
 *
 * The first ball lands at time 0.  The simulation ends when no
 * ball is in the air; the program then reports the time of the
 * last landing and the percentage of traps that have sprung.
 * An integer on the command line is used as the random seed.
 */

#include <stdio.h>
#include <stdlib.h>
#include "genlib.h"
#include "random.h"
#include "queue.h"

/* Simulation parameters */

#define NTraps        100
#define BallsPerTrap  2
#define MinFlightTime 1
#define MaxFlightTime 4

/*
 * Type: ballT
 * -----------
 * A ball in the air is a pointer to a record holding the time
 * at which it will land.
 */

typedef struct {
    int landingTime;
} *ballT;

/*
 * Type: simDataT
 * --------------
 * sprung[i]  -- TRUE if trap i has been set off
 * inFlight   -- the balls in the air, in order of landing time
 * time       -- the current cycle
 * numSprung  -- number of traps set off so far
 * numLanded  -- number of balls that have come to rest
 * maxInAir   -- largest number of balls in the air at once
 */

typedef struct {
    bool sprung[NTraps];
    queueADT inFlight;
    int time;
    int numSprung;
    int numLanded;
    int maxInAir;
} simDataT;

/* Private function prototypes */

static void InitializeSimulation(simDataT *sdp);
static void RunSimulation(simDataT *sdp);
static void LandBall(simDataT *sdp);
static void LaunchBall(simDataT *sdp);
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
 * Loads all the traps and clears the counters.
 */

static void InitializeSimulation(simDataT *sdp)
{
    int i;

    for (i = 0; i < NTraps; i++) {
        sdp->sprung[i] = FALSE;
    }
    sdp->inFlight = NewQueue();
    sdp->time = 0;
    sdp->numSprung = 0;
    sdp->numLanded = 0;
    sdp->maxInAir = 0;
}

/*
 * Function: RunSimulation
 * Usage: RunSimulation(&simData);
 * -------------------------------
 * Drops the first ball at time 0 and then advances the time
 * one cycle at a step for as long as balls are in the air.  In
 * each cycle, the balls due to land are at the front of the
 * queue; balls launched during the cycle land in a later one,
 * because the flight time is at least one cycle.
 */

static void RunSimulation(simDataT *sdp)
{
    ballT ball;
    int inAir;

    LandBall(sdp);
    while (!QueueIsEmpty(sdp->inFlight)) {
        inAir = QueueLength(sdp->inFlight);
        if (inAir > sdp->maxInAir) sdp->maxInAir = inAir;
        sdp->time++;
        while (!QueueIsEmpty(sdp->inFlight)) {
            ball = GetQueueElement(sdp->inFlight, 0);
            if (ball->landingTime > sdp->time) break;
            FreeBlock(Dequeue(sdp->inFlight));
            LandBall(sdp);
        }
    }
    FreeQueue(sdp->inFlight);
}

/*
 * Function: LandBall
 * Usage: LandBall(&simData);
 * --------------------------
 * Simulates a ball landing at the current time on a random
 * trap.  If the trap is still loaded it springs and its balls
 * are launched.
 */

static void LandBall(simDataT *sdp)
{
    int trap, i;

    sdp->numLanded++;
    trap = RandomInteger(0, NTraps - 1);
    if (!sdp->sprung[trap]) {
        sdp->sprung[trap] = TRUE;
        sdp->numSprung++;
        for (i = 0; i < BallsPerTrap; i++) {
            LaunchBall(sdp);
        }
    }
}

/*
 * Function: LaunchBall
 * Usage: LaunchBall(&simData);
 * ----------------------------
 * Puts a new ball in the air.  Its landing time, which is the
 * current time plus a random flight time, is also its priority
 * in the queue.
 */

static void LaunchBall(simDataT *sdp)
{
    ballT ball;

    ball = New(ballT);
    ball->landingTime = sdp->time
                        + RandomInteger(MinFlightTime, MaxFlightTime);
    PriorityEnqueue(sdp->inFlight, ball, ball->landingTime);
}

/*
 * Function: ReportResults
 * Usage: ReportResults(&simData);
 * -------------------------------
 * Displays the results of the simulation.
 */

static void ReportResults(simDataT *sdp)
{
    printf("Mousetrap simulation: %d traps, %d balls per trap\n",
           (int) NTraps, (int) BallsPerTrap);
    printf("Time units elapsed:        %4d\n", sdp->time);
    printf("Traps sprung:              %4d  (%.1f%%)\n", sdp->numSprung,
           100.0 * sdp->numSprung / NTraps);
    printf("Balls that landed:         %4d\n", sdp->numLanded);
    printf("Most balls in the air:     %4d\n", sdp->maxInAir);
}
