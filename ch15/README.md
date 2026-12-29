# Chapter 15 — Sets

Answers to the review questions are in [review-questions.md](review-questions.md).

## Shared code: `setlib/`

Most exercises of this chapter are clients or variants of the set package that the chapter develops. The chapter folder is self-contained, so the packages the exercises rely on are implemented here, in `setlib/`. The interfaces (the `.h` files) have the names and prototypes used by the book, because the exercises depend on them; the implementations (the `.c` files) were written for this repository and are not the book's listings:

| File | Contents |
|------|----------|
| `set.h`, `set.c` | The set abstraction (`setADT`, integer sets and pointer sets), layered on binary search trees and prepared for iteration. Union, intersection, difference and the subset test are walks of the tree of one operand. |
| `iterator.h`, `itertype.h`, `iterator.c` | The polymorphic iterator: `NewIterator`, `StepIterator`, `FreeIterator` for clients, and the tools for defining collection types. An iterator keeps its copy of the elements in one growing array (sorted by binary insertion when a comparison function is given), not in the linked list the chapter describes. |
| `bst.h`, `bst.c` | The binary search tree interface of Chapter 13. The tree is kept balanced (AVL), so that copying a set in sorted order does not degenerate into a list. |
| `cmpfn.h`, `cmpfn.c` | The comparison-function type and the standard comparison functions. |
| `scanadt.h`, `scanadt.c` | The token scanner interface of Chapter 8 (with `SaveToken`). |
| `settest.h`, `settest.c` | A test suite that uses only `set.h` and `iterator.h`; it is run on all three implementations of sets in this chapter. `testset.c` runs it on `setlib/set.c`. |

## Programming exercises

| # | Task | Files | Notes |
|---|------|-------|-------|
| 1 | Input and output of integer sets in brace notation: `GetIntSet` reads a line such as `{3, 1, 2}` (any spacing), `PrintIntSet` displays a set. | `ex01.c` | The test program echoes each set until a blank line is entered. Negative elements are accepted; a malformed line is explained and asked again. Tested with valid sets, `{}`, duplicates and eight malformed lines. |
| 2 | The same pair of functions for sets of strings (`GetStringSet`, `PrintStringSet`), and a program that reads two sets and shows their union, intersection and difference. | `ex02.c` | Each element is one scanner token. Reproduces the sample run of the book. |
| 3 | `PrimeSet(max)`: the set of primes from 2 to `max`, where each candidate is tested only against primes already in the set, up to its square root. | `ex03.c` | Asks for the limit. Checked for limits below 2, small limits, and by the number of primes up to 20 000 (2262) and 200 000 (17 984). |
| 4 | A second implementation of the unchanged `set.h` interface that stores a set as a sorted linked list. | `ex04/set.c`, `ex04/ex04.c` | Union, intersection, difference, equality and subset are single merge-style passes over the two lists. Passes the whole `setlib/settest.c` suite. Program name: `ex04prog`. |
| 5 | `SetCompare(s1, s2)`, which orders two sets first by size and then element by element, and `SetCmpFn`, the same thing as a comparison function. | `ex05/setcmp.h`, `ex05/setcmp.c`, `ex05/ex05.c` | Tested with the examples of the book, string sets, empty sets, sets of different classes (error) and a set of sets. Program name: `ex05prog`. |
| 6 | `PowerSet(s)`: the set of all subsets of `s`, as a pointer set whose elements are sets. | `ex06.c` (uses `ex05/setcmp.c`) | Works for both classes. Reproduces the book's example for {a, b, c}; also tested on integer sets of 0–4 and 12 elements (4096 subsets) and on a power set of a power set. |
| 7 | `AddArrayToSet(set, array, n)`: adds the first `n` array elements to a set of either class. | `ex07.c` | The array must be an `int` array for an integer set and an array of pointers for a pointer set. Tested with the book's `articleSet` example, an integer array with duplicates and `n` = 0. |
| 8 | The symbol table of Chapter 11 rewritten as a collection type, so that the general iterator of this chapter steps through its keys. | `ex08/symtab.h`, `ex08/symtab.c`, `ex08/ex08.c` | Hash table that grows with the number of keys; the keys are delivered in alphabetical order. The test iterates over a table and over a set with the same functions and checks that `NewIterator` rejects a non-collection. Program name: `ex08prog`. |
| 9 | The `ref.h` package (Chapter 8, exercise 6) reimplemented, with the same interface, so that each reference carries a password and a type code that are checked when it is dereferenced. | `ex09/ref.h`, `ex09/ref.c`, `ex09/ex09.c` | The test stores and reads back every type, then shows the errors for a wrong type, a pointer not created by the package and `NULL`. Program name: `ex09prog`. |
| 10 | Reads two strings of 16 binary digits, converts them to `unsigned` values `x` and `y`, and prints `x & y`, `x \| y`, `x ^ y`, `~y` and `x & ~y` in binary. | `ex10.c` | Reproduces the sample run of the book. Input that is not exactly 16 zeros and ones is asked again. |
| 11 | A simplified `ctype.h` (`isdigit`, `islower`, `isupper`, `isalpha`, `isalnum`) built on a 256-entry table of property bits; every function is one table lookup and one `&`. | `ex11/ctype.h`, `ex11/ctype.c`, `ex11/ex11.c` | Assumes ASCII; accepts `EOF` like the standard functions. The test checks all five functions for every code from −1 to 255. The functions have the standard names and replace the library ones in a program linked with `ctype.c`. Program name: `ex11prog`. |
| 12 | `CVectorIntersection` and `CVectorDifference` for packed characteristic vectors, modelled on `CVectorUnion`. | `ex12/cvector.h`, `ex12/cvector.c`, `ex12/ex12.c` | The file contains a complete `cVectorADT` package (range 0–255) with the interface the chapter describes. Tested on a fixed example and bit by bit on 500 pairs of random sets. Program name: `ex12prog`. |
| 13 | A hybrid implementation of `set.h`: an integer set is a 256-bit characteristic vector until an element outside [0, 255] is added, when it silently becomes a binary search tree. | `ex13/set.c`, `ex13/setpriv.h`, `ex13/ex13.c` (uses `ex12/cvector.c`, `setlib/bst.c`) | Two vector sets are combined a word at a time; mixed representations go through the general path. Passes the `setlib/settest.c` suite; `setpriv.h` exposes the current representation to the test program only. Program name: `ex13prog`. |
| 14 | The expression interpreter of Chapter 14 extended with sets of integers: `{…}` literals whose elements are expressions, and `+`, `*`, `-` as union, intersection and difference. | `ex14/interp.c`, `ex14/exp.h`, `ex14/exp.c`, `ex14/parser.h`, `ex14/parser.c`, `ex14/eval.h`, `ex14/eval.c` (uses `ex08/symtab.c`) | Reproduces the sample run of the book. The interfaces `exp.h`, `parser.h` and `eval.h` are those of Chapter 14 extended for sets; the parser and the evaluator are driven by tables of operators. Integer arithmetic still works; mixing an integer with a set, `/` on sets and syntax errors are reported and the loop continues. Also accepts a unary minus and right-associative `=`. Type `quit` to leave. Program name: `ex14prog`. |

The exercises that live in a folder are built as `exNNprog`, because a program cannot have the same name as its folder.

## How to build and run

The book library must be built first (`make` in `../cslib`, or let the chapter Makefile do it).

```sh
make            # builds every program of the chapter
make ex02       # builds one program
./ex02          # run it (ex02.exe on Windows)
make clean
```

Programs that read from the keyboard can be fed from a pipe, for example:

```sh
printf '{a, b, c}\n{b, a, d}\n' | ./ex02
printf '0000000000101010\n0000000000011011\n' | ./ex10
printf 'odds = {9, 7, 5, 3, 1}\nevens = {0, 2, 2 * 2}\nodds + evens\nquit\n' | ./ex14prog
```

The test programs (`testset`, `ex04prog`, `ex05prog`, `ex08prog`, `ex09prog`, `ex11prog`, `ex12prog`, `ex13prog`) take no input; those that count failures exit with a nonzero status if a check fails.
