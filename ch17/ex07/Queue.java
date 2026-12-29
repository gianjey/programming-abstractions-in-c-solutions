/*
 * File: Queue.java
 * ----------------
 * Chapter 17, exercise 7.  This class implements a queue as a
 * subclass of Vector, as the exercise asks, on the model of the
 * simplified Stack class of the chapter.  The front of the queue
 * is element 0 of the vector and the end of the queue is its
 * last element, so enqueue adds at the end and dequeue removes
 * from the front.  Everything else -- size, isEmpty, elements
 * and so on -- is inherited from Vector.
 *
 * In the Java of the book a Vector holds values of class
 * Object.  Current Java asks for the element type as a type
 * parameter, so the class is declared as Queue<E>; a
 * Queue<Object> behaves exactly like the queue of the book.
 */

import java.util.NoSuchElementException;
import java.util.Vector;

public class Queue<E> extends Vector<E>
{
    private static final long serialVersionUID = 1L;

    /*
     * Constructor: Queue
     * Usage: queue = new Queue<String>();
     * -----------------------------------
     * Creates an empty queue.
     */

    public Queue() {}

    /*
     * Public method: enqueue
     * Usage: queue.enqueue(item);
     * ---------------------------
     * Adds item at the end of the queue.
     */

    public void enqueue(E item)
    {
        insertElementAt(item, size());
    }

    /*
     * Public method: dequeue
     * Usage: item = queue.dequeue();
     * ------------------------------
     * Removes the element at the front of the queue and returns
     * it.  Calling dequeue on an empty queue is an error, which
     * is reported by throwing NoSuchElementException.
     */

    public E dequeue()
    {
        if (isEmpty()) {
            throw new NoSuchElementException();
        }
        return (remove(0));
    }
}
