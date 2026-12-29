/*
 * File: qlist.c
 * -------------
 * Chapter 10, exercise 4 (list version).
 *
 * Linked-list implementation of the queue.h interface, with
 * the representation the book uses for its list-based queue
 * (a chain of cells and pointers to its first and last cell),
 * plus the function ReverseQueue, written on the
 * implementation side: it redirects the links of the existing
 * cells and allocates nothing.
 *
 * If the symbol ClientSideReverse is defined when this file is
 * compiled, ReverseQueue is left out, so that the client-side
 * version in clientrev.c can be linked instead.
 */

#include <stdio.h>
#include "genlib.h"
#include "queue.h"

/*
 * Type: cellT
 * -----------
 * One cell of the chain.
 */

typedef struct cellT {
    queueElementT value;
    struct cellT *link;
} cellT;

/*
 * Type: queueCDT
 * --------------
 * The queue is empty when head is NULL; tail is then not
 * meaningful.
 */

struct queueCDT {
    cellT *head;
    cellT *tail;
};

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->head = NULL;
    queue->tail = NULL;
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
    cp->link = NULL;
    if (queue->head == NULL) {
        queue->head = cp;
    } else {
        queue->tail->link = cp;
    }
    queue->tail = cp;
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
    cellT *cp;
    int n;

    n = 0;
    for (cp = queue->head; cp != NULL; cp = cp->link) {
        n++;
    }
    return (n);
}

queueElementT GetQueueElement(queueADT queue, int index)
{
    cellT *cp;
    int i;

    if (index < 0) Error("GetQueueElement: index out of range");
    cp = queue->head;
    for (i = 0; i < index && cp != NULL; i++) {
        cp = cp->link;
    }
    if (cp == NULL) Error("GetQueueElement: index out of range");
    return (cp->value);
}

/*
 * Implementation notes: ReverseQueue (list version)
 * -------------------------------------------------
 * The function walks down the chain once and makes every cell
 * point to the cell that used to precede it.  The variable
 * prev is the start of the part already reversed.  The old
 * first cell becomes the last one (its link ends up NULL) and
 * the old last cell becomes the first.
 */

#ifndef ClientSideReverse

void ReverseQueue(queueADT queue)
{
    cellT *cp, *prev, *next;

    prev = NULL;
    for (cp = queue->head; cp != NULL; cp = next) {
        next = cp->link;
        cp->link = prev;
        prev = cp;
    }
    queue->tail = queue->head;
    queue->head = prev;
}

#endif
