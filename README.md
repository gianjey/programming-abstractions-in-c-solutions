**English** | [Italiano](README.it.md)

# Programming Abstractions in C - solutions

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
graph...), the module was rewritten here with the book's interface names; every
chapter folder is self-contained. Chapter 17 is in Java.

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

## Things to know

- **Graphics.** `cslib/graphics.c` writes a PostScript file, `graphics.ps`,
  instead of opening a window. Graphics exercises were checked by reading the
  coordinates in that file, not by looking at a rendered picture.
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
  The proofs and written answers were not reviewed by a second reader.

## Credits and license

The library in `cslib/` is Eric Roberts's library for his two C books, in the
version maintained at [xuehao/Roberts.CS1.C](https://github.com/xuehao/Roberts.CS1.C)
(GPL-3.0). This repository is distributed under the same license; see `LICENSE`.
