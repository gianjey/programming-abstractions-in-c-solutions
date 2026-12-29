# Chapter 7 - Algorithmic Analysis

Answers to the review questions are in [review-questions.md](review-questions.md).

## Programming exercises

| # | Task | Files | Notes |
|---|------|-------|-------|
| 1 | Compute xⁿ recursively in logarithmic time by squaring the power for half the exponent. | `ex01.c` | Reads x and n and also prints the number of recursive calls (5 calls for n = 10, 21 for n = 1000000). Negative exponents are accepted. |
| 2 | Sort an integer array with insertion sort and argue informally that its worst case is quadratic. | `ex02.c`, `ex02.md` | Traces the chapter's eight-element example cycle by cycle, then checks 1000 random arrays. The argument is in the `.md` file. |
| 3 | Time `SortIntegerArray` (a selection sort) on random arrays and print a table of running times for a fixed list of sizes. | `ex03.c` | Each size is sorted repeatedly until 0.2 s have elapsed and the average is reported; the time spent copying the data is subtracted. Takes a few seconds. Times are machine dependent; five decimals are shown because current machines sort 10 elements in well under a microsecond. |
| 4 | Sort values restricted to 0..9999 in linear time, measure it as in exercise 3, and explain the poor results for small arrays. | `ex04.c`, `ex04.md` | Counting sort. The table goes up to N = 100000 to make the linear growth visible. Measured results and the explanation are in the `.md` file. |
| 5 | Rewrite merge sort so that the whole recursive process uses only one temporary array of size N. | `ex05.c` | `SortIntegerArray` is a wrapper that allocates the temporary array once; the recursive function `SortRange` and the merging function allocate nothing. Checked on 1000 random arrays. |
| 6 | Tabulate the average number of comparisons made by linear search and by binary search when looking up a random key in a sorted integer array. | `ex06.c` | 1000 trials per size; the key is always present. One examination of an array element counts as one comparison. Results are close to N/2 and log₂N - 1. |
| 7 | Make Quicksort's `Partition` use the median of the first, middle and last elements as its pivot. | `ex07.c` | `Partition` puts the three elements in order and then moves their median to the front of the range it is partitioning. The Quicksort is written for this repository (recursion on index ranges, elements moved into a free slot rather than exchanged in pairs). Checked on 1000 random arrays (half with many duplicates); also prints the number of comparisons with the pivot for random, sorted and reversed arrays of 20000 elements (about 285000, 247248 and 335014), all of the order of N log N. An array of identical values is still a quadratic case for this partitioning scheme. |
| 8 | Combine Quicksort with selection sort below a crossover size, and find the best crossover point experimentally. | `ex08.c` | Checks correctness for several crossover values, then times sorting 10000 random integers for crossover 2 to 40 and reports the best. On the development machine (gcc 15, no optimization) the best value changed from run to run (4, 8 and 10 in three runs): from 2 to about 15 the differences are below the noise, and larger values were steadily slower: there is essentially no useful crossover point there, the situation described in the book's footnote. Takes about 20 seconds. |
| 9 | Run a Quicksort that leaves subarrays below a threshold unsorted, then finish with one insertion sort pass over the entire array. | `ex09.c` | Same test and timing layout as exercise 8, for thresholds 2 to 40. On the development machine the times were nearly flat over the whole range (about 0.43 to 0.56 msec for 10000 elements). Takes about 20 seconds. |
| 10 | Prove from the definition of big-O that 15ƒ(N) + 6g(N) is O(g(N)) when ƒ is always below g. | `ex10.md` | Proof only. |
| 11 | Prove from the definition of big-O that N² is O(2^N). | `ex11.md` | Proof only (C = 1, N₀ = 4, with an induction). |
| 12 | Prove four summation formulas (odd numbers, squares, cubes, powers of two) by induction. | `ex12.md` | Proofs only, parts a to d. |
| 13 | Compute Fibonacci numbers in logarithmic time from the golden-ratio formula, check it, and prove the exact closed form by induction. | `ex13.c`, `ex13.md` | Compared with the iterative version for n = 0..46 (everything that fits in a 32-bit `int`): no mismatches. The proof is in the `.md` file. |
| 14 | Find the value that fills more than half of an array, in linear time, with constant extra space and without modifying the array. | `ex14.c` | Two passes: pairing-off vote, then a count to confirm. `NoMajorityElement` is -1, so the elements must be nonnegative. Self-test against a quadratic version on 20000 random arrays, then reads values from the user (end with -1). |

## How to build and run

The book library in `../cslib` must be built first (the Makefile does it if
needed).

    make            # builds every program of the chapter
    make ex03       # builds one program
    ./ex03
    make clean

Only `ex01` and `ex14` read input; the others run on their own. For
example:

    printf '2\n10\n' | ./ex01
    printf '3\n3\n4\n3\n-1\n' | ./ex14
