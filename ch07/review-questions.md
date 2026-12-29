# Chapter 7 - Algorithmic Analysis: review questions

1. **Recursive vs. iterative Fibonacci.** No. The inefficiency belongs to
   that particular recursive formulation, which recomputes the same
   subproblems over and over; it is not a property of recursion. A recursive
   implementation can be just as efficient as an iterative one (the
   additive-sequence version of `Fib` runs in linear time), and some of the
   most efficient algorithms known, such as merge sort and Quicksort, are
   recursive.

2. **The sorting problem.** Rearranging the elements of an array (or other
   sequence) so that they appear in a defined order, for example integers in
   ascending order.

3. **Checking `lh != rh` before the exchange.** The test would be executed
   on every cycle of the outer loop, but it saves work only on the few
   cycles in which the smallest remaining value is already in place. For a
   typical array the total cost of the N extra tests is larger than the
   cost of the few unnecessary exchanges they avoid.

4. **250 values in 50 msec; 1000 values?** Selection sort is O(N²). The
   array is 4 times larger, so the time grows by a factor of about 4² = 16:
   roughly 800 milliseconds.

5. **Closed form of N + (N-1) + ... + 2 + 1.** N (N + 1) / 2, which is the
   same as (N² + N) / 2.

6. **Computational complexity.** A qualitative measure of how the running
   time (or other resource) required by an algorithm grows as the size of
   the problem, N, grows. It describes the shape of the relationship between
   problem size and cost, not the actual time on a particular machine.

7. **Big-O invented for computational complexity?** False. The notation
   comes from mathematics: it was introduced by the German mathematician
   Paul Bachmann in 1892, long before computers existed, to describe the
   approximate behaviour of functions. Computer science adopted it later.

8. **Two simplification rules.** (a) Drop every term whose contribution
   becomes insignificant as N grows large, keeping only the fastest-growing
   term. (b) Drop any constant factors.

9. **O((N² + N) / 2).** It is technically correct, since that expression is
   a valid bound on the running time. What is wrong is that it defeats the
   purpose of big-O, which is to give a simple qualitative description; the
   lower-order term and the constant factor add nothing and should be
   removed, leaving O(N²).

10. **O(N³).** Also technically correct: big-O gives an upper bound, and
    anything that is O(N²) is also O(N³). But the statement is misleading
    because the bound is much looser than necessary; one should give the
    smallest bound that holds, O(N²).

11. **Base of the logarithm.** Logarithms in different bases differ only by
    a constant factor (log_a N = log_b N / log_b a), and constant factors
    are ignored in big-O notation, so the base makes no difference.

12. **`Mystery1`.** O(N²). The inner loop runs i times for i from 0 to
    n - 1, a total of n (n - 1) / 2 iterations.

13. **`Mystery2`.** O(1), constant time. The outer loop runs 10 times and
    the inner loop at most 9 times, whatever the value of n (45 iterations
    in all); n is used only as a multiplier.

14. **Worst case vs. average case.** Worst-case complexity describes the
    running time on the least favourable input of a given size, so it is an
    upper bound that holds for every input. Average-case complexity
    describes the running time averaged over all possible inputs of that
    size. The average case is generally much harder to compute, because it
    requires reasoning about the distribution of the inputs.

15. **Formal definition of big-O.** t(N) = O(ƒ(N)) means that there exist
    constants N₀ and C > 0 such that, for every N >= N₀,
    t(N) <= C × ƒ(N).

16. **Why `Merge` is linear.** Each cycle of each of its loops moves exactly
    one element from one of the two input arrays into the result array and
    does a constant amount of work to do so. No element is moved more than
    once, so the total number of cycles is n1 + n2, the size of the result.
    The running time is therefore proportional to the number of elements
    merged.

17. **Reversing the last two lines of `Merge`.** It would make no
    difference. The main loop ends only when one of the two arrays has been
    used up, so at most one of the two `while` loops has anything to copy;
    the other one finds its condition false immediately. The order in which
    the two are written is irrelevant.

18. **Seven complexity classes.** Constant O(1), logarithmic O(log N),
    linear O(N), N log N O(N log N), quadratic O(N²), cubic O(N³), and
    exponential O(2^N).

19. **Polynomial algorithm.** An algorithm whose complexity is O(N^k) for
    some constant k, that is, whose running time is bounded by a polynomial
    in the size of the problem.

20. **Tractable vs. intractable.** A problem is considered tractable if it
    can be solved by an algorithm that runs in polynomial time, and
    intractable if no polynomial-time algorithm for it exists.

21. **After the partitioning step.** The pivot is in its final position, at
    the boundary; every element to the left of the boundary is smaller than
    the pivot; and every element to the right of the boundary is at least
    as large as the pivot.

22. **Complexity of Quicksort.** Worst case O(N²); average case O(N log N).

23. **Two steps of a proof by induction.** (a) The base case: show that the
    property holds for the starting value of N (usually 0 or 1). (b) The
    inductive step: assume that the property holds for some value N (the
    inductive hypothesis) and show that it must then hold for N + 1.

24. **Recursion and induction.** They are the same idea applied to
    different ends. Both have a simple case that is settled directly and a
    general case that is handled by assuming that the smaller case already
    works: recursion makes the "recursive leap of faith" that the call on a
    smaller problem returns the right answer, and induction assumes the
    inductive hypothesis for N in order to establish N + 1. Induction builds
    upward from the base case, while recursion works downward from the
    large problem to the simple cases; and induction is the natural tool
    for proving that a recursive function is correct or for analysing its
    running time.
