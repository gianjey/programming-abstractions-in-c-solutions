# Chapter 12 — Recursive Lists

Answers to the review questions are in [review-questions.md](review-questions.md).

## Shared modules

The exercises of this chapter are clients of the two abstractions presented in the text. The interfaces are those of the book; the implementations were written for this repository, so the chapter does not depend on any other folder.

| Files | Contents |
|-------|----------|
| [list.h](list.h), [list.c](list.c) | The immutable list of Figure 12-1 (`ListCons`, `ListHead`, `ListTail`), with `void *` elements. Used by exercises 1–6. |
| [strlist.h](strlist.h), [strlist.c](strlist.c) | Client-level functions for lists of strings: `GetList` (the solution of exercise 2) and `DisplayStringList`. Used by exercises 1–6 to read and show their test data. |
| [scanadt.h](scanadt.h), [scanadt.c](scanadt.c) | A token scanner with the interface of Chapter 8, needed by `GetList`. |
| [bigint.h](bigint.h), [bigint.c](bigint.c) | The arbitrary-precision package of Figure 12-3 (nonnegative integers, one digit per cell). Used by exercises 9 and 10. |

## Programming exercises

| # | Task | File | Notes |
|---|------|------|-------|
| 1 | Write a recursive `FindStringInList(id, list)` that gives the position of the first element equal to a string, or -1. | [ex01.c](ex01.c) | Reads a list, then the strings to look up (blank line to stop). Tested on `(Mercury Venus Earth Mars Venus)`: Mercury 0, Venus 1, Mars 3, Pluto -1; and on the empty list (-1). |
| 2 | Write `GetList()`, which reads from the user a list typed as tokens between parentheses, ignoring extra spaces. | [ex02.c](ex02.c) (test program), `GetList` in [strlist.c](strlist.c) | Tested with the book's sample run, with extra spaces, with one element and with `()` (which also ends the program). Malformed lines (no opening or closing parenthesis, text after the list, nested parentheses) stop the program with an error message. Tokens are those of the scanner, so punctuation marks become one-character elements. |
| 3 | Write a recursive `ReverseList(list)` that returns a new list with the elements in the opposite order. | [ex03.c](ex03.c) | Linear time, using an accumulating helper. Tested with lists of 4, 1 and 0 elements; the original list is displayed again to show it is unchanged. Enter `()` to stop. |
| 4 | Write a recursive `SortStringList(list)` that returns a new list with the strings in lexicographic order. | [ex04.c](ex04.c) | Recursive insertion sort; the order is that of `StringCompare` (upper case before lower case). Tested with duplicates, mixed case, 2, 1 and 0 elements. Enter `()` to stop. |
| 5 | Define the function type `listFnT` and write a recursive `MapList(fn, list, clientData)` that calls a function on every element. | [ex05.c](ex05.c) | `listFnT` is `void (*)(listElementT, void *)`. The test maps three callbacks over a list of strings (print with a prefix, count, find the longest), each with a different kind of client data. Tested with a 5-element list and with the empty list. |
| 6 | Write a recursive `ExpandList(list)` that turns a list of lists into one list with all the elements of the sublists in order. | [ex06.c](ex06.c) | Reads the sublists one per line until `(end)`. Tested with the book's example `(A B) (C) (D E)` → `(A B C D E)`, with empty sublists and with no sublists at all. |
| 7 | Implement `clstring.h`, a string package built on lists of characters: length, concatenation, substring, i-th character, character to string, comparison, and conversion from and to C strings. | [ex07/](ex07/): [clstring.h](ex07/clstring.h), [clstring.c](ex07/clstring.c), [list.h](ex07/list.h), [list.c](ex07/list.c), [ex07.c](ex07/ex07.c) | This folder has its own `list.h`, with `char` elements. The test program reads two strings and two indexes and prints each result beside that of the `strlib.h` function it imitates; the two agreed in all the cases tried (ordinary, out-of-range and reversed substring limits, empty string, equal prefixes). `CListIthChar` calls `Error` for an index out of range, so the test does not call it then. |
| 8 | Write `CListAcronym(s)`, which builds the string of the first letters of the words of a character list, using only the functions of `clstring.h`. | [ex08/ex08.c](ex08/ex08.c) | Compiled with the `clstring` module in `ex07/`. Tested with multi-word phrases (`North Atlantic Treaty Organization` → `NATO`), one word and one-letter words. Assumes, as the exercise allows, single spaces between words and none at the ends. |
| 9 | Use `bigint.h` to print the powers of two from 2⁰ to 2⁹⁹. | [ex09.c](ex09.c) | No input. All 100 lines were compared with values computed in Python; the last five are those shown in the book. |
| 10 | Write `BigIntWithCommas(n)`, which returns the digits of a big integer with commas between groups of three. | [ex10.c](ex10.c) | Written as a client of `bigint.h`. Tested with the book's example (`12,345,678,987,654,321`), with 0, 7, 999, 1000, 123456, 1234567, and with the factorials from 1! to 25!, checked against Python. Blank line to end the input. |
| 11 | Rewrite `bigint.c` so that each list cell holds three decimal digits (a number from 0 to 999) instead of one. | [ex11/](ex11/): [bigint.c](ex11/bigint.c), [bigint.h](ex11/bigint.h), [ex11.c](ex11/ex11.c) | Same interface as the book. The test program prints sum and product of pairs of numbers and then 0! to 30!; 308 pairs (random numbers of up to 60 digits, powers of ten, numbers made of nines, zero) and the factorials were compared with Python. |
| 12 | Extend the big-integer interface and implementation to negative numbers and add subtraction. | [ex12/](ex12/): [bigint.h](ex12/bigint.h), [bigint.c](ex12/bigint.c), [ex12.c](ex12/ex12.c) | A value is a sign plus a list of digits; zero is always positive. Adds `SubtractBigInt`; `StringToBigInt` accepts an optional sign and `NewBigInt` any `int`, including `INT_MIN`. Sum, both differences and product of 813 pairs with all sign combinations were compared with Python. |
| 13 | Add `CompareBigInt(n1, n2)`, which returns -1, 0 or +1, to the signed package. | [ex13/](ex13/): [bigint.h](ex13/bigint.h), [bigint.c](ex13/bigint.c), [ex13.c](ex13/ex13.c) | The package of exercise 12 plus the comparison. Tested on the same 813 pairs (in both directions and each number with itself), which include equal numbers, numbers differing by 1 or 2, opposite numbers and zero. |
| 14 | Add `DivideBigInt(n1, n2)`, the quotient of two big integers, using a recursive formulation of long division. | [ex14/](ex14/): [bigint.h](ex14/bigint.h), [bigint.c](ex14/bigint.c), [ex14.c](ex14/ex14.c) | The package of exercise 13 plus the division. The quotient is truncated toward zero, as with `/` in C; dividing by zero is an error (the test program checks for it first). The recursion is explained in the comment of `DivideDigits`. Quotients and remainders of the 813 pairs (exact multiples and multiples ±1 among them) were compared with Python. |

The interactive programs read their numbers or lists until a blank line (or `()` where noted); they do not handle end of file, like the programs of the book.

## How to build and run

The book library must be built first (`make -C ../cslib`, done automatically if it is missing). Then, in this folder:

```
make            # builds every program
make ex04       # builds one program
make ex14/ex14  # the programs of exercises 7, 8, 11-14 are built inside their folders
./ex04
./ex14/ex14
make clean
```

On Windows with MinGW use `mingw32-make`; the executables get the `.exe` suffix.
