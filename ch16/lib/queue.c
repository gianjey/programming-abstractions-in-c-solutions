/*
 * File: queue.c
 * -------------
 * Implementation of the queue.h interface, including the priority
 * queue extension, written for this repository.  The elements are
 * kept on a linked list in the order in which they will leave the
 * queue.  The list is a ring of doubly linked cells closed by a
 * sentinel cell that is part of the queue header: the cell after
 * the sentinel is the head of the queue, the cell before it is the
 * last element, and in an empty queue the sentinel points to itself.
 * With this arrangement no insertion or removal has a special case.
 *
 * PriorityEnqueue looks for the insertion point from the end of the
 * queue toward the head.  An element whose priority number is not
 * smaller than any other (the usual case with Enqueue, and with the
 * growing distances of Dijkstra's algorithm) is placed at once; in
 * general the operation takes O(N) time.  Dequeue takes constant
 * time.
 */

#include <stdio.h>
#include <limits.h>
#include "genlib.h"
#include "queue.h"

/*
 * Constant: EnqueuePriority
 * -------------------------
 * The priority number of the elements entered with Enqueue: the
 * largest one, so that they leave after all the others.
 */

#define EnqueuePriority INT_MAX

/*
 * Type: ringCellT
 * ---------------
 * A cell of the ring.  The fields item and rank are not used in the
 * sentinel.
 */

typedef struct ringCellT {
    struct ringCellT *before, *after;
    queueElementT item;
    int rank;
} ringCellT;

struct queueCDT {
    ringCellT sentinel;
    int size;
};

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->sentinel.before = queue->sentinel.after = &queue->sentinel;
    queue->size = 0;
    return (queue);
}

void FreeQueue(queueADT queue)
{
    while (queue->size > 0) {
        (void) Dequeue(queue);
    }
    FreeBlock(queue);
}

void Enqueue(queueADT queue, queueElementT element)
{
    PriorityEnqueue(queue, element, EnqueuePriority);
}

/*
 * Implementation notes: PriorityEnqueue
 * -------------------------------------
 * The new element must leave the queue after every element whose
 * priority number is smaller than or equal to its own; putting it
 * behind the equal ones keeps them in order of arrival.  The loop
 * therefore moves back from the end over the cells with a larger
 * number and links the new cell after the one where it stops, which
 * is the sentinel if the new element becomes the head.
 */

void PriorityEnqueue(queueADT queue, queueElementT element, int priority)
{
    ringCellT *cell, *place;

    place = queue->sentinel.before;
    while (place != &queue->sentinel && place->rank > priority) {
        place = place->before;
    }
    cell = New(ringCellT *);
    cell->item = element;
    cell->rank = priority;
    cell->before = place;
    cell->after = place->after;
    place->after->before = cell;
    place->after = cell;
    queue->size++;
}

queueElementT Dequeue(queueADT queue)
{
    ringCellT *first;
    queueElementT item;

    if (queue->size == 0) Error("Dequeue: the queue has no elements");
    first = queue->sentinel.after;
    item = first->item;
    queue->sentinel.after = first->after;
    first->after->before = &queue->sentinel;
    FreeBlock(first);
    queue->size--;
    return (item);
}

bool QueueIsEmpty(queueADT queue)
{
    return (queue->size == 0);
}

bool QueueIsFull(queueADT queue)
{
    return (FALSE);
}

int QueueLength(queueADT queue)
{
    return (queue->size);
}

queueElementT GetQueueElement(queueADT queue, int index)
{
    ringCellT *cell;

    if (index < 0 || index >= queue->size) {
        Error("GetQueueElement: index %d is outside the queue", index);
    }
    cell = queue->sentinel.after;
    while (index-- > 0) {
        cell = cell->after;
    }
    return (cell->item);
}
