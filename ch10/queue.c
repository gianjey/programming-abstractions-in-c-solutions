/*
 * File: queue.c
 * -------------
 * Chapter 10, exercise 5.
 *
 * Linked-list implementation of the queue.h interface, extended
 * so that it supports priority queues.  The representation is
 * the one the book uses for its list-based queue (a chain of
 * cells with pointers to the first and the last cell); every
 * cell also records the priority of its element.
 *
 * Invariant: the cells are always in nondecreasing order of the
 * priority field.  Enqueue stores the lowest possible priority
 * (INT_MAX), so it can simply append in constant time and
 * clients that never call PriorityEnqueue get a plain FIFO queue.
 */

#include <stdio.h>
#include <limits.h>
#include "genlib.h"
#include "queue.h"

/*
 * Type: cellT
 * -----------
 * One cell of the chain: the element, its priority and the
 * link to the next cell.
 */

typedef struct cellT {
    queueElementT value;
    int priority;
    struct cellT *link;
} cellT;

/*
 * Type: queueCDT
 * --------------
 * The concrete queue: pointers to the first and last cells and
 * the number of cells.  When head is NULL the queue is empty
 * and tail is not meaningful.
 */

struct queueCDT {
    cellT *head;
    cellT *tail;
    int count;
};

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->head = NULL;
    queue->tail = NULL;
    queue->count = 0;
    return (queue);
}

void FreeQueue(queueADT queue)
{
    cellT *cp, *next;

    for (cp = queue->head; cp != NULL; cp = next) {
        next = cp->link;
        FreeBlock(cp);
    }
    FreeBlock(queue);
}

void Enqueue(queueADT queue, queueElementT element)
{
    cellT *cp;

    cp = New(cellT *);
    cp->value = element;
    cp->priority = INT_MAX;
    cp->link = NULL;
    if (queue->head == NULL) {
        queue->head = cp;
    } else {
        queue->tail->link = cp;
    }
    queue->tail = cp;
    queue->count++;
}

/*
 * Implementation notes: PriorityEnqueue
 * -------------------------------------
 * The new cell goes in front of the first cell whose priority
 * number is strictly greater, which keeps equal priorities in
 * arrival order.  The pointer pp walks along the "link" fields
 * (starting with the head field), so insertion at the front
 * needs no special case.  The tail pointer changes only when
 * the new cell becomes the last one.
 */

void PriorityEnqueue(queueADT queue, queueElementT element,
                     int priority)
{
    cellT *cp, **pp;

    cp = New(cellT *);
    cp->value = element;
    cp->priority = priority;
    pp = &queue->head;
    while (*pp != NULL && (*pp)->priority <= priority) {
        pp = &(*pp)->link;
    }
    cp->link = *pp;
    *pp = cp;
    if (cp->link == NULL) queue->tail = cp;
    queue->count++;
}

queueElementT Dequeue(queueADT queue)
{
    queueElementT result;
    cellT *cp;

    cp = queue->head;
    if (cp == NULL) Error("Dequeue: queue is empty");
    result = cp->value;
    queue->head = cp->link;
    FreeBlock(cp);
    queue->count--;
    return (result);
}

bool QueueIsEmpty(queueADT queue)
{
    return (queue->head == NULL);
}

bool QueueIsFull(queueADT queue)
{
    return (FALSE);
}

int QueueLength(queueADT queue)
{
    return (queue->count);
}

queueElementT GetQueueElement(queueADT queue, int index)
{
    cellT *cp;
    int i;

    if (index < 0 || index >= queue->count) {
        Error("GetQueueElement: index out of range");
    }
    cp = queue->head;
    for (i = 0; i < index; i++) {
        cp = cp->link;
    }
    return (cp->value);
}
