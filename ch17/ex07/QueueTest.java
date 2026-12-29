/*
 * File: QueueTest.java
 * --------------------
 * Chapter 17, exercise 7.  Test program for the Queue class.
 */

import java.util.NoSuchElementException;

public class QueueTest
{
    private static int failures = 0;

    public static void main(String[] args)
    {
        Queue<String> queue = new Queue<String>();

        check("new queue is empty", queue.isEmpty() && queue.size() == 0);
        queue.enqueue("A");
        queue.enqueue("B");
        queue.enqueue("C");
        System.out.println("After enqueuing A, B, C: " + queue);
        check("size is 3", queue.size() == 3);
        check("front is A", queue.firstElement().equals("A"));
        check("dequeue gives A", queue.dequeue().equals("A"));
        check("dequeue gives B", queue.dequeue().equals("B"));
        queue.enqueue("D");
        System.out.println("After two dequeues and enqueuing D: " + queue);
        check("dequeue gives C", queue.dequeue().equals("C"));
        check("dequeue gives D", queue.dequeue().equals("D"));
        check("queue is empty again", queue.isEmpty());
        try {
            queue.dequeue();
            check("dequeue on an empty queue is an error", false);
        } catch (NoSuchElementException ex) {
            check("dequeue on an empty queue is an error", true);
        }

        /* First in, first out over many elements of another type. */
        Queue<Integer> numbers = new Queue<Integer>();
        boolean inOrder = true;
        for (int i = 0; i < 1000; i++) {
            numbers.enqueue(i);
        }
        for (int i = 0; i < 1000; i++) {
            if (numbers.dequeue() != i) inOrder = false;
        }
        check("1000 integers come out in order", inOrder);
        check("and nothing is left", numbers.isEmpty());

        /* A queue of plain objects, as in the Java of the book. */
        Queue<Object> mixed = new Queue<Object>();
        mixed.enqueue("text");
        mixed.enqueue(Integer.valueOf(42));
        check("mixed queue", mixed.dequeue().equals("text")
                             && mixed.dequeue().equals(Integer.valueOf(42)));

        if (failures == 0) {
            System.out.println("All queue tests passed.");
        } else {
            System.out.println(failures + " queue test(s) FAILED.");
            System.exit(1);
        }
    }

    private static void check(String what, boolean ok)
    {
        System.out.println((ok ? "ok " : "FAILED ") + what);
        if (!ok) failures++;
    }
}
