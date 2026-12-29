/*
 * File: testpq.c
 * --------------
 * Chapter 16, exercise 10.  Test program for an implementation of
 * the priority queue (queue.h).  It works with either the list
 * version (lib/queue.c) or the heap version (ex10/queue.c) and
 * checks the behavior that the interface promises:
 *
 *   1. elements leave the queue in order of priority, and elements
 *      of equal priority leave it in order of arrival, even when
 *      enqueue and dequeue operations are mixed;
 *   2. a queue used only through Enqueue is first-in/first-out;
 *   3. GetQueueElement and QueueLength agree with Dequeue.
 *
 * The expected answers come from a deliberately simple model: an
 * unsorted array that is searched for the best element each time.
 * The program also rebuilds the small heap used as an example in
 * the chapter and shows the order in which its keys come out.
 */

#include <stdio.h>
#include "genlib.h"
#include "random.h"
#include "queue.h"

/*
 * Constants
 * ---------
 * NOperations  -- Number of operations in the randomized test
 * MaxPriority  -- Priorities are chosen between 1 and this value
 * NFifo        -- Number of elements in the FIFO test
 */

#define NOperations 20000
#define MaxPriority 50
#define NFifo 1000

/*
 * Type: itemT
 * -----------
 * The elements stored in the queue during the tests.  The serial
 * number records the order of creation.
 */

typedef struct {
    int priority;
    int serial;
    bool inModel;
} itemT;

/* Private function prototypes */

static void ChapterExample(void);
static int RandomizedTest(void);
static int FifoTest(void);
static int GetElementTest(void);
static itemT *BestInModel(itemT *items, int n);

/* Main program */

int main(void)
{
    int errors;

    ChapterExample();
    errors = RandomizedTest();
    printf("Randomized test (%d operations): %d errors\n",
           NOperations, errors);
    errors = FifoTest();
    printf("FIFO test with Enqueue (%d elements): %d errors\n",
           NFifo, errors);
    errors = GetElementTest();
    printf("GetQueueElement test: %d errors\n", errors);
    return (0);
}

/*
 * Function: ChapterExample
 * ------------------------
 * Enters the keys of the partially ordered tree used as an example
 * in the chapter, adds the key 1521 of review question 30, and
 * displays the keys in the order in which Dequeue returns them.
 */

static void ChapterExample(void)
{
    static int keys[] = { 1604, 2193, 1861, 3169, 2708, 1521 };
    queueADT queue;
    int i;

    queue = NewQueue();
    for (i = 0; i < 6; i++) {
        PriorityEnqueue(queue, &keys[i], keys[i]);
    }
    printf("Keys in order of removal:");
    while (!QueueIsEmpty(queue)) {
        printf(" %d", *((int *) Dequeue(queue)));
    }
    printf("\n");
    FreeQueue(queue);
}

/*
 * Function: RandomizedTest
 * ------------------------
 * Performs a long sequence of operations chosen at random (three
 * enqueues for every two dequeues, on average) and then empties the
 * queue, comparing every dequeued element with the one the model
 * predicts.  Returns the number of disagreements.
 */

static int RandomizedTest(void)
{
    queueADT queue;
    itemT *items, *ip;
    int i, nItems, inQueue, errors;

    queue = NewQueue();
    items = NewArray(NOperations, itemT);
    nItems = inQueue = errors = 0;
    for (i = 0; i < NOperations || inQueue > 0; i++) {
        if (i < NOperations && (inQueue == 0 || RandomChance(0.6))) {
            ip = &items[nItems];
            ip->priority = RandomInteger(1, MaxPriority);
            ip->serial = nItems++;
            ip->inModel = TRUE;
            PriorityEnqueue(queue, ip, ip->priority);
            inQueue++;
        } else {
            ip = BestInModel(items, nItems);
            ip->inModel = FALSE;
            if (Dequeue(queue) != ip) errors++;
            inQueue--;
        }
        if (QueueLength(queue) != inQueue) errors++;
        if (QueueIsEmpty(queue) != (inQueue == 0)) errors++;
    }
    FreeQueue(queue);
    FreeBlock(items);
    return (errors);
}

/*
 * Function: BestInModel
 * ---------------------
 * Returns the item that must be dequeued next: among the items
 * still in the model, the one with the smallest priority number
 * and, among those, the oldest.
 */

static itemT *BestInModel(itemT *items, int n)
{
    itemT *best;
    int i;

    best = NULL;
    for (i = 0; i < n; i++) {
        if (items[i].inModel
            && (best == NULL || items[i].priority < best->priority)) {
            best = &items[i];
        }
    }
    return (best);
}

/*
 * Function: FifoTest
 * ------------------
 * Checks that elements entered with Enqueue come out in the order
 * in which they went in, and that an element entered with
 * PriorityEnqueue comes out ahead of all of them.
 */

static int FifoTest(void)
{
    static int values[NFifo + 1];
    queueADT queue;
    int i, errors;

    queue = NewQueue();
    errors = 0;
    for (i = 0; i < NFifo; i++) {
        values[i] = i;
        Enqueue(queue, &values[i]);
    }
    values[NFifo] = -1;
    PriorityEnqueue(queue, &values[NFifo], 7);
    if (*((int *) Dequeue(queue)) != -1) errors++;
    for (i = 0; i < NFifo; i++) {
        if (*((int *) Dequeue(queue)) != i) errors++;
    }
    if (!QueueIsEmpty(queue)) errors++;
    FreeQueue(queue);
    return (errors);
}

/*
 * Function: GetElementTest
 * ------------------------
 * Fills a queue with random priorities, records what
 * GetQueueElement reports for every position, and checks that
 * Dequeue then returns the elements in exactly that order.
 */

static int GetElementTest(void)
{
    static itemT items[200];
    itemT *expected[200];
    queueADT queue;
    int i, errors;

    queue = NewQueue();
    errors = 0;
    for (i = 0; i < 200; i++) {
        items[i].priority = RandomInteger(1, 20);
        PriorityEnqueue(queue, &items[i], items[i].priority);
    }
    for (i = 0; i < 200; i++) {
        expected[i] = GetQueueElement(queue, i);
    }
    if (QueueLength(queue) != 200) errors++;
    for (i = 0; i < 200; i++) {
        if (Dequeue(queue) != expected[i]) errors++;
        if (i > 0 && expected[i - 1]->priority > expected[i]->priority) {
            errors++;
        }
    }
    FreeQueue(queue);
    return (errors);
}
