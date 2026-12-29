/*
 * File: queue.c
 * -------------
 * Chapter 10, exercise 3.
 *
 * Ring-buffer implementation of the queue.h interface in which
 * the concrete structure records the index of the head element
 * and the number of elements, instead of the head and tail
 * indices used in the book.  An empty queue (count == 0) and a
 * full one (count == MaxQueueSize) can now be told apart, so
 * every slot of the array is usable and the array needs no
 * extra element.  The tail index is computed when needed.
 */

#include <stdio.h>
#include "genlib.h"
#include "queue.h"

/*
 * Constant: MaxQueueSize
 * ----------------------
 * The capacity of the queue, which is also the size of the
 * array.
 */

#define MaxQueueSize 100

/*
 * Type: queueCDT
 * --------------
 * elements -- the ring buffer
 * head     -- index of the first element
 * count    -- number of elements in the queue
 */

struct queueCDT {
    queueElementT elements[MaxQueueSize];
    int head;
    int count;
};

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->head = 0;
    queue->count = 0;
    return (queue);
}

void FreeQueue(queueADT queue)
{
    FreeBlock(queue);
}

/*
 * Implementation notes: Enqueue
 * -----------------------------
 * The slot after the last element is count positions beyond
 * the head, wrapping around the end of the array.
 */

void Enqueue(queueADT queue, queueElementT element)
{
    int tail;

    if (QueueIsFull(queue)) Error("Enqueue: queue is full");
    tail = (queue->head + queue->count) % MaxQueueSize;
    queue->elements[tail] = element;
    queue->count++;
}

queueElementT Dequeue(queueADT queue)
{
    queueElementT result;

    if (QueueIsEmpty(queue)) Error("Dequeue: queue is empty");
    result = queue->elements[queue->head];
    queue->head = (queue->head + 1) % MaxQueueSize;
    queue->count--;
    return (result);
}

bool QueueIsEmpty(queueADT queue)
{
    return (queue->count == 0);
}

bool QueueIsFull(queueADT queue)
{
    return (queue->count == MaxQueueSize);
}

int QueueLength(queueADT queue)
{
    return (queue->count);
}

queueElementT GetQueueElement(queueADT queue, int index)
{
    if (index < 0 || index >= queue->count) {
        Error("GetQueueElement: index out of range");
    }
    return (queue->elements[(queue->head + index) % MaxQueueSize]);
}
