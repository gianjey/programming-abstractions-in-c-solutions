/*
 * File: clientrev.c
 * -----------------
 * Chapter 10, exercise 4 (client-side version).
 *
 * ReverseQueue written on the client side of the abstraction
 * boundary: it calls only QueueIsEmpty, Dequeue and Enqueue
 * and knows nothing about the representation, so it works with
 * the array queue and with the list queue alike.  It does not
 * use GetQueueElement.
 *
 * To link this version, compile qarray.c or qlist.c with
 * -DClientSideReverse, which removes their own ReverseQueue.
 */

#include <stdio.h>
#include "genlib.h"
#include "queue.h"

/*
 * Implementation notes: ReverseQueue (client version)
 * ---------------------------------------------------
 * Reversing needs a last-in/first-out store for the elements
 * taken out of the queue.  One could use the stack.h
 * interface (dequeue everything onto a stack, then pop
 * everything back into the queue); here the stack is the
 * run-time stack of the recursion.  The function removes the
 * first element, reverses the rest of the queue recursively
 * and then appends the removed element, which therefore ends
 * up last.  An empty queue is the simple case.
 */

void ReverseQueue(queueADT queue)
{
    queueElementT element;

    if (!QueueIsEmpty(queue)) {
        element = Dequeue(queue);
        ReverseQueue(queue);
        Enqueue(queue, element);
    }
}
