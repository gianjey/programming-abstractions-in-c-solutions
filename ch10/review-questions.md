# Chapter 10 – Linear Structures: review questions

1. **Stack after pushing A, B, C.** `myStack` points to the `stackCDT` record, whose
   pointer field leads to the chain of cells; the newest element is first:

   ```
   myStack --> [ start ] --> [ C | o-]--> [ B | o-]--> [ A | NULL ]
   ```

2. **Cell as the `stackADT`.** `Push` and `Pop` must change which cell is first, that
   is, the value of the pointer the client holds. The pointer is passed by value, so
   the implementation only changes its own copy and the client's variable still points
   to the old first cell (an empty stack, being `NULL`, could never become non-empty).
   The traditional remedy is an extra level of indirection: `stackADT` points to a
   record (`stackCDT`) that contains the pointer to the first cell, and the functions
   change the field inside that record.

3. **General rule.** Whatever data an exported function has to change must be reachable
   from the implementation side of the abstraction boundary. The abstract type should
   therefore be a pointer to a record that holds all the changeable data; the pointer
   the client keeps never has to change.

4. **LIFO, FIFO.** Last in, first out; first in, first out. A queue is FIFO (a stack is
   LIFO).

5. **Queue operations.** *Enqueue* (add an element at the tail) and *dequeue* (remove
   the element at the head).

6. **Concrete structure, array version.**

   ```c
   struct queueCDT {
       queueElementT elements[QueueArraySize];
       int head;
       int tail;
   };
   ```

   `head` is the index of the first element and `tail` the index of the next free slot.

7. **Ring buffer.** An array treated as if its end were joined to its beginning: the
   position after the last one is position 0. In a queue the elements occupy the slots
   from `head` up to (not including) `tail`, and both indices advance around the ring
   as elements are added and removed, so the space freed at the front is reused and no
   element ever has to be shifted.

8. **Empty / full.** Empty when `head == tail`. Full when advancing the tail would make
   it equal to the head: `(tail + 1) % QueueArraySize == head`; one slot always stays
   unused.

9. **Array after the operations** (`QueueArraySize` = 5). The queue contains D, E, F;
   slots 1 and 2 still hold the old values B and C, which are no longer part of it:

   ```
   index      0     1     2     3     4
   elements [ F ] [(B)] [(C)] [ D ] [ E ]        head = 3    tail = 1
   ```

10. **Modular arithmetic.** Computing an index modulo the array size makes it wrap from
    the last position to 0 automatically. Advancing an index is
    `(i + 1) % QueueArraySize`, the element at a given distance from the head is at
    `(head + index) % QueueArraySize`, and the length is
    `(QueueArraySize + tail - head) % QueueArraySize`, all without special cases for
    the end of the array.

11. **Buggy `QueueLength`.** When the queue has wrapped around, `tail` is smaller than
    `head`, so `tail - head` is negative; in C the remainder of a negative number is
    negative (or, in older compilers, implementation-dependent) and the function
    returns a negative length (in question 9 it would give -2 instead of 3). Adding
    `QueueArraySize` before taking the remainder fixes it.

12. **Linked-list queue after the same operations.**

    ```
    head --> [ D | o-]--> [ E | o-]--> [ F | NULL ]
                                         ^
    tail --------------------------------+
    ```

13. **Empty linked-list queue.** Its `head` pointer is `NULL` (the `tail` field is not
    meaningful in that case).

14. **Simulation vs. model.** A model is a simplified, idealized description of a
    real-world process: the assumptions that say what matters and how it behaves. A
    simulation is a program that carries out that model in order to observe how the
    process would behave.

15. **Skepticism.** A simulation is never more accurate than its model. The model leaves
    things out and its assumptions may be wrong, and the program that implements it may
    contain errors; results printed by a computer look authoritative even when they
    rest on such flaws.

16. **Discrete time.** The assumption that time advances in whole, indivisible units and
    that every event happens at one of those instants. A simulation can then be written
    as a loop that executes once for each time unit and performs, inside the loop, all
    the events of that unit.
