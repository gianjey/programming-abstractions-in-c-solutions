# Chapter 5 — Recursive Procedures

Answers to the review questions are in [review-questions.md](review-questions.md).

| Ex. | Task | Files | Notes |
|-----|------|-------|-------|
| 1 | Recursive function `NHanoiMoves(n)` giving how many single-disk moves a Tower of Hanoi with `n` disks takes. | `ex01.c` | Tested for n = 0, 1, 3, 10, 30 (0, 1, 7, 1023, 1073741823). Accepts 0–30 disks, the range in which the result fits in a 32-bit `int`. |
| 2 | Tower of Hanoi program whose `MoveTower` stops at an empty tower (n = 0) rather than at one disk; say what this does to the size of the function. | `ex02.c` | The answer (the function gets shorter, one call to `MoveSingleDisk` instead of two) is in the file header. Tested with 0, 3 and 16 disks (0, 7 and 65535 moves). |
| 3 | Permutation lister in which `RecursivePermute` receives a fixed prefix and a suffix still to be arranged, written only with `strlib.h` calls (no indexing into strings). | `ex03.c` | Tested with `ABC` (6 lines in the expected order), `ABCDE` (120 distinct lines) and the empty string. |
| 4 | `ListPermutations` that prints each distinct arrangement once when letters repeat, without remembering what was already printed. | `ex04.c` | `AABB` gives the six lines of the book in the same order; `ABCD` gives 24; `MISSISSIPPI` gives 34650 lines, all different. |
| 5 | `ListMnemonics(digits)`: every letter spelling of a phone number on a Touch-Tone keypad. | `ex05.c` | `723` gives the 27 combinations of the book; `6378687` gives 2187 lines including `NERVOUS`. The digits 0 and 1 have no letters and are printed as themselves; a non-digit character is an error. |
| 6 | `ListSubsets(set)`: all subsets of a set written as a string of letters. | `ex06.c` | `ABC` reproduces the sample run of the book line by line; an empty set prints `{}`; 8 letters give 256 subsets. |
| 7 | Recursive `GenerateBinaryCode(nBits)` printing all bit patterns of that width in counting order. | `ex07.c` | 3 bits reproduce the book's list; also tried 0 bits (one empty line) and 10 bits (1024 lines). |
| 8 | Recursive `GenerateGrayCode(nBits)` printing the reflected Gray code of that width. | `ex08.c` | 3 bits reproduce the book's table. For 10 bits a script checked 1024 distinct patterns, each differing from the previous one in exactly one bit. Nothing is stored: a flag tells the recursion to emit a sublist backwards. |
| 9 | `NumberOfPartitions(array, length, target)`: number of subsets of the array that sum to the target. | `ex09.c` | With {1, 3, 4, 5}: target 5 → 2, 11 → 0, 8 → 2, 13 → 1, 0 → 1 (the empty subset). The program reads the set and then targets until a blank line. |
| 10 | Recursive `IsMeasurable(target, weights, nWeights)`: can the target be weighed on a two-pan balance with the given weights? | `ex10.c` | Weights {1, 3}: 2 and 4 measurable, 5 not. Weights {1, 3, 9, 27}: 17 and 40 measurable, 41 not. The program reads the weights and then targets until a blank line. |
| 11 | Draw a one-inch ruler segment in the middle of the window with recursively placed tick marks down to sixteenths, each level half as tall as the one before (`HalfInchTick` = 0.2). | `ex11.c` | Writes `graphics.ps`. Checked in the PostScript: 1 base line of 72 pt plus 15 ticks at the right positions with heights 14.4, 7.2, 3.6 and 1.8 pt. |
| 12 | `DrawCoastline(length, theta, order)`: a Koch-like fractal line whose wedges point randomly to either side. | `ex12.c` | Asks for length and order (0–8); writes `graphics.ps`. Checked in the PostScript for orders 0, 1, 2, 5: 4^order connected segments of length/3^order, ending exactly `length` inches to the right of the start. The picture differs on every run. |
| 13 | `drawtree.c`: a random stylized tree, built as a trunk optionally topped by two smaller trees at an angle, with a branching probability that depends on branch length. | `ex13.c` | Writes `graphics.ps`. Three runs gave 135–151 segments, all inside the 8.5 × 11 inch window, branch lengths shrinking by 0.75 per level and directions in 20° steps around the vertical. The picture differs on every run. |

## How to build and run

The book library must be built first (`make` in `../cslib`; the chapter Makefile does it if needed).

```
make            # builds every program of the chapter
make ex05       # builds a single program
./ex05
make clean
```

The graphics programs (`ex11`, `ex12`, `ex13`) do not open a window: the `graphics.h` implementation in `cslib` writes the drawing to the PostScript file `graphics.ps` in the current directory, which can be opened with any PostScript viewer.
