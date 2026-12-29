# Chapter 11 – Symbol Tables

Answers to the review questions are in [review-questions.md](review-questions.md).

The exercises of this chapter modify or use the symbol table package that the chapter
develops. Every exercise that changes the package has a folder with its own `symtab.h` and
`symtab.c`; exercises 14 to 16, which are clients of the unmodified package, share the copies
in `lib/`:

| File | Contents |
|------|----------|
| `lib/symtab.h`, `lib/symtab.c` | Symbol table with string keys, implemented as a hash table with bucket chains (final interface of the chapter, including `MapSymbolTable`) |
| `lib/iterator.h`, `lib/iterator.c` | Iterator over the keys of a symbol table, in sorted order |
| `lib/scanadt.h`, `lib/scanadt.c` | Token scanner with the interface of Chapter 8 (only the operations needed here) |

All these files keep the type and function names of the book's interfaces, but the code was
written for this repository.

## Programming exercises

| # | Task | Files | Notes |
|---|------|-------|-------|
| 1 | Implement the symbol table with a plain array of key/value pairs that grows when it fills up. | `ex01/symtab.h`, `ex01/symtab.c`, `ex01/ex01.c` | Linear search; the array starts with 10 pairs and doubles. The self-checking test enters 1005 keys (several expansions) and verifies lookups, replacement, `NULL` values and undefined keys. |
| 2 | Same as exercise 1, but the array is kept sorted by key so that both `Lookup` and `Enter` find keys by binary search. | `ex02/symtab.h`, `ex02/symtab.c`, `ex02/ex02.c` | Same test as exercise 1 (keys entered in descending order) plus a check that the 1005 keys are stored in ascending order. |
| 3 | Add `DisplayHashTableStatistics`, which reports the mean and the standard deviation of the bucket chain lengths, to judge the quality of the hash function. | `ex03/symtab.h`, `ex03/symtab.c`, `ex03/ex03.c` | The program prints the statistics for 0 to 10000 keys of two kinds (`var<n>` names and random words; no `Randomize`, so runs are repeatable). The standard deviation uses the exercise's formula (division by the number of buckets). |
| 4 | Add `DeleteSymbol`, which removes a key from the hash table. | `ex04/symtab.h`, `ex04/symtab.c`, `ex04/ex04.c` | Deleting a key that is not in the table does nothing. Self-checking test, including the deletion of 1000 keys spread over the 101 chains. |
| 5 | Add `InsertSymbol`, which gives a key a temporary definition that hides the previous ones until `DeleteSymbol` removes it. | `ex05/symtab.h`, `ex05/symtab.c`, `ex05/ex05.c` | The test mimics a variable `x` redefined by nested calls, then checks three levels of definitions for 500 keys. `MapSymbolTable` also visits hidden definitions. |
| 6 | Make the hash table grow: keep track of the load factor and rehash into a larger array when it exceeds `RehashThreshold`. | `ex06/symtab.h`, `ex06/symtab.c`, `ex06/ex06.c` | Starts with 11 buckets, threshold 2.0, new size = first prime above twice the old one. The folder's package also contains `DisplayHashTableStatistics` (from exercise 3), used by the test to show the table growing while 20000 keys are entered and then verified. |
| 7 | Reimplement the symbol table with open addressing and linear probing, reporting an error when a new key is entered into a full table; optionally support `DeleteSymbol`. | `ex07/symtab.h`, `ex07/symtab.c`, `ex07/ex07.c` | Fixed capacity of 101 keys (`MaxSymbols`). `DeleteSymbol` is implemented by moving later entries back into the hole (no "deleted" markers). The test fills the table, compares 200000 random `Enter`/`DeleteSymbol` calls with a model, and finally overfills the table **on purpose**: the run ends with `Error: Enter: symbol table is full (101 keys)` and exit status 1. |
| 8 | Add `CopySymbolTable`, which returns an independent copy of a table. | `ex08/symtab.h`, `ex08/symtab.c`, `ex08/ex08.c` | Keys are duplicated; values are the client's pointers and are copied as pointers. The test follows the save/restore scenario of the exercise. |
| 9 | Change `PlotFunction` so that it receives the x and y ranges to show and scales the graph to fill the whole graphics window. | `ex09.c` | Plots `sin` from −π to π with y from −1 to 1. Output goes to `graphics.ps` (PostScript, 8.5 × 11 in window); checked by reading the generated coordinates: x runs from 0 to 612 pt and y from 0 to 792 pt. |
| 10 | Design and write `Integrate`, which approximates a definite integral by summing midpoint rectangles. | `ex10.c` | Prototype: `double Integrate(doubleFnT fn, double low, double high, int nRectangles)`. The program compares several integrals with their exact values; the call of the exercise (`sin`, 0 to 3.1415926, 18 rectangles) gives 2.00254074. |
| 11 | Write Quicksort with the general prototype of `qsort` (untyped array, element count, element size, comparison function). | `ex11.c` | The function is really named `qsort`; the declaration in `<stdlib.h>` is renamed with a macro while the headers are read. Three-way partition (less than, equal to, greater than the pivot) around the middle element. Tested on integers, doubles, strings, records, 0 and 1 elements, and 100000-element arrays (random, many duplicates, all equal, already sorted). |
| 12 | Write the general binary search function `bsearch` with the prototype given in the exercise. | `ex12.c` | Same renaming technique as exercise 11. Tested on integers, strings and records, arrays of 0 and 1 elements, and 200002 searches in an array of 100000 elements. |
| 13 | Generalize the symbol table so that keys are `void *` and the client can supply its own comparison and hash functions with `SetCompareAndHashFunctions`. | `ex13/symtab.h`, `ex13/symtab.c`, `ex13/ex13.c` | `hashFnT` is `int (*)(const void *key, int nBuckets)`. A table left with the default functions treats keys as strings and copies them, like the original; after `SetCompareAndHashFunctions` (allowed only on an empty table) the key pointers themselves are stored. Tested with string, integer, record and case-insensitive string keys. |
| 14 | Write `LongestKey`, first with `MapSymbolTable` and then with the iterator. | `ex14/ex14a.c` (mapping function), `ex14/ex14b.c` (iterator) | Both return `NULL` for an empty table. With several keys of the greatest length the two versions may return different keys, as the exercise allows. |
| 15 | Write an interactive test program for the symbol table, with the commands `enter`, `lookup`, `list`, `clear`, `help` and `quit` dispatched through a table of function pointers. | `ex15/ex15.c` | Reads commands from standard input until `quit` or end of input. Keys and values are single scanner tokens. `list` shows the pairs sorted by key. |
| 16 | Design `cmdscan.h`, a general package that associates command names with callback functions, and use it in a program. | `ex16/cmdscan.h`, `ex16/cmdscan.c`, `ex16/ex16.c` | The design decisions are explained at the top of `cmdscan.h`. The client is a small stack calculator (`push`, `add`, `sub`, `mul`, `pop`, `show`, `clear`, `do`, `help`, `quit`). |

## How to build and run

The book library must be built first (`make` in `../cslib`; the chapter Makefile does it
automatically if `libcs.a` is missing). Then, in this folder:

```sh
make                 # builds every program
make ex10            # builds a one-file program
make ex07/ex07       # builds a program that lives in a folder
make clean           # removes the programs and graphics.ps
```

Run the programs from this folder, for example:

```sh
./ex10
./ex04/ex04
./ex09               # writes graphics.ps in the current folder
./ex15/ex15          # interactive; type help
printf 'push 3 4\nadd\nquit\n' | ./ex16/ex16
```

The test programs of exercises 1, 2, 4, 5, 7, 8 and 13 print one line per check
(`ok` or `FAILED`) followed by the number of failed checks.
