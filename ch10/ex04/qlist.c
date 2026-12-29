/*
 * File: qlist.c
 * -------------
 * Chapter 10, exercise 4 (list version).
 *
 * Linked-list implementation of the queue.h interface, plus
 * the function ReverseQueue, written on the implementation
 * side: it redirects the links of the existing cells and
 * allocates nothing.
 *
 * The code was written for this repository and does not use
 * the head-and-tail layout of the book's list version.  The
 * cells form a circle: each one points to the element that
 * entered the queue after it, and the newest element points
 * back to the oldest.  The queue record then needs a single
 * pointer, to the newest cell, because the oldest one is only
 * one link away from it.  Both ends are reached in constant
 * time.
 *
 * If the symbol ClientSideReverse is defined when this file is
 * compiled, ReverseQueue is left out, so that the client-side
 * version in clientrev.c can be linked instead.
 */

#include <stdio.h>
#include "genlib.h"
#include "queue.h"

/*
 * Type: nodeT
 * -----------
 * One cell of the circle: the element and the pointer to the
 * cell of the element that arrived next (for the newest
 * element, the cell of the oldest one).
 */

typedef struct nodeT {
    struct nodeT *after;
    queueElementT item;
} nodeT;

/*
 * Type: queueCDT
 * --------------
 * newest  -- cell of the element enqueued last, or NULL when
 *            the queue is empty
 * length  -- number of cells in the circle
 */

struct queueCDT {
    nodeT *newest;
    int length;
};

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->length = 0;
    queue->newest = NULL;
    return (queue);
}

void FreeQueue(queueADT queue)
{
    while (queue->length > 0) {
        (void) Dequeue(queue);
    }
    FreeBlock(queue);
}

/*
 * Implementation notes: Enqueue
 * -----------------------------
 * The new cell is spliced into the circle between the newest
 * cell and the oldest one, and becomes the newest.  In an
 * empty queue it forms a circle by itself.
 */

void Enqueue(queueADT queue, queueElementT element)
{
    nodeT *node;

    node = New(nodeT *);
    node->item = element;
    if (queue->newest == NULL) {
        node->after = node;
    } else {
        node->after = queue->newest->after;
        queue->newest->after = node;
    }
    queue->newest = node;
    queue->length++;
}

/*
 * Implementation notes: Dequeue
 * -----------------------------
 * The oldest cell is the one after the newest.  It is taken
 * out of the circle by making the newest cell point past it;
 * if it was the only cell, the queue becomes empty instead.
 */

queueElementT Dequeue(queueADT queue)
{
    nodeT *oldest;
    queueElementT item;

    if (queue->length == 0) {
        Error("Dequeue called on an empty queue");
    }
    oldest = queue->newest->after;
    if (oldest == queue->newest) {
        queue->newest = NULL;
    } else {
        queue->newest->after = oldest->after;
    }
    item = oldest->item;
    FreeBlock(oldest);
    queue->length--;
    return (item);
}

bool QueueIsEmpty(queueADT queue)
{
    return (queue->length == 0);
}

bool QueueIsFull(queueADT queue)
{
    return (FALSE);
}

int QueueLength(queueADT queue)
{
    return (queue->length);
}

queueElementT GetQueueElement(queueADT queue, int index)
{
    nodeT *node;

    if (index < 0 || index >= queue->length) {
        Error("GetQueueElement: index out of range");
    }
    node = queue->newest->after;
    while (index-- > 0) {
        node = node->after;
    }
    return (node->item);
}

/*
 * Implementation notes: ReverseQueue (list version)
 * -------------------------------------------------
 * Reversing the queue means reversing the direction of the
 * circle: every cell must point to the cell that used to point
 * to it.  The function goes around once, starting from the
 * oldest cell, whose predecessor in the circle is the newest
 * one.  When it is back at the starting point, the cell that
 * was the oldest has become the newest (its link now leads to
 * the former newest cell, which is the new head of the queue),
 * so only the pointer in the queue record remains to be
 * changed.  Queues of fewer than two elements are left alone.
 */

#ifndef ClientSideReverse

void ReverseQueue(queueADT queue)
{
    nodeT *start, *node, *before, *following;

    if (queue->length < 2) return;
    start = queue->newest->after;
    before = queue->newest;
    node = start;
    do {
        following = node->after;
        node->after = before;
        before = node;
        node = following;
    } while (node != start);
    queue->newest = start;
}

#endif
