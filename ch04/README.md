# Chapter 4 – Introduction to Recursion

Answers to the review questions are in [review-questions.md](review-questions.md).

| # | Task | File | Notes |
|---|------|------|-------|
| 1 | Count the balls in a square pyramid of a given height with a function `Cannonball` that uses recursion only. | [ex01.c](ex01.c) | Reads the height. Tested with 0, 1, 2, 3, 10 (0, 1, 5, 14, 385) and a negative height (error message). |
| 2 | Recursive `RaiseIntToPower(n, k)` computing n to the power k. | [ex02.c](ex02.c) | Reads n and k. Tested with 2^10, (-3)^3, 0^0 and a negative exponent (rejected). No overflow check: the result must fit in a 32-bit `int`. |
| 3 | Recursive `GCD(x, y)` based on Euclid's rule. | [ex03.c](ex03.c) | Reads x and y. Tested with (48, 18), (18, 48), (17, 5), (1071, 462), equal values and zeros. `GCD(x, 0)` returns x, a case added to avoid a division by zero. |
| 4 | `Fib(n)` written with a loop instead of recursion. | [ex04.c](ex04.c) | No input; lists Fib(0) to Fib(20), checked against the known sequence. |
| 5 | `CountFib1` and `CountFib2` count the function calls made by the two recursive Fibonacci strategies of the chapter; the program prints the comparison table for n = 0..15. | [ex05.c](ex05.c) | No input. Output compared with the table in the book: identical values. The Fib2 column counts the wrapper call plus the calls to `AdditiveSequence`. |
| 6 | Recursive `DigitSum(n)` adding the decimal digits of a nonnegative integer. | [ex06.c](ex06.c) | Reads n. Tested with 1729 (19), 0, 9, 1000, 2147483647 (46). |
| 7 | `DigitalRoot(n)`: sum the digits repeatedly until one digit is left, with no loops anywhere. | [ex07.c](ex07.c) | Reads n. Tested with 1729 (1), 0, 9, 1000, 2147483647 (1). |
| 8 | `Combinations(n, k)` computed from Pascal's Triangle: additions only, no loops, no factorials. | [ex08.c](ex08.c) | Reads n and k, then also prints the first 10 rows of the triangle (the loops are in the display code only). Tested with C(6, 2) = 15 and with k > n (rejected). Exponential time: keep n small (below about 30). |
| 9 | Recursive `string Reverse(string str)`. | [ex09.c](ex09.c) | Prints `Reverse("program")`, then reverses a line read from the user. Tested with a sentence, a single character and the empty line. |
| 10 | Recursive integer-to-string conversion using only `strlib.h` functions (no `sprintf`, no loops). | [ex10.c](ex10.c) | The function is named `RecIntegerToString` because the library linked with the program already defines `IntegerToString`. Self-check against the library version for 0, 7, 1729, -42, 1000000, `INT_MAX`, `INT_MIN`; then converts a number read from the user. |
| 11 | Recursive binary search `FindStringInSortedArray(key, array, n)` without a helper function, passing sub-arrays by pointer arithmetic. | [ex11.c](ex11.c) | Built-in sorted array of 12 names. A self-test looks up every element, missing keys before and after all elements, and every prefix length from 0 to 12; then keys are read from the user until a blank line. Comparison is case-sensitive. |

## How to build and run

The book library must be built first (`make` in `../cslib`; the chapter Makefile does it when needed).

```
make            # builds ex01 ... ex11
make ex05       # builds one program
./ex05
make clean
```

All programs read from standard input, so input can also be piped: `printf '6\n2\n' | ./ex08`.
