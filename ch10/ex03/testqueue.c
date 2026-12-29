/*
 * File: testqueue.c
 * -----------------
 * Chapter 10, exercise 3.
 *
 * Test program for the queue implementation of this exercise.
 * It uses only the queue.h interface, so it works with any
 * implementation.  It runs a short visible test with strings,
 * measures how many elements the queue accepts before
 * QueueIsFull becomes TRUE (stopping at ProbeLimit for an
 * unbounded queue), and then applies a long random sequence of
 * operations, comparing the queue at every step with a
 * reference array.
 */

#include <stdio.h>
#include "genlib.h"
#include "random.h"
#include "queue.h"

#define ProbeLimit 100000
#define NOperations 200000

/* Private function prototypes */

static void DisplayQueue(queueADT queue);
static void CapacityTest(void);
static void RandomTest(void);

/* Main program */

int main(void)
{
    queueADT queue;

    queue = NewQueue();
    printf("Empty: %s, length %d\n",
           QueueIsEmpty(queue) ? "yes" : "no", QueueLength(queue));
    Enqueue(queue, "A");
    Enqueue(queue, "B");
    Enqueue(queue, "C");
    DisplayQueue(queue);
    printf("Dequeue: %s\n", (string) Dequeue(queue));
    printf("Dequeue: %s\n", (string) Dequeue(queue));
    Enqueue(queue, "D");
    Enqueue(queue, "E");
    printf("Dequeue: %s\n", (string) Dequeue(queue));
    Enqueue(queue, "F");
    DisplayQueue(queue);
    FreeQueue(queue);
    CapacityTest();
    RandomTest();
    return (0);
}

/*
 * Function: DisplayQueue
 * Usage: DisplayQueue(queue);
 * ---------------------------
 * Lists a queue of strings from head to tail.
 */

static void DisplayQueue(queueADT queue)
{
    int i;

    printf("Queue (length %d):", QueueLength(queue));
    for (i = 0; i < QueueLength(queue); i++) {
        printf(" %s", (string) GetQueueElement(queue, i));
    }
    printf("\n");
}

/*
 * Function: CapacityTest
 * Usage: CapacityTest();
 * ----------------------
 * Moves the head away from the start of the array, fills the
 * queue until it reports that it is full and prints how many
 * elements it took; then checks that they come out in order.
 */

static void CapacityTest(void)
{
    static int values[ProbeLimit];
    queueADT queue;
    int i, n, errors;

    queue = NewQueue();
    for (i = 0; i < 7; i++) {
        Enqueue(queue, &values[0]);
    }
    for (i = 0; i < 7; i++) {
        (void) Dequeue(queue);
    }
    n = 0;
    while (n < ProbeLimit && !QueueIsFull(queue)) {
        values[n] = n;
        Enqueue(queue, &values[n]);
        n++;
    }
    if (QueueIsFull(queue)) {
        printf("Queue is full after %d elements\n", n);
    } else {
        printf("Queue is not full after %d elements\n", n);
    }
    errors = (QueueLength(queue) != n);
    for (i = 0; i < n; i++) {
        if (*(int *) Dequeue(queue) != i) errors++;
    }
    if (!QueueIsEmpty(queue)) errors++;
    printf("Capacity test: %d errors\n", errors);
    FreeQueue(queue);
}

/*
 * Function: RandomTest
 * Usage: RandomTest();
 * --------------------
 * Applies NOperations random Enqueue and Dequeue operations to
 * a queue and to a reference array (which is simply never
 * reused, so it needs no wraparound logic of its own).  The
 * probability of an Enqueue changes periodically so that the
 * queue both grows and empties.
 */

static void RandomTest(void)
{
    static int reference[NOperations];
    queueADT queue;
    int i, first, next, errors, maxLength, index;
    double enqueueChance;

    Randomize();
    queue = NewQueue();
    first = next = errors = maxLength = 0;
    enqueueChance = 0.6;
    for (i = 0; i < NOperations; i++) {
        if (i % 2000 == 0) enqueueChance = RandomReal(0.2, 0.8);
        if (!QueueIsFull(queue)
            && (first == next || RandomChance(enqueueChance))) {
            reference[next] = i;
            Enqueue(queue, &reference[next]);
            next++;
        } else {
            if (Dequeue(queue) != &reference[first]) errors++;
            first++;
        }
        if (QueueLength(queue) != next - first) errors++;
        if (QueueIsEmpty(queue) != (first == next)) errors++;
        if (next - first > maxLength) maxLength = next - first;
        if (first < next) {
            index = RandomInteger(0, next - first - 1);
            if (GetQueueElement(queue, index) != &reference[first + index]) {
                errors++;
            }
        }
    }
    FreeQueue(queue);
    printf("Random test: %d operations, longest queue %d, %d errors\n",
           NOperations, maxLength, errors);
}
