/*
 * File: queue.c
 * -------------
 * Chapter 10, exercise 5.
 *
 * Linked-list implementation of the queue.h interface, extended
 * so that it supports priority queues.  The code was written
 * for this repository; it is a list of cells, like the book's
 * list-based queue that the exercise asks to extend, but it is
 * organised differently:
 *
 * o The list always begins with an anchor cell that holds no
 *   element.  Every real cell therefore has a predecessor, and
 *   neither insertion nor removal has a special case for the
 *   empty queue or for the front of the list.
 *
 * o The queue record points to the anchor and to the last cell
 *   of the list (the anchor itself when the queue is empty)
 *   and keeps the number of elements.
 *
 * o Every cell records the rank (priority number) of its
 *   element, and the anchor has the smallest possible rank.
 *
 * Invariant: the ranks never decrease along the list.  Enqueue
 * uses the largest possible rank (INT_MAX), so it appends in
 * constant time, and clients that never call PriorityEnqueue
 * get a plain first-in/first-out queue.
 */

#include <stdio.h>
#include <limits.h>
#include "genlib.h"
#include "queue.h"

/*
 * Type: entryT
 * ------------
 * One cell of the list: the link to the following cell, the
 * rank used to order the queue and the client's element.
 */

typedef struct entryT {
    struct entryT *next;
    int rank;
    queueElementT item;
} entryT;

/*
 * Type: queueCDT
 * --------------
 * anchor  -- the cell in front of the first element
 * last    -- the cell of the last element (anchor if none)
 * count   -- number of elements
 */

struct queueCDT {
    entryT *anchor;
    entryT *last;
    int count;
};

/* Private function prototypes */

static void InsertAfter(queueADT queue, entryT *where,
                        queueElementT element, int rank);

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;
    entryT *anchor;

    anchor = New(entryT *);
    anchor->next = NULL;
    anchor->rank = INT_MIN;
    anchor->item = NULL;
    queue = New(queueADT);
    queue->anchor = queue->last = anchor;
    queue->count = 0;
    return (queue);
}

void FreeQueue(queueADT queue)
{
    entryT *entry;

    while ((entry = queue->anchor) != NULL) {
        queue->anchor = entry->next;
        FreeBlock(entry);
    }
    FreeBlock(queue);
}

void Enqueue(queueADT queue, queueElementT element)
{
    InsertAfter(queue, queue->last, element, INT_MAX);
}

/*
 * Implementation notes: PriorityEnqueue
 * -------------------------------------
 * The new element belongs after the last cell whose rank is
 * not greater than its own; going past the cells of equal rank
 * is what keeps equal priorities in arrival order.  If the
 * last cell of the list already qualifies, no search is
 * needed.  Otherwise the search starts from the anchor, whose
 * rank qualifies by definition, and is certain to stop before
 * the end of the list.
 */

void PriorityEnqueue(queueADT queue, queueElementT element,
                     int priority)
{
    entryT *where;

    where = queue->last;
    if (where->rank > priority) {
        where = queue->anchor;
        while (where->next->rank <= priority) {
            where = where->next;
        }
    }
    InsertAfter(queue, where, element, priority);
}

/*
 * Implementation notes: Dequeue
 * -----------------------------
 * The cell after the anchor is unlinked.  If it was the last
 * cell, the queue is now empty and the last pointer goes back
 * to the anchor.
 */

queueElementT Dequeue(queueADT queue)
{
    entryT *front;
    queueElementT item;

    if (queue->count == 0) {
        Error("Dequeue called on an empty queue");
    }
    front = queue->anchor->next;
    queue->anchor->next = front->next;
    if (queue->last == front) queue->last = queue->anchor;
    queue->count--;
    item = front->item;
    FreeBlock(front);
    return (item);
}

bool QueueIsEmpty(queueADT queue)
{
    return (queue->count == 0);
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
    entryT *entry;

    if (index < 0 || index >= queue->count) {
        Error("GetQueueElement: index out of range");
    }
    entry = queue->anchor->next;
    while (index-- > 0) {
        entry = entry->next;
    }
    return (entry->item);
}

/* Private functions */

/*
 * Function: InsertAfter
 * Usage: InsertAfter(queue, where, element, rank);
 * ------------------------------------------------
 * Creates a cell for element with the given rank and links it
 * into the list of queue right after the cell where, which may
 * be the anchor.  The caller chooses where so that the ranks
 * stay in order.
 */

static void InsertAfter(queueADT queue, entryT *where,
                        queueElementT element, int rank)
{
    entryT *entry;

    entry = New(entryT *);
    entry->item = element;
    entry->rank = rank;
    entry->next = where->next;
    where->next = entry;
    if (where == queue->last) queue->last = entry;
    queue->count++;
}
