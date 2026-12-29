/*
 * File: testrev.c
 * ---------------
 * Chapter 10, exercise 4.
 *
 * Test program for ReverseQueue.  It uses only the queue.h
 * interface, so the same program tests the array version, the
 * list version and the client-side version, depending on the
 * files it is linked with.  Each test builds a queue, reverses
 * it and checks the result; after the reversal it also adds
 * and removes elements to make sure that the head and the tail
 * of the queue are still consistent.
 */

#include <stdio.h>
#include "genlib.h"
#include "queue.h"

#define MaxTest 100

/* Private function prototypes */

static void DisplayQueue(string title, queueADT queue);
static int TestLength(int n, int offset);

/* Main program */

int main(void)
{
    queueADT queue;
    int n, offset, errors;

    queue = NewQueue();
    Enqueue(queue, "A");
    Enqueue(queue, "B");
    Enqueue(queue, "C");
    Enqueue(queue, "D");
    Enqueue(queue, "E");
    DisplayQueue("Original:", queue);
    ReverseQueue(queue);
    DisplayQueue("Reversed:", queue);
    printf("Dequeue: %s\n", (string) Dequeue(queue));
    Enqueue(queue, "F");
    DisplayQueue("After Dequeue and Enqueue F:", queue);
    ReverseQueue(queue);
    DisplayQueue("Reversed again:", queue);
    FreeQueue(queue);

    errors = 0;
    for (n = 0; n <= MaxTest; n++) {
        for (offset = 0; offset <= MaxTest; offset += 7) {
            errors += TestLength(n, offset);
        }
    }
    printf("Lengths 0 to %d at different array positions: %d errors\n",
           MaxTest, errors);
    return (errors != 0);
}

/*
 * Function: DisplayQueue
 * Usage: DisplayQueue(title, queue);
 * ----------------------------------
 * Lists a queue of strings from head to tail.
 */

static void DisplayQueue(string title, queueADT queue)
{
    int i;

    printf("%s", title);
    for (i = 0; i < QueueLength(queue); i++) {
        printf(" %s", (string) GetQueueElement(queue, i));
    }
    printf("\n");
}

/*
 * Function: TestLength
 * Usage: errors += TestLength(n, offset);
 * ---------------------------------------
 * Reverses a queue of n elements and returns the number of
 * errors found.  Before the queue is built, offset elements
 * are enqueued and dequeued, so that in the array version the
 * queue starts at different positions and wraps around the end
 * of the array.  After the reversal one more element is added:
 * it must come out last.
 */

static int TestLength(int n, int offset)
{
    static int values[MaxTest + 1];
    queueADT queue;
    int i, errors;

    queue = NewQueue();
    for (i = 0; i < offset; i++) {
        Enqueue(queue, &values[0]);
        (void) Dequeue(queue);
    }
    for (i = 0; i < n; i++) {
        Enqueue(queue, &values[i]);
    }
    ReverseQueue(queue);
    errors = (QueueLength(queue) != n);
    for (i = 0; i < n && !errors; i++) {
        if (GetQueueElement(queue, i) != &values[n - 1 - i]) errors++;
    }
    if (n < MaxTest) {
        Enqueue(queue, &values[n]);
        for (i = n - 1; i >= 0; i--) {
            if (Dequeue(queue) != &values[i]) errors++;
        }
        if (Dequeue(queue) != &values[n]) errors++;
        if (!QueueIsEmpty(queue)) errors++;
    }
    FreeQueue(queue);
    return (errors);
}
