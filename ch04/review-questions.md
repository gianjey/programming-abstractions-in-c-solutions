# Chapter 4 – Introduction to Recursion: review questions

1. **Recursive / iterative.** A recursive solution solves a problem by reducing it to smaller instances of the same problem, so a recursive function calls itself (directly or through other functions). An iterative solution repeats a group of statements with a loop (`for`, `while`). A function can use both: for example a recursive function whose body contains a loop that makes one recursive call per cycle.

2. **Recursion vs. stepwise refinement.** Both break a problem into subproblems. In stepwise refinement the subproblems are different in kind from the original and are solved by different functions; in recursion the subproblems have the same form as the original, differing only in size, and are solved by the same function.

3. **`n <= 100`.** Dividing the target by 10 does not necessarily produce exactly 100 at some level (starting from 5000 the amounts are 500 and then 50). A test for equality would miss the simple case and the recursion would go on forever; `<=` catches every amount small enough for a single donor.

4. **Recursive paradigm.**

   ```
   if (test for simple case) {
       compute a simple solution without using recursion
   } else {
       break the problem into subproblems of the same form
       solve each subproblem by calling this function recursively
       reassemble the partial solutions into a solution for the whole
   }
   ```

5. **Two properties.** (a) There must be simple cases whose answer can be found directly. (b) Every other instance must be decomposable into one or more smaller instances of the same form, so that repeated decomposition eventually reaches the simple cases.

6. **Divide and conquer.** A recursive solution divides a hard problem into smaller, easier subproblems, and by solving ("conquering") each of them obtains the solution of the whole.

7. **Recursive leap of faith.** It is the assumption that every recursive call on a simpler instance returns the correct answer, without tracing how it does so. It matters because it lets you check a recursive function by looking at a single level of decomposition (simple cases right, decomposition right, subproblems simpler); trying to follow all the calls makes anything beyond trivial examples impossible to understand.

8. **Trace of `Fib(4)`.** Each line is a stack frame; indentation shows the frame it was created from. A frame stays on the stack until its two calls have returned.

   ```
   main calls Fib(4)                      frame n = 4
     Fib(4): n >= 2, calls Fib(3)         frame n = 3
       Fib(3) calls Fib(2)                frame n = 2
         Fib(2) calls Fib(1)              frame n = 1 -> returns 1
         Fib(2) calls Fib(0)              frame n = 0 -> returns 0
         Fib(2) returns 1 + 0 = 1
       Fib(3) calls Fib(1)                frame n = 1 -> returns 1
       Fib(3) returns 1 + 1 = 2
     Fib(4) calls Fib(2)                  frame n = 2
       Fib(2) calls Fib(1)                frame n = 1 -> returns 1
       Fib(2) calls Fib(0)                frame n = 0 -> returns 0
       Fib(2) returns 1 + 0 = 1
     Fib(4) returns 2 + 1 = 3
   ```

   Nine frames are created in all; at most four exist at the same time (n = 4, 3, 2 and 1 or 0), on top of the frame of `main`.

9. **Rabbits that stop after three litters.** A pair born in month *m* has litters in months *m*+2, *m*+3 and *m*+4 only (the pairs stop reproducing; they do not die). The pairs that reproduce in month *n* are therefore those born in months *n*−2, *n*−3 and *n*−4, which number t(n−2) − t(n−5), and the recurrence becomes

   t(n) = t(n−1) + t(n−2) − t(n−5)

   Since the relation now reaches back five terms, five simple cases are needed instead of two: t(0) = 0, t(1) = 1, t(2) = 1, t(3) = 2, t(4) = 3 (the same as the ordinary Fibonacci values, because no pair has yet stopped). The first difference is t(6) = 5 + 3 − 1 = 7 instead of 8.

10. **Calls to `Fib(1)`.** `Fib(n)` times for n ≥ 1 (and none for n = 0). The result is a sum of the values returned by the simple cases; `Fib(0)` contributes 0 and each call to `Fib(1)` contributes 1, so the number of calls to `Fib(1)` equals the result.

11. **`AdditiveSequence` without the `n == 1` test.** It still works. For n = 1 it makes one more call, `AdditiveSequence(0, t1, t0 + t1)`, which returns its second argument, i.e. t1, the correct answer. Every computation with n ≥ 1 therefore makes one extra call and computes one sum that is never used (the only risk being that this useless sum overflows near the limit of `int`). The check for n = 0 alone is enough because n decreases by one at a time and cannot skip it.

12. **Wrapper function.** A function that does nothing but call another function, usually after supplying or transforming some arguments. Recursive solutions often require a more general problem than the one the client poses (extra arguments such as the two starting terms, the limits of a range, a length): the general function does the recursion and the wrapper gives clients the simple interface they expect.

13. **Empty string in `IsPalindrome`.** Each call removes two characters, so a string of even length never reaches the one-character case: it goes from two characters to none. The empty string must therefore be a simple case even if no client ever passes it. If the function tested only for length 0, a one-character string would go on to the recursive step: the character is compared with itself and then the function is called on `SubString(str, 1, -1)`. As `SubString` in strlib returns the empty string when p2 < p1, the answer would still be correct, but only thanks to that convention and at the price of an extra call; with a decomposition that computes a length of −1 (as in the pointer version) a test for `len == 0` alone would never be satisfied and the function would fail.

14. **`CheckPalindrome(str + 1, len - 2)`.** It checks whether the interior of the string, i.e. what is left after dropping the first and the last character, is a palindrome. `str + 1` is the address of the second character, so it denotes the string that starts there, and `len - 2` is the number of characters of that string to consider. No new string is created: the same characters in memory are examined.

15. **Mutual recursion.** Recursion in which the function does not call itself directly: two or more functions call each other in a cycle (f calls g, which calls f).

16. **`IsEven`/`IsOdd` defined as each other's negation.** Any call recurses forever (in practice until the stack overflows): `IsEven(n)` calls `IsOdd(n)`, which calls `IsEven(n)` with the same argument, and so on. The definitions have no simple case at all, so the function does not begin by checking for simple cases; and the "decomposition" does not make the problem simpler, since the argument never changes.

17. **Second incorrect `IsEven`/`IsOdd`.** They fail whenever the answer should be `FALSE`. For example `IsOdd(0)` is not a simple case, so it calls `IsEven(n - 1)`, where `0 - 1` in unsigned arithmetic wraps around to the largest unsigned value; similarly `IsEven(1)` calls `IsOdd(0)`. From there the argument keeps decreasing by one, but `IsEven` always receives odd numbers and `IsOdd` even ones, so the tests `n == 0` in `IsEven` and `n == 1` in `IsOdd` never succeed and the recursion does not terminate. The pitfall is that the simplification process does not always reach the simple cases, because some possibilities were left out: `IsOdd` needs the simple case `n == 0` (returning `FALSE`), as in the book's correct version, where `IsOdd(n)` is defined as `!IsEven(n)`.
