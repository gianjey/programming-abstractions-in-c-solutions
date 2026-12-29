/*
 * File: qarray.c
 * --------------
 * Chapter 10, exercise 4 (array version).
 *
 * Fixed-size circular-array implementation of the queue.h
 * interface, plus the function ReverseQueue, written on the
 * implementation side: it exchanges elements inside the array
 * and allocates nothing.
 *
 * The code was written for this repository and does not use
 * the head/tail layout of the book's array version.  The two
 * ends of the queue are marked by cursors that run over twice
 * the size of the array (0 to 2 * MaxQueueSize - 1) before
 * they start again from 0.  A cursor designates the slot given
 * by its remainder modulo MaxQueueSize, and the extra "lap"
 * information makes the number of elements unambiguous:
 *
 *     putAt == takeAt                    the queue is empty
 *     putAt and takeAt one lap apart     the queue is full
 *
 * so the array needs no spare slot.
 *
 * If the symbol ClientSideReverse is defined when this file is
 * compiled, ReverseQueue is left out, so that the client-side
 * version in clientrev.c can be linked instead.
 */

#include <stdio.h>
#include "genlib.h"
#include "queue.h"

/*
 * Constants: MaxQueueSize, CursorRange
 * ------------------------------------
 * The capacity of the queue (also the size of the array) and
 * the number of different values a cursor takes.
 */

#define MaxQueueSize 100
#define CursorRange (2 * MaxQueueSize)

/*
 * Type: queueCDT
 * --------------
 * slots   -- the circular array
 * takeAt  -- cursor of the element that Dequeue returns next
 * putAt   -- cursor of the slot that Enqueue fills next
 */

struct queueCDT {
    queueElementT slots[MaxQueueSize];
    int takeAt;
    int putAt;
};

/* Private function prototypes */

static int Advance(int cursor);
static queueElementT *SlotAt(queueADT queue, int index);

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->takeAt = 0;
    queue->putAt = 0;
    return (queue);
}

void FreeQueue(queueADT queue)
{
    FreeBlock(queue);
}

void Enqueue(queueADT queue, queueElementT element)
{
    if (QueueLength(queue) == MaxQueueSize) {
        Error("Enqueue called on a full queue");
    }
    queue->slots[queue->putAt % MaxQueueSize] = element;
    queue->putAt = Advance(queue->putAt);
}

queueElementT Dequeue(queueADT queue)
{
    queueElementT *slot;

    if (queue->takeAt == queue->putAt) {
        Error("Dequeue called on an empty queue");
    }
    slot = SlotAt(queue, 0);
    queue->takeAt = Advance(queue->takeAt);
    return (*slot);
}

bool QueueIsEmpty(queueADT queue)
{
    return (queue->takeAt == queue->putAt);
}

bool QueueIsFull(queueADT queue)
{
    return (QueueLength(queue) == MaxQueueSize);
}

/*
 * Implementation notes: QueueLength
 * ---------------------------------
 * The length is the distance from takeAt forward to putAt.  If
 * putAt has already started again from 0 and takeAt has not,
 * the difference is negative and one full cursor range must be
 * added to it.
 */

int QueueLength(queueADT queue)
{
    int distance;

    distance = queue->putAt - queue->takeAt;
    if (distance < 0) distance += CursorRange;
    return (distance);
}

queueElementT GetQueueElement(queueADT queue, int index)
{
    if (index < 0 || index >= QueueLength(queue)) {
        Error("GetQueueElement: index out of range");
    }
    return (*SlotAt(queue, index));
}

/*
 * Implementation notes: ReverseQueue (array version)
 * --------------------------------------------------
 * The function exchanges the first element with the last, the
 * second with the next to last, and so on, stopping when the
 * two positions meet in the middle of the queue.  The
 * positions are counted from the head of the queue, and SlotAt
 * turns each of them into the address of the array slot, so
 * the wrap-around is handled in one place.  The cursors do not
 * change.
 */

#ifndef ClientSideReverse

void ReverseQueue(queueADT queue)
{
    queueElementT *front, *back, saved;
    int low, high;

    low = 0;
    high = QueueLength(queue) - 1;
    while (low < high) {
        front = SlotAt(queue, low++);
        back = SlotAt(queue, high--);
        saved = *front;
        *front = *back;
        *back = saved;
    }
}

#endif

/* Private functions */

/*
 * Function: Advance
 * Usage: cursor = Advance(cursor);
 * --------------------------------
 * Returns the cursor that follows the given one.
 */

static int Advance(int cursor)
{
    cursor++;
    return ((cursor == CursorRange) ? 0 : cursor);
}

/*
 * Function: SlotAt
 * Usage: slot = SlotAt(queue, index);
 * -----------------------------------
 * Returns the address of the array slot that holds the element
 * index positions behind the head of the queue.
 */

static queueElementT *SlotAt(queueADT queue, int index)
{
    return (&queue->slots[(queue->takeAt + index) % MaxQueueSize]);
}
