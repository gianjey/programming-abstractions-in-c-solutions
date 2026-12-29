/*
 * File: qarray.c
 * --------------
 * Chapter 10, exercise 4 (array version).
 *
 * Ring-buffer implementation of the queue.h interface, with
 * the representation the book uses for its array-based queue
 * (head and tail indices in an array of QueueArraySize slots),
 * plus the function ReverseQueue, written on the
 * implementation side: it exchanges elements inside the array
 * and allocates nothing.
 *
 * If the symbol ClientSideReverse is defined when this file is
 * compiled, ReverseQueue is left out, so that the client-side
 * version in clientrev.c can be linked instead.
 */

#include <stdio.h>
#include "genlib.h"
#include "queue.h"

/*
 * Constants: MaxQueueSize, QueueArraySize
 * ---------------------------------------
 * The capacity of the queue and the size of the array, which
 * has one extra slot so that a full queue differs from an
 * empty one.
 */

#define MaxQueueSize 100
#define QueueArraySize (MaxQueueSize + 1)

/*
 * Type: queueCDT
 * --------------
 * head is the index of the first element, tail the index of
 * the first free slot; the queue is empty when they are equal.
 */

struct queueCDT {
    queueElementT elements[QueueArraySize];
    int head;
    int tail;
};

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->head = queue->tail = 0;
    return (queue);
}

void FreeQueue(queueADT queue)
{
    FreeBlock(queue);
}

void Enqueue(queueADT queue, queueElementT element)
{
    if (QueueIsFull(queue)) Error("Enqueue: queue is full");
    queue->elements[queue->tail] = element;
    queue->tail = (queue->tail + 1) % QueueArraySize;
}

queueElementT Dequeue(queueADT queue)
{
    queueElementT result;

    if (QueueIsEmpty(queue)) Error("Dequeue: queue is empty");
    result = queue->elements[queue->head];
    queue->head = (queue->head + 1) % QueueArraySize;
    return (result);
}

bool QueueIsEmpty(queueADT queue)
{
    return (queue->head == queue->tail);
}

bool QueueIsFull(queueADT queue)
{
    return ((queue->tail + 1) % QueueArraySize == queue->head);
}

int QueueLength(queueADT queue)
{
    return ((QueueArraySize + queue->tail - queue->head) % QueueArraySize);
}

queueElementT GetQueueElement(queueADT queue, int index)
{
    if (index < 0 || index >= QueueLength(queue)) {
        Error("GetQueueElement: index out of range");
    }
    return (queue->elements[(queue->head + index) % QueueArraySize]);
}

/*
 * Implementation notes: ReverseQueue (array version)
 * --------------------------------------------------
 * The function exchanges the first element with the last, the
 * second with the next to last, and so on, for half the length
 * of the queue.  The two indices move toward each other around
 * the ring, so each step is taken modulo QueueArraySize (adding
 * QueueArraySize before the subtraction keeps the left operand
 * of % from becoming negative).  Head and tail do not change.
 */

#ifndef ClientSideReverse

void ReverseQueue(queueADT queue)
{
    queueElementT temp;
    int i, lh, rh;

    lh = queue->head;
    rh = (queue->tail + QueueArraySize - 1) % QueueArraySize;
    for (i = QueueLength(queue) / 2; i > 0; i--) {
        temp = queue->elements[lh];
        queue->elements[lh] = queue->elements[rh];
        queue->elements[rh] = temp;
        lh = (lh + 1) % QueueArraySize;
        rh = (rh + QueueArraySize - 1) % QueueArraySize;
    }
}

#endif
