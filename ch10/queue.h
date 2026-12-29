/*
 * File: queue.h
 * -------------
 * Chapter 10, exercise 5 (also used by exercises 6 to 10).
 *
 * This interface follows the queue.h interface of the book
 * (same type and function names) and extends it with the
 * function PriorityEnqueue, which turns the queue into a
 * priority queue.  Clients that never call PriorityEnqueue
 * see an ordinary first-in/first-out queue.
 */

#ifndef _queue_h
#define _queue_h

#include "genlib.h"

/*
 * Type: queueElementT
 * -------------------
 * The type of the values stored in the queue.  As in the
 * book, it is the generic pointer type.
 */

typedef void *queueElementT;

/*
 * Type: queueADT
 * --------------
 * The abstract type of a queue.  Its representation is known
 * only to the implementation.
 */

typedef struct queueCDT *queueADT;

/*
 * Function: NewQueue
 * Usage: queue = NewQueue();
 * --------------------------
 * Creates a queue that holds no elements yet.
 */

queueADT NewQueue(void);

/*
 * Function: FreeQueue
 * Usage: FreeQueue(queue);
 * ------------------------
 * Frees the storage of the queue.  The elements themselves
 * belong to the client and are not freed.
 */

void FreeQueue(queueADT queue);

/*
 * Function: Enqueue
 * Usage: Enqueue(queue, element);
 * -------------------------------
 * Puts element behind everything already in the queue.  With
 * respect to PriorityEnqueue, an element added by Enqueue has
 * the lowest possible priority, which is why it goes last.
 */

void Enqueue(queueADT queue, queueElementT element);

/*
 * Function: PriorityEnqueue
 * Usage: PriorityEnqueue(queue, element, priority);
 * -------------------------------------------------
 * Adds element to the queue ahead of every element whose
 * priority is lower.  Smaller integers mean higher priority
 * (priority 1 comes before priority 2).  Elements with the
 * same priority leave the queue in their order of arrival.
 */

void PriorityEnqueue(queueADT queue, queueElementT element,
                     int priority);

/*
 * Function: Dequeue
 * Usage: element = Dequeue(queue);
 * --------------------------------
 * Removes and returns the element at the head of the queue.
 * Calling Dequeue on an empty queue is an error.
 */

queueElementT Dequeue(queueADT queue);

/*
 * Functions: QueueIsEmpty, QueueIsFull
 * Usage: if (QueueIsEmpty(queue)) . . .
 *        if (QueueIsFull(queue)) . . .
 * -------------------------------------
 * QueueIsEmpty is TRUE when the queue holds no elements;
 * QueueIsFull is TRUE when it has no room for another one.
 */

bool QueueIsEmpty(queueADT queue);
bool QueueIsFull(queueADT queue);

/*
 * Function: QueueLength
 * Usage: n = QueueLength(queue);
 * ------------------------------
 * Tells how many elements are in the queue at the moment.
 */

int QueueLength(queueADT queue);

/*
 * Function: GetQueueElement
 * Usage: element = GetQueueElement(queue, index);
 * -----------------------------------------------
 * Returns the element at the given position without removing
 * it.  Index 0 is the head of the queue; QueueLength(queue) - 1
 * is the last element.  Any other index is an error.
 */

queueElementT GetQueueElement(queueADT queue, int index);

#endif
