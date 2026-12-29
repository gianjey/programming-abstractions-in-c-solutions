/*
 * File: queue.h
 * -------------
 * Support module for the Chapter 16 solutions.  The interface follows
 * the queue.h interface of Chapter 10 of the book, with elements of
 * type void *, and includes the priority queue extension described
 * in exercise 5 of that chapter (PriorityEnqueue), which Dijkstra's
 * algorithm needs.
 *
 * Two implementations of this interface exist in this folder tree:
 * lib/queue.c (a linked list in priority order, O(N) insertion) and
 * ex10/queue.c (a heap, O(log N) insertion and removal).
 */

#ifndef _queue_h
#define _queue_h

#include "genlib.h"

typedef void *queueElementT;

typedef struct queueCDT *queueADT;

/*
 * Functions: NewQueue, FreeQueue
 * ------------------------------
 * These functions create an empty queue and free a queue.
 */

queueADT NewQueue(void);
void FreeQueue(queueADT queue);

/*
 * Function: Enqueue
 * Usage: Enqueue(queue, element);
 * -------------------------------
 * Adds the element at the end of the queue.  In terms of priorities,
 * an element entered with Enqueue has the lowest possible priority,
 * so a client that never calls PriorityEnqueue sees an ordinary
 * first-in/first-out queue.
 */

void Enqueue(queueADT queue, queueElementT element);

/*
 * Function: PriorityEnqueue
 * Usage: PriorityEnqueue(queue, element, priority);
 * -------------------------------------------------
 * Inserts the element ahead of every element whose priority number
 * is larger.  Smaller numbers mean higher priority (priority 1 comes
 * before priority 2).  Elements with equal priority leave the queue
 * in the order in which they entered it.
 */

void PriorityEnqueue(queueADT queue, queueElementT element, int priority);

/*
 * Function: Dequeue
 * Usage: element = Dequeue(queue);
 * --------------------------------
 * Removes and returns the element at the head of the queue.
 */

queueElementT Dequeue(queueADT queue);

/*
 * Functions: QueueIsEmpty, QueueIsFull, QueueLength
 * -------------------------------------------------
 * QueueIsEmpty tests for an empty queue; QueueIsFull always returns
 * FALSE because the queue grows as needed; QueueLength returns the
 * number of elements.
 */

bool QueueIsEmpty(queueADT queue);
bool QueueIsFull(queueADT queue);
int QueueLength(queueADT queue);

/*
 * Function: GetQueueElement
 * Usage: element = GetQueueElement(queue, index);
 * -----------------------------------------------
 * Returns the element that would be dequeued after index other
 * elements, without removing it; index 0 is the head of the queue.
 */

queueElementT GetQueueElement(queueADT queue, int index);

#endif
