/*
 * File: queue.c
 * -------------
 * Chapter 10, exercise 3.
 *
 * Fixed-size circular-array implementation of the queue.h
 * interface in which the concrete structure records where the
 * first element is and how many elements there are, instead of
 * a head index and a tail index.  An empty queue (count == 0)
 * and a full one (count == MaxQueueSize) can now be told
 * apart, so every slot of the array is usable and the array
 * needs no extra element.  The position after the last element
 * is computed when it is needed.
 *
 * The code was written for this repository.  Positions are
 * reduced to the range of the array by the function Wrap,
 * which needs no division because the values it receives never
 * exceed twice the size of the array.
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
 * ring   -- the circular array
 * first  -- position of the element at the head of the queue
 * count  -- number of elements in the queue
 */

struct queueCDT {
    queueElementT ring[MaxQueueSize];
    int first;
    int count;
};

/* Private function prototypes */

static int Wrap(int position);

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->count = 0;
    queue->first = 0;
    return (queue);
}

void FreeQueue(queueADT queue)
{
    FreeBlock(queue);
}

/*
 * Implementation notes: Enqueue
 * -----------------------------
 * The free slot after the last element lies count positions
 * beyond the first one, going around the end of the array.
 */

void Enqueue(queueADT queue, queueElementT element)
{
    if (queue->count == MaxQueueSize) {
        Error("Enqueue called on a full queue");
    }
    queue->ring[Wrap(queue->first + queue->count)] = element;
    queue->count++;
}

queueElementT Dequeue(queueADT queue)
{
    int position;

    if (queue->count == 0) {
        Error("Dequeue called on an empty queue");
    }
    position = queue->first;
    queue->first = Wrap(position + 1);
    queue->count--;
    return (queue->ring[position]);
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
    return (queue->ring[Wrap(queue->first + index)]);
}

/* Private functions */

/*
 * Function: Wrap
 * Usage: position = Wrap(position);
 * ---------------------------------
 * Brings a position that may have run past the end of the
 * array back to the beginning.  The argument must be between 0
 * and 2 * MaxQueueSize - 1, which is always the case for the
 * sum of a valid position and a number of elements.
 */

static int Wrap(int position)
{
    return ((position < MaxQueueSize) ? position
                                      : position - MaxQueueSize);
}
