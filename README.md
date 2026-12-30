**English** | [Italiano](README.it.md)

# Programming Abstractions in C - solutions

<img src="images/cover.jpg" alt="Cover of Programming Abstractions in C" width="220" align="right">

Solutions to the review questions and programming exercises of Eric S. Roberts,
*Programming Abstractions in C: A Second Course in Computer Science*
(Addison-Wesley, 1997), all 17 chapters, including the last one on Java.

No complete public set of solutions to this book was found, so everything here
was written from scratch: 427 review-question answers and 237 programming
exercises. The repository does not reproduce the book: exercise statements are
described in our own words and you need the book to read the originals.

## Contents

| Chapter | Title | Review questions | Programming exercises |
|---|---|---|---|
| [1](ch01/README.md) | An Overview of ANSI C | 28 | 12 |
| [2](ch02/README.md) | Data Types in C | 34 | 16 |
| [3](ch03/README.md) | Libraries and Interfaces | 38 | 13 |
| [4](ch04/README.md) | Introduction to Recursion | 17 | 11 |
| [5](ch05/README.md) | Recursive Procedures | 14 | 13 |
| [6](ch06/README.md) | Backtracking Algorithms | 17 | 13 |
| [7](ch07/README.md) | Algorithmic Analysis | 24 | 14 |
| [8](ch08/README.md) | Abstract Data Types | 19 | 16 |
| [9](ch09/README.md) | Efficiency and ADTs | 23 | 13 |
| [10](ch10/README.md) | Linear Structures | 16 | 12 |
| [11](ch11/README.md) | Symbol Tables | 32 | 16 |
| [12](ch12/README.md) | Recursive Lists | 16 | 14 |
| [13](ch13/README.md) | Trees | 24 | 15 |
| [14](ch14/README.md) | Expression Trees | 26 | 16 |
| [15](ch15/README.md) | Sets | 37 | 14 |
| [16](ch16/README.md) | Graphs | 31 | 15 |
| [17](ch17/README.md) | Looking Ahead to Java | 31 | 14 |

Each `chNN` folder contains:

- `review-questions.md` - the answers to the review questions;
- `exNN.c`, or a folder `exNN/` when the solution has several files; `exNN.md`
  when the exercise asks for a proof, an explanation or an analysis;
- `README.md` - one row per exercise: what it asks, the files, how it was tested;
- `Makefile` - builds every program of the chapter.

Chapters 1-16 are in C and use the book's library, in `cslib/` (`genlib`,
`simpio`, `strlib`, `random`, `exception`, `graphics`). Where an exercise extends
a module of the book (scanner, stack, queue, editor buffer, symbol table, set,
graph...), the module was written anew here, with its own implementation behind
the book's interface names; every
chapter folder is self-contained. Chapter 17 is in Java.

## Gallery

Pictures produced by some of the solutions (drawn from the programs' own output).

| | | |
|---|---|---|
| ![Fractal coastline](images/ch05-coastline.png)<br>Fractal coastline - [ch05/ex12.c](ch05/ex12.c) | ![Recursive tree](images/ch05-tree.png)<br>Recursive tree - [ch05/ex13.c](ch05/ex13.c) | ![Ruler](images/ch05-ruler.png)<br>Ruler - [ch05/ex11.c](ch05/ex11.c) |
| ![Solved maze](images/ch06-maze.png)<br>Maze with its solution path - [ch06/ex05.c](ch06/ex05.c) | ![Plot of sin](images/ch11-plot.png)<br>Plot of sin(x) - [ch11/ex09.c](ch11/ex09.c) | ![Binary search tree](images/ch13-bst.png)<br>Binary search tree diagram - [ch13/ex10](ch13/ex10) |
| ![House](images/ch17-house.png)<br>House - [ch17/ex05](ch17/ex05) | ![Rainbow](images/ch17-rainbow.png)<br>Rainbow - [ch17/ex06](ch17/ex06) | ![Koch snowflake](images/ch17-snowflake.png)<br>Koch snowflake - [ch17/ex09](ch17/ex09) |
| ![Random maze](images/ch17-maze.png)<br>Random maze generator - [ch17/ex14](ch17/ex14) | | |

Most of the programs work on the console. Three real runs (30 December 2026, MinGW gcc 15.2 and JDK 21):

| | | |
|---|---|---|
| <img src="images/ch06-queens-knight.png" alt="Console output: eight queens placed on a chessboard and a knight's tour of the 64 squares" width="330"><br>Backtracking: the eight queens ([ch06/ex08.c](ch06/ex08.c)) and a knight's tour ([ch06/ex07.c](ch06/ex07.c)) | <img src="images/ch14-basic.png" alt="Session with the minimal BASIC interpreter: a program that computes the factorial of 5 is typed, run and listed" width="290"><br>The minimal BASIC interpreter of [ch14/ex16](ch14/ex16) running a small factorial program | <img src="images/ch17-tests.png" alt="The test programs of the 14 exercises of chapter 17, each ending with the line All tests passed" width="290"><br>`make test` in `ch17`: the test program of each of the 14 Java exercises (only the summary lines) |

## Build

C chapters need `gcc` and `make`:

```sh
make -C cslib        # builds cslib/libcs.a (also done automatically)
cd ch05 && make      # builds every program of chapter 5
make ex08            # or just one single-file program
```

Chapter 17 needs a JDK: `cd ch17 && make` compiles, `make test` runs its tests.

## How it was checked

- Every C program compiles with gcc 15 (MinGW, `-std=gnu99 -Wall`) with no
  errors and no warnings; all 16 C chapters build from their Makefiles.
- Every program was run: on the book's sample run where there is one, on normal
  and edge-case input, and, for data structures, with self-checking or random
  tests against a reference model. The chapter READMEs say what was run.
- Chapter 17 compiles with `javac -Xlint:all` on JDK 21 with no warnings and its
  tests pass.
- After they were written, every chapter was reviewed a second time against the
  book, independently of its author: answers and solutions were re-read against
  the pages, programs re-run and non-trivial ones re-tested with new checks. The
  errors found were fixed.
- A last pass compared the code with the book's program listings and replaced
  with independent implementations whatever followed them too closely (the
  supporting modules above all); each replacement was checked by running the old
  and the new program on the same inputs and comparing the output.

## Things to know

- **Cover.** The cover image is a small reproduction of the book cover, shown only to identify the book; it belongs to its publisher and is not covered by this repository's license.
- **Graphics.** `cslib/graphics.c` writes a PostScript file, `graphics.ps`,
  instead of opening a window. Graphics exercises were checked by reading the
  coordinates in that file; the pictures in the gallery were converted from it.
- **Input.** The library's `GetInteger`/`GetReal` ask again forever when the
  input ends, so piped input must supply every value a program asks for.
- **Java.** Applets no longer run on current JDKs. The chapter 17 "applets" are
  AWT panels with a `main` that opens a window, and use listeners instead of the
  1997 event model. Their logic and drawing were tested without showing a
  window; nothing was tried with a real mouse.
- **Word list.** `ch08/words.txt` is the public-domain ENABLE word list
  (172,823 words), used by the lexicon exercises of chapter 8.
- **Platform.** Everything was built and run on Windows only (32-bit `long`).
- **Limits.** These are our own solutions, not the publisher's; a few figures in
  the scanned book were hard to read (noted in the chapter READMEs concerned).
  What remains close to the book is what the exercises themselves prescribe:
  interface names and prototypes, the prompts and output of the sample runs, and
  a few very short functions. Some error messages differ from the book's.

## Credits and license

The library in `cslib/` is Eric Roberts's library for his two C books, in the
version maintained at [xuehao/Roberts.CS1.C](https://github.com/xuehao/Roberts.CS1.C)
(GPL-3.0). This repository is distributed under the same license; see `LICENSE`.
