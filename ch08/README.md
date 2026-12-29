# Chapter 8 — Abstract Data Types

Answers to the review questions are in [review-questions.md](review-questions.md).

Every exercise except the second consists of several files and has its own folder.
The packages the exercises build on (stack, scanner, lexicon) keep the interface names
used in the book but were written for this repository; each folder holds its own copy,
so every exercise can be read and built independently.

| # | Task | Files | Notes |
|---|------|-------|-------|
| 1 | Read integers up to a sentinel 0 and print them in reverse order, storing them in a stack ADT. | `ex01/reverse.c`, `ex01/stack.h`, `ex01/stack.c` | Stack of `int`. Tested with the book's sample (1 2 3 4 0), an empty list and 40 values (forces the stack array to grow). |
| 2 | Same behavior as exercise 1, but with recursion only: no array and no stack package. Explain where the pending values are kept. | `ex02.c` | The explanation (the values live in the stack frames of the recursive calls) is in the file header. Output identical to exercise 1 on the same inputs. |
| 3 | Solve the Tower of Hanoi without recursion, with an explicit stack of pending tasks (records holding disk count and the three spires). | `ex03/hanoi.c`, `ex03/stack.h`, `ex03/stack.c` | Stack of `void *`. Tested with 0–3 disks (moves equal to those of the recursive solution) and 10 disks (1023 moves). |
| 4 | Check with a character stack whether parentheses, brackets and braces in a line are correctly matched. | `ex04/brackets.c`, `ex04/stack.h`, `ex04/stack.c` | Stack of `char`. Reads lines until a blank one. Tested with the balanced example and the three unbalanced examples of the book, plus other cases. |
| 5 | Rewrite the chapter's RPN calculator for the general stack whose elements are `void *`: allocate each number pushed, dereference each pointer popped. | `ex05/rpncalc.c`, `ex05/stack.h`, `ex05/stack.c` | One number, operator or command (Q, H, C, S) per line. Reproduces the chapter's sample run (75, 1.9, 76.9). Too few operands or an unknown operator give a message instead of stopping the program. |
| 6 | Implement the `ref.h` interface (functions that box and unbox values of the atomic types as generic pointers) and use it to shorten exercise 5. | `ex06/ref.h`, `ex06/ref.c`, `ex06/rpncalc.c`, `ex06/reftest.c`, `ex06/stack.h`, `ex06/stack.c` | `reftest` checks all 22 functions with limit values; `rpncalc` produces exactly the same output as exercise 5 on the same input. |
| 7 | Design and implement a label-generator ADT that returns names made of a prefix and an increasing number, with independent generators. | `ex07/labelgen.h`, `ex07/labelgen.c`, `ex07/labeltest.c` | `labeltest` prints the three lines of the book's sample run. |
| 8 | Compare two files line by line with two scanner instances and report the percentage of lines whose tokens match (identical, or both starting with a letter). | `ex08/compare.c`, `ex08/scanadt.h`, `ex08/scanadt.c`; data: `student1.dat`, `student2.dat`, `student3.dat` | Asks for the two file names. `student1.dat`/`student2.dat` → 100 percent; `student1.dat`/`student3.dat` → 80 percent. Extra lines of the longer file count as not matching. |
| 9 | Add to the scanner an option that returns a quoted string as one token (quotes included), interpreting the C escape sequences. | `ex09/scanadt.h`, `ex09/scanadt.c`, `ex09/scantest.c` | Includes the "extra challenge": escapes are converted to the characters they stand for (`\n`, `\t`, `\"`, `\\`, octal, hex…). An unterminated string runs to the end of the line. `scantest` shows the tokens of each line typed, with the option off and on. |
| 10 | Add to the scanner an option that returns numbers as single tokens, as integers or as reals, the latter with a finite-state machine. | `ex10/scanadt.h`, `ex10/scanadt.c`, `ex10/scantest.c` | The scanner also contains the extension of exercise 9. When the machine stops in a non-final state (`2E+`, `3Ex`) it backs up to the last final state. `scantest` shows the tokens under the three settings; checked on the book's examples (`3.14`, `3rd`, `3.14-17.5E-9`). |
| 11 | Rewrite the RPN calculator so that a whole expression is typed on one line, using the scanner of exercise 10. | `ex11/rpncalc.c`, `ex11/scanadt.h`, `ex11/scanadt.c`, `ex11/stack.h`, `ex11/stack.c` | Stack of `double`. Prints the top of the stack after each line; the stack is kept between lines. Commands: `quit`, `help`, `clear`, `stack`. Reproduces the book's sample run (7 and 76.9). |
| 12 | Implement the `lexicon.h` interface (a word list with fast lookup). | `ex12/lexicon.h`, `ex12/lexicon.c`, `ex12/lextest.c`; data: `words.txt` | Sorted dynamic array with binary search: `IsWord` is O(log N), `AddWordToLexicon` O(N), `ReadLexiconFile` O(N log N). Case-insensitive. `lextest` runs a self-test, then loads a word file and looks up the words typed. |
| 13 | List only those letter mnemonics of a telephone number that are English words. | `ex13/mnemonic.c`, `ex13/lexicon.h`, `ex13/lexicon.c`; data: `words.txt` | Uses the keypad of Chapter 5 (7 = PRS, 9 = WXY; 0 and 1 have no letters). 637-8687 → NERVOUS. |
| 14 | Extend the lexicon with `IsPrefix` and `GetWordFromPrefix`. | `ex14/lexicon.h`, `ex14/lexicon.c`, `ex14/lextest.c`; data: `words.txt` | Both functions are one binary search. `GetWordFromPrefix` returns a new copy of the alphabetically first matching word. `lextest` runs a self-test, then answers prefix queries. |
| 15 | Play the word game ghost against the user, choosing the computer's letters with a minimax search. | `ex15/ghost.c`, `ex15/lexicon.h`, `ex15/lexicon.c`; data: `words.txt` | A player loses by completing a word of 3+ letters or by making a string that begins no word. The search analyzes the game to the end (well under a second). Checked with 400 simulated games against a random opponent: the computer never lost from a position it evaluated as winning. |
| 16 | Generate a random 4 × 4 letter board and list every word of four or more letters that can be traced through adjacent squares without reusing one. | `ex16/boggle.c`, `ex16/lexicon.h`, `ex16/lexicon.c`; data: `words.txt` | Press Return for a random board or type 16 letters to choose it. On the book's board (`EECA ALEP HNBO QTTY`) it finds PEACE and does not list PLACE or POPE. Each word is listed once. |

## Shared material

- `stack.h` / `stack.c` — the stack package (dynamic array that doubles when full). The copies differ only in the definition of `stackElementT`: `int` (ex01), `char` (ex04), `double` (ex11), `void *` (ex03, ex05, ex06).
- `scanadt.h` / `scanadt.c` — the scanner package: basic version in ex08, with the string option in ex09, with the string and number options in ex10 and ex11.
- `lexicon.h` / `lexicon.c` — the lexicon package: basic version in ex12 and ex13, with the prefix functions in ex14, ex15 and ex16.
- `words.txt` — the word list read by exercises 12–16 (172,823 lower-case words, one per line). It is the public-domain ENABLE word list (`enable1.txt`). Any other file with one word per line can be used in its place.
- `student1.dat`, `student2.dat`, `student3.dat` — small sample inputs for exercise 8.

## How to build and run

From this folder (the book library in `../cslib` is built automatically if needed):

```
make                 # builds every program
make ex13/mnemonic   # builds a single program
make clean
```

`ex02` is created in this folder; every other program is created inside the folder of its
exercise. Run the programs **from this folder**, because the data files are here:

```
./ex01/reverse
./ex02
./ex08/compare       # then type student1.dat and student2.dat
./ex13/mnemonic      # reads words.txt
./ex15/ghost
./ex16/boggle
```

All programs read from the console; the interactive ones stop when a blank line is entered
(the calculators stop with `Q` / `quit`).
