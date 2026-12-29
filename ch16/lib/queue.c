/*
 * File: queue.c
 * -------------
 * Implementation of the queue.h interface (including the priority
 * queue extension) as a linked list kept in order of priority.
 * PriorityEnqueue walks the list to find the insertion point and
 * therefore takes O(N) time; Dequeue takes constant time.
 */

#include <stdio.h>
#include <limits.h>
#include "genlib.h"
#include "queue.h"

/*
 * Constant: LowestPriority
 * ------------------------
 * The priority given to elements entered with Enqueue.
 */

#define LowestPriority INT_MAX

/*
 * Type: cellT
 * -----------
 * A cell of the list, with the priority of its element.
 */

typedef struct cellT {
    queueElementT value;
    int priority;
    struct cellT *link;
} cellT;

/*
 * Type: queueCDT
 * --------------
 * The list starts at head; tail points to its last cell, which
 * makes the frequent case of insertion at the end immediate.
 */

struct queueCDT {
    cellT *head, *tail;
    int length;
};

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->head = queue->tail = NULL;
    queue->length = 0;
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
    PriorityEnqueue(queue, element, LowestPriority);
}

/*
 * Implementation notes: PriorityEnqueue
 * -------------------------------------
 * The new cell goes after the last cell whose priority number is
 * less than or equal to the new one, which keeps elements of equal
 * priority in first-in/first-out order.
 */

void PriorityEnqueue(queueADT queue, queueElementT element, int priority)
{
    cellT *np, *pp, *cp;

    np = New(cellT *);
    np->value = element;
    np->priority = priority;
    if (queue->tail != NULL && queue->tail->priority <= priority) {
        pp = queue->tail;
    } else {
        pp = NULL;
        for (cp = queue->head; cp != NULL && cp->priority <= priority;
             cp = cp->link) {
            pp = cp;
        }
    }
    if (pp == NULL) {
        np->link = queue->head;
        queue->head = np;
    } else {
        np->link = pp->link;
        pp->link = np;
    }
    if (np->link == NULL) queue->tail = np;
    queue->length++;
}

queueElementT Dequeue(queueADT queue)
{
    queueElementT result;
    cellT *cp;

    cp = queue->head;
    if (cp == NULL) Error("Dequeue: queue is empty");
    result = cp->value;
    queue->head = cp->link;
    if (queue->head == NULL) queue->tail = NULL;
    FreeBlock(cp);
    queue->length--;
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
    return (queue->length);
}

queueElementT GetQueueElement(queueADT queue, int index)
{
    cellT *cp;
    int i;

    if (index < 0 || index >= queue->length) {
        Error("Queue element is out of range");
    }
    cp = queue->head;
    for (i = 0; i < index; i++) cp = cp->link;
    return (cp->value);
}
