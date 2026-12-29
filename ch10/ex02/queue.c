/*
 * File: queue.c
 * -------------
 * Chapter 10, exercise 2.
 *
 * Array-based implementation of the queue.h interface without
 * a fixed limit on the number of elements.  The elements live
 * in a dynamically allocated circular array that is replaced
 * by one twice as large when an Enqueue finds it full.
 *
 * Representation (written for this repository; it is not the
 * head/tail layout of the book's fixed-size version):
 *
 * o The size of the array is always a power of two.
 *
 * o Instead of two array indices, the queue keeps two counters
 *   that only ever grow: the number of elements added since
 *   the queue was created and the number removed.  Their
 *   difference is the length of the queue, so an empty queue
 *   and a full one cannot be confused and every slot of the
 *   array can be used.
 *
 * o The element with serial number n (the n-th one ever added,
 *   counting from 0) is stored in slot n mod size.  Because
 *   the size is a power of two, the remainder is obtained by
 *   masking the low-order bits.  The counters are unsigned, so
 *   they stay correct even if they wrap around, since the
 *   range of an unsigned long is itself a power of two.
 */

#include <stdio.h>
#include "genlib.h"
#include "queue.h"

/*
 * Constant: InitialCapacity
 * -------------------------
 * The number of slots allocated by NewQueue.  It must be a
 * power of two.
 */

#define InitialCapacity 16

/*
 * Type: queueCDT
 * --------------
 * slots    -- dynamic array of (mask + 1) elements
 * mask     -- array size minus one (all low-order bits set)
 * added    -- how many elements have ever been enqueued
 * removed  -- how many elements have ever been dequeued
 */

struct queueCDT {
    queueElementT *slots;
    unsigned long mask;
    unsigned long added;
    unsigned long removed;
};

/* Private function prototypes */

static void DoubleCapacity(queueADT queue);

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->slots = NewArray(InitialCapacity, queueElementT);
    queue->mask = InitialCapacity - 1;
    queue->added = 0;
    queue->removed = 0;
    return (queue);
}

void FreeQueue(queueADT queue)
{
    FreeBlock(queue->slots);
    FreeBlock(queue);
}

void Enqueue(queueADT queue, queueElementT element)
{
    if (queue->added - queue->removed > queue->mask) {
        DoubleCapacity(queue);
    }
    queue->slots[queue->added & queue->mask] = element;
    queue->added++;
}

queueElementT Dequeue(queueADT queue)
{
    unsigned long serial;

    if (queue->added == queue->removed) {
        Error("Dequeue called on an empty queue");
    }
    serial = queue->removed++;
    return (queue->slots[serial & queue->mask]);
}

bool QueueIsEmpty(queueADT queue)
{
    return (queue->added == queue->removed);
}

/*
 * Implementation notes: QueueIsFull
 * ---------------------------------
 * The queue expands on demand, so it is never full.
 */

bool QueueIsFull(queueADT queue)
{
    return (FALSE);
}

int QueueLength(queueADT queue)
{
    return ((int) (queue->added - queue->removed));
}

queueElementT GetQueueElement(queueADT queue, int index)
{
    if (index < 0 || index >= QueueLength(queue)) {
        Error("GetQueueElement: index out of range");
    }
    return (queue->slots[(queue->removed + index) & queue->mask]);
}

/* Private functions */

/*
 * Function: DoubleCapacity
 * Usage: DoubleCapacity(queue);
 * -----------------------------
 * Replaces the array by one twice as large.  The slot of an
 * element depends on the size of the array, so every element
 * is stored again in the slot that its serial number selects
 * under the new mask; the counters themselves do not change.
 */

static void DoubleCapacity(queueADT queue)
{
    queueElementT *bigger;
    unsigned long wider, serial;

    wider = queue->mask * 2 + 1;
    bigger = NewArray(wider + 1, queueElementT);
    for (serial = queue->removed; serial != queue->added; serial++) {
        bigger[serial & wider] = queue->slots[serial & queue->mask];
    }
    FreeBlock(queue->slots);
    queue->slots = bigger;
    queue->mask = wider;
}
