# Chapter 10 – Linear Structures

Answers to the review questions are in [review-questions.md](review-questions.md).

The stack, queue and vector interfaces used here keep the type and function names of the
book's `stack.h`, `queue.h` and `vector.h`, but all the code in this folder was written
for these solutions; nothing depends on other chapter folders.

| # | Task | Files | Notes |
|---|------|-------|-------|
| 1 | Implement the stack interface as a linked list of blocks, each holding a fixed array of elements, to cut the pointer overhead of one cell per element. | `ex01/stack.h`, `ex01/stack.c`, `ex01/teststack.c` → program `ex01stack` | Blocks of 4 elements, as in the book's picture; one emptied block is kept as a spare. Element type is `int`. Tested with the 1…9 example and 200,000 random pushes/pops checked against an array: 0 errors. |
| 2 | Remove the size limit of the array-based queue by using a dynamic array that grows when it fills up. | `ex02/queue.h`, `ex02/queue.c`, `ex02/testqueue.c` → `ex02queue` | Circular array whose size is a power of two (16 at first) and doubles when it fills up; positions are derived from two running counters (elements added, elements removed), so no slot stays unused. Tested with 100,000 consecutive enqueues and 200,000 random operations checked against a reference: 0 errors. |
| 3 | Rewrite the ring-buffer queue so that it stores the head index and the element count instead of the tail index, making every array slot usable. | `ex03/queue.h`, `ex03/queue.c`, `ex03/testqueue.c` → `ex03queue` | `MaxQueueSize` is 100 and the test confirms the queue becomes full after exactly 100 elements; 200,000 random operations: 0 errors. |
| 4 | Add `ReverseQueue` to the queue: inside the array implementation, inside the list implementation (both in place, with no allocation), and once more as a client that may only call the exported queue functions, without `GetQueueElement`. | `ex04/queue.h`, `ex04/qarray.c`, `ex04/qlist.c`, `ex04/clientrev.c`, `ex04/testrev.c` → `ex04array`, `ex04list`, `ex04client-array`, `ex04client-list` | The array version keeps its two ends in cursors that run over twice the array size, the list version is a circular list with one pointer to the newest cell. The client version is recursive (dequeue, reverse the rest, enqueue). It replaces the built-in one when the implementation is compiled with `-DClientSideReverse`. All four programs reverse queues of 0…100 elements at different ring positions: 0 errors. |
| 5 | Extend the linked-list queue into a priority queue with `PriorityEnqueue(queue, element, priority)`; lower numbers leave first, equal priorities stay FIFO, and plain `Enqueue` clients are unaffected. | `queue.h`, `queue.c`, `ex05.c` | The list starts with an anchor cell and is kept in priority order; `Enqueue` gives the lowest priority (`INT_MAX`). `ex05` is a self-checking test (prints "All tests passed."). This queue is also used by exercises 6–10. |
| 6 | Change the checkout simulation so that every cashier has its own line and an arriving customer joins the line with the fewest people. | `ex06.c` | 3 cashiers, arrival probability 0.20. Reports customers served, average and longest wait, average line length. Optional argument: random seed (`./ex06 17`). |
| 7 | Change it again so that one common line feeds all the cashiers, and compare the two strategies. | `ex07.c`, [ex07.md](ex07.md) | Same seed ⇒ same customers as `ex06`. `ex07.md` has the data of 20 paired runs and the conclusions (single line: slightly shorter and more even waits). |
| 8 | Let the program find the number of cashiers needed to bring the average wait below a threshold, by rerunning the whole simulation with 1, 2, 3… cashiers. | `ex08.c` | Threshold `MaxAverageWait` 5.0, arrival probability 0.40; every run uses the same customers. Prints a table and the answer (6 cashiers with seed 1). Optional argument: seed. |
| 9 | Simulate a printer queue and compare first-come-first-served with shortest-job-first (implemented with the priority queue) on the same print requests. | `ex09.c`, [ex09.md](ex09.md) | Both strategies run from the same seed and print all jobs. Shortest job first has the lower average wait; data and explanation in `ex09.md`. Optional argument: seed. |
| 10 | Simulate the box of 100 mousetraps loaded with two ping-pong balls each, set off by one extra ball; report the elapsed time and the percentage of traps sprung. | `ex10.c` | Balls in flight are kept in the priority queue ordered by landing time. Typical result: 26–34 time units, 70–90% of the traps. Optional argument: seed. |
| 11 | Implement the `vector.h` interface (insert and delete at any index) twice: with a dynamic array and with a linked list. | `ex11/vector.h`, `ex11/vecarray.c`, `ex11/veclist.c`, `ex11/testvec.c` → `ex11array`, `ex11list` | The same test program is linked with each implementation; 30,000 random insertions/deletions compared with a reference array: 0 errors in both. |
| 12 | Test the vector by reading strings and keeping them in alphabetical order with `int InsertSorted(vectorADT vec, string str)`. | `ex12.c` (with `ex11/vector.h`, `ex11/vecarray.c`) | Type one string per line, blank line to finish. `InsertSorted` uses binary search, ignores case when ordering and returns the insertion index. Also tested linked with `veclist.c`. |

## How to build and run

The library in `../cslib` must be built first (`make -C ../cslib`; the chapter Makefile
does it when the library is missing).

```
make            # builds all the programs listed above
make ex09       # builds one program
./ex05
./ex06 17       # simulations accept an optional random seed
./ex07 17
./ex12
make clean
```

The programs for exercises 1–4 and 11 are built from the sources in the corresponding
subfolder but are created in this folder (`ex01stack`, `ex02queue`, `ex03queue`,
`ex04array`, `ex04list`, `ex04client-array`, `ex04client-list`, `ex11array`, `ex11list`).
No input files are needed and no output files are produced.
