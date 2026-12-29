/*
 * File: queue.c
 * -------------
 * Chapter 10, exercise 2.
 *
 * Array-based implementation of the queue.h interface without
 * a fixed limit on the number of elements.  The representation
 * is the ring buffer of the book's array implementation (head
 * and tail indices, queue empty when they are equal), but the
 * array is allocated dynamically and is replaced by one twice
 * as large when an Enqueue finds it full.
 */

#include <stdio.h>
#include "genlib.h"
#include "queue.h"

/*
 * Constant: InitialQueueSize
 * --------------------------
 * The size of the array allocated by NewQueue.  Because one
 * slot always stays unused, the queue first expands when it
 * holds InitialQueueSize - 1 elements.
 */

#define InitialQueueSize 10

/*
 * Type: queueCDT
 * --------------
 * elements -- dynamic array of size slots
 * size     -- allocated size of the array
 * head     -- index of the first element
 * tail     -- index of the slot where the next element goes
 */

struct queueCDT {
    queueElementT *elements;
    int size;
    int head;
    int tail;
};

/* Private function prototypes */

static void ExpandQueue(queueADT queue);

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->elements = NewArray(InitialQueueSize, queueElementT);
    queue->size = InitialQueueSize;
    queue->head = queue->tail = 0;
    return (queue);
}

void FreeQueue(queueADT queue)
{
    FreeBlock(queue->elements);
    FreeBlock(queue);
}

void Enqueue(queueADT queue, queueElementT element)
{
    if ((queue->tail + 1) % queue->size == queue->head) {
        ExpandQueue(queue);
    }
    queue->elements[queue->tail] = element;
    queue->tail = (queue->tail + 1) % queue->size;
}

queueElementT Dequeue(queueADT queue)
{
    queueElementT result;

    if (QueueIsEmpty(queue)) Error("Dequeue: queue is empty");
    result = queue->elements[queue->head];
    queue->head = (queue->head + 1) % queue->size;
    return (result);
}

bool QueueIsEmpty(queueADT queue)
{
    return (queue->head == queue->tail);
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
    return ((queue->size + queue->tail - queue->head) % queue->size);
}

queueElementT GetQueueElement(queueADT queue, int index)
{
    if (index < 0 || index >= QueueLength(queue)) {
        Error("GetQueueElement: index out of range");
    }
    return (queue->elements[(queue->head + index) % queue->size]);
}

/* Private functions */

/*
 * Function: ExpandQueue
 * Usage: ExpandQueue(queue);
 * --------------------------
 * Doubles the size of the array.  The elements cannot be copied
 * slot for slot, because a queue that wraps around the end of
 * the old array would be split by the new, empty slots.  They
 * are therefore copied in queue order to the beginning of the
 * new array, and head and tail are reset accordingly.
 */

static void ExpandQueue(queueADT queue)
{
    queueElementT *array;
    int i, n;

    n = QueueLength(queue);
    array = NewArray(queue->size * 2, queueElementT);
    for (i = 0; i < n; i++) {
        array[i] = queue->elements[(queue->head + i) % queue->size];
    }
    FreeBlock(queue->elements);
    queue->elements = array;
    queue->size *= 2;
    queue->head = 0;
    queue->tail = n;
}
