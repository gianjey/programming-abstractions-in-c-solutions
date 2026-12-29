# Chapter 1 — An Overview of ANSI C

Answers to the review questions are in [review-questions.md](review-questions.md).

## Programming exercises

| # | Task | File | Notes |
|---|------|------|-------|
| 1 | Convert a temperature typed by the user from Celsius to Fahrenheit. | [ex01.c](ex01.c) | Tested with 100 (212), -40 (-40), 37.5 (99.5) and a non-numeric line (the library asks again). |
| 2 | Convert a length in meters to whole feet plus inches. | [ex02.c](ex02.c) | Inches are shown with two decimals; the total is rounded to hundredths of an inch before it is split, so the inches shown never reach 12. Tested with 1 (3 ft 3.37 in), 0.3048 (1 ft 0.00 in), 1.8288, 100, 0; a negative length is rejected. |
| 3 | Add up the integers from 1 to 100 with a loop. | [ex03.c](ex03.c) | No input. Prints 5050. |
| 4 | Read N and print the sum of the first N odd numbers. | [ex04.c](ex04.c) | Tested with 4 (16), 1 (1), 100 (10000); N ≤ 0 is rejected. The result is N², so with a 32-bit `long` N must not exceed 46340. |
| 5 | Read integers until a 0 is entered and report the largest one. | [ex05.c](ex05.c) | Tested with the book's sample run (42), with a list of negative numbers (-2) and with an empty list (a message is printed). |
| 6 | Print the number obtained by writing the digits of a positive integer backwards. | [ex06.c](ex06.c) | Uses `long`. Tested with 123456789 (987654321), 120 (21), 7; 0 is rejected. The reversal of a ten-digit number may overflow a 32-bit `long`. |
| 7 | Write the predicate `IsPerfect` and use it to list the perfect numbers from 1 to 9999. | [ex07.c](ex07.c) | No input. Prints 6, 28, 496, 8128. |
| 8 | Print the prime factorization of a number in the form `2 * 2 * 3 * 5`. | [ex08.c](ex08.c) | Tested with 60, 2, 97, 1024, 2147483647 (prime) and 2147395600; numbers below 2 are rejected. |
| 9 | Write `Round(x)`, which rounds a floating-point value to the nearest integer, and a program that tests it. | [ex09.c](ex09.c) | Prints a fixed table of positive and negative cases (including the .5 cases, which round away from zero), then rounds values typed by the user until 0 is entered. |
| 10 | Approximate π with the first 10,000 terms of Leibniz's series. | [ex10.c](ex10.c) | No input. Prints 3.1414926536. |
| 11 | Approximate π as the area of a quarter circle of radius 2 cut into 100 rectangles. | [ex11.c](ex11.c) | No input. Prints 3.1419368579. Needs the math library (`sqrt`). |
| 12 | Read integers and write each of them in English words, stopping at a negative number. | [ex12.c](ex12.c) | Handles 0 to 999,999; larger values get an error message and the program goes on. Tested with the book's sample run and with 10, 19, 20, 99, 100, 101, 110, 999, 1000, 1010, 70015, 100000, 500300, 999999, 1000000. |

The programs that read from the keyboard use the book's `simpio` library, which
keeps asking until it gets a line; if you feed them input from a file or a pipe,
make sure the input contains every value the program asks for.

## How to build and run

The book library must be built first (`make` in `../cslib`; the chapter Makefile
does it when needed). Then, in this folder:

```
make            # builds every program
make ex12       # builds one program
./ex12
make clean
```
