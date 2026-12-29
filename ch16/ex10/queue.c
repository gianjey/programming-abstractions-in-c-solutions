/*
 * File: queue.c (heap version)
 * ----------------------------
 * Chapter 16, exercise 10.  This file reimplements the queue.h
 * interface, including the priority queue extension, with a heap.
 * (The interface itself is the file lib/queue.h, which follows the
 * queue interface of the book.)
 *
 * A heap is an array that simulates a partially ordered tree: the
 * tree is stored level by level, so that the element at index n has
 * its parent at index (n - 1) / 2 and its children at indices
 * 2 * n + 1 and 2 * n + 2, and every element comes before both of
 * its children in the queue order.  The head of the queue is
 * therefore always at index 0.  PriorityEnqueue puts the new element
 * at the end of the array and moves it up; Dequeue moves the last
 * element to the root and moves it down.  Both take O(log N) time.
 *
 * A heap by itself does not keep elements of equal priority in
 * order of arrival.  To preserve the first-in/first-out behavior
 * that the interface promises, each entry carries a sequence number
 * taken from a counter in the queue, and entries are ordered by
 * priority first and sequence number second.
 */

#include <stdio.h>
#include <limits.h>
#include "genlib.h"
#include "queue.h"

/*
 * Constants
 * ---------
 * InitialCapacity -- Initial size of the heap array
 * LowestPriority  -- Priority given to elements entered with Enqueue
 */

#define InitialCapacity 16
#define LowestPriority INT_MAX

/*
 * Type: entryT
 * ------------
 * One element of the heap: the client value, its priority, and the
 * sequence number that records the order of arrival.
 */

typedef struct {
    queueElementT value;
    int priority;
    unsigned long sequence;
} entryT;

/*
 * Type: queueCDT
 * --------------
 * The array heap has room for capacity entries, of which the first
 * count are in use and satisfy the heap property.
 */

struct queueCDT {
    entryT *heap;
    int count, capacity;
    unsigned long nextSequence;
};

/* Private function prototypes */

static bool ComesBefore(entryT *e1, entryT *e2);
static void SiftUp(entryT *heap, int index);
static void SiftDown(entryT *heap, int count, int index);
static void SwapEntries(entryT *heap, int i, int j);

/* Exported entries */

queueADT NewQueue(void)
{
    queueADT queue;

    queue = New(queueADT);
    queue->capacity = InitialCapacity;
    queue->heap = NewArray(queue->capacity, entryT);
    queue->count = 0;
    queue->nextSequence = 0;
    return (queue);
}

void FreeQueue(queueADT queue)
{
    FreeBlock(queue->heap);
    FreeBlock(queue);
}

void Enqueue(queueADT queue, queueElementT element)
{
    PriorityEnqueue(queue, element, LowestPriority);
}

void PriorityEnqueue(queueADT queue, queueElementT element, int priority)
{
    entryT *newHeap;
    int i;

    if (queue->count == queue->capacity) {
        queue->capacity *= 2;
        newHeap = NewArray(queue->capacity, entryT);
        for (i = 0; i < queue->count; i++) {
            newHeap[i] = queue->heap[i];
        }
        FreeBlock(queue->heap);
        queue->heap = newHeap;
    }
    queue->heap[queue->count].value = element;
    queue->heap[queue->count].priority = priority;
    queue->heap[queue->count].sequence = queue->nextSequence++;
    SiftUp(queue->heap, queue->count);
    queue->count++;
}

queueElementT Dequeue(queueADT queue)
{
    queueElementT result;

    if (queue->count == 0) Error("Dequeue: the queue has no elements");
    result = queue->heap[0].value;
    queue->count--;
    queue->heap[0] = queue->heap[queue->count];
    SiftDown(queue->heap, queue->count, 0);
    if (queue->count == 0) queue->nextSequence = 0;
    return (result);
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

/*
 * Implementation notes: GetQueueElement
 * -------------------------------------
 * Only the head of the queue is at a known position in a heap.  To
 * find the element at a given distance from the head, the function
 * works on a copy of the heap, from which it removes index entries;
 * the answer is then at the root of the copy.  The operation takes
 * O(N + index log N) time and exists mainly for debugging displays.
 */

queueElementT GetQueueElement(queueADT queue, int index)
{
    queueElementT result;
    entryT *copy;
    int i, count;

    if (index < 0 || index >= queue->count) {
        Error("GetQueueElement: index %d is outside the queue", index);
    }
    count = queue->count;
    copy = NewArray(count, entryT);
    for (i = 0; i < count; i++) {
        copy[i] = queue->heap[i];
    }
    for (i = 0; i < index; i++) {
        count--;
        copy[0] = copy[count];
        SiftDown(copy, count, 0);
    }
    result = copy[0].value;
    FreeBlock(copy);
    return (result);
}

/* Private functions */

/*
 * Function: ComesBefore
 * Usage: if (ComesBefore(&e1, &e2)) . . .
 * ---------------------------------------
 * Returns TRUE if entry e1 must leave the queue before entry e2:
 * its priority number is smaller or, the priorities being equal,
 * it entered the queue earlier.
 */

static bool ComesBefore(entryT *e1, entryT *e2)
{
    if (e1->priority != e2->priority) return (e1->priority < e2->priority);
    return (e1->sequence < e2->sequence);
}

/*
 * Function: SiftUp
 * Usage: SiftUp(heap, index);
 * ---------------------------
 * Restores the heap property after a new entry has been stored at
 * the given index, by exchanging the entry with its parent for as
 * long as it comes before the parent.
 */

static void SiftUp(entryT *heap, int index)
{
    int parent;

    while (index > 0) {
        parent = (index - 1) / 2;
        if (!ComesBefore(&heap[index], &heap[parent])) break;
        SwapEntries(heap, index, parent);
        index = parent;
    }
}

/*
 * Function: SiftDown
 * Usage: SiftDown(heap, count, index);
 * ------------------------------------
 * Restores the heap property in a heap of count entries after the
 * entry at the given index has been replaced, by exchanging the
 * entry with the earlier of its two children for as long as that
 * child comes before it.
 */

static void SiftDown(entryT *heap, int count, int index)
{
    int child;

    while ((child = 2 * index + 1) < count) {
        if (child + 1 < count && ComesBefore(&heap[child + 1], &heap[child])) {
            child++;
        }
        if (!ComesBefore(&heap[child], &heap[index])) break;
        SwapEntries(heap, index, child);
        index = child;
    }
}

static void SwapEntries(entryT *heap, int i, int j)
{
    entryT temp;

    temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
}
