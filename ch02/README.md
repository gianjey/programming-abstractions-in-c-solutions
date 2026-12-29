# Chapter 2 – Data Types in C

Answers to the review questions are in [review-questions.md](review-questions.md).

## Programming exercises

| # | Task | Files | Notes |
|---|------|-------|-------|
| 1 | An enumeration `weekdayT` for the days of the week, with `NextDay`, `PreviousDay` and `IncrementDay(startDay, delta)`, the last of which must also work for negative deltas. | `ex01.c` | Prints the day before and after each weekday, then asks for a start day (0 = Sunday … 6 = Saturday) and a delta until a negative day is entered. Checked Thursday + 4 = Monday, negative deltas and deltas larger than a week. |
| 2 | Surface area and volume of a cylinder from height and radius; `main` is three calls (read, compute, display) that exchange data by reference. | `ex02.c` | Uses the book's formulas A = 2πhr (lateral surface) and V = πhr². Negative dimensions are an error. |
| 3 | The gymnastics scoring program changed so that the highest and the lowest score are dropped before averaging. | `ex03.c` | Written for this repository (its own functions and a record for the panel of judges); only the dialogue follows the sample run of the book's `gymjudge.c`. Needs 3 to 100 judges; scores must be between 0 and 10. Only one copy of a repeated extreme is dropped. |
| 4 | Predicate `IsSorted(array, n)`: is an integer array in nondecreasing order? | `ex04.c` | Test program reads integers up to the sentinel `-1` (at most 100). Checked sorted, unsorted, repeated values, one element, empty. |
| 5 | List of the primes from 2 to 1000 found with the sieve of Eratosthenes. | `ex05.c` | No input. Prints 168 primes, ten per line. |
| 6 | Sideways histogram of a list of integers, one line per range 0–9, 10–19, …, 90–99, 100. | `ex06.c` | Values 0–100 read up to the sentinel `-1` (at most 1000); out-of-range values are asked again. Output matches the book's sample run. |
| 7 | The same histogram drawn upright, with the columns of asterisks above a line of labels. | `ex07.c` | Same input as exercise 6. Each asterisk stands above the last digit of its label. |
| 8 | `RemoveZeroElements(array, n)`: delete the zeros from an integer array in place and return the new effective size. | `ex08.c` | Test program reads integers up to the sentinel `-1` and shows the array before and after. Checked with the book's 13-element example (8 remain), all zeros, empty. |
| 9 | `InitCheckerboard` and `DisplayCheckerboard` for an 8 × 8 character array holding the starting position of checkers. | `ex09.c` | No input. `b`/`r` are the checkers, `-` an empty dark square, a blank a light square. |
| 10 | One function that returns both the smallest and the largest value of an array of `double`. | `ex10.c` | Prototype: `void FindRange(double array[], int n, double *pMin, double *pMax)`. Values are read up to the sentinel `-1` (at most 100); an empty list is an error. Reproduces the book's sample run (54-86). |
| 11 | `IndexArray(n)`: a dynamically allocated array of `n` integers, each equal to its index. | `ex11.c` | Test program asks for `n` and prints the array. A negative `n` is an error. |
| 12 | Type `payrollT` (pointer to a record with the employee count and a dynamic array of `employeeT`) and `GetPayroll`, which reads the employees from the user. | `ex12.c` | After the dialogue of the book's sample run, the program prints the stored data to show the structure is complete. |
| 13 | Weekly payroll listing: name, gross pay, tax and net pay per employee; tax is 25 % of the salary less $1 per exemption (not below zero). | `ex13.c` | Contains its own copy of the types and of `GetPayroll` from exercise 12. Reproduces the book's sample listing. |
| 14 | Data structures for a library catalog of up to 1000 books (`libraryT`) and `SearchBySubject`, which lists title, first author and catalog number of the books under a subject heading. | `ex14.c`, `books.txt` | Loads `books.txt` from the current directory (format described at the top of `ex14.c`), then asks for subjects until a blank line. The comparison ignores case. The database is passed to `SearchBySubject` by address. |
| 15 | `int *GetDynamicIntegerArray(int sentinel, int *pN)`: read integers into a heap array that grows as needed. | `ex15.c` | Starts with 4 elements and doubles when full. Checked with 0, 4, 10 and 1000 values. |
| 16 | `myalloc(nBytes)`: a replacement for `malloc` that hands out consecutive pieces of a large global array and never frees them. | `ex16.c` | No input. The pool is 10000 bytes; block sizes are rounded up so every block is properly aligned; `NULL` is returned when the pool is exhausted. |

## How to build and run

The book library must be built first (`make` in `../cslib`, or let this
Makefile do it). Then, in this folder:

```
make            # builds every program
make ex05       # builds one program
./ex05
make clean
```

Programs that read data take it from the keyboard, so input can also be piped
in, for example:

```
printf '100\n95\n47\n-1\n' | ./ex06
```

Run `ex14` from this folder so that it finds `books.txt`.
