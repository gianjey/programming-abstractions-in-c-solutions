# Chapter 3 — Libraries and Interfaces

Answers to the review questions are in [review-questions.md](review-questions.md).

| # | Task | Files | Notes |
|---|------|-------|-------|
| 1 | Average a user-chosen number of random reals taken from the interval 0–1. | `ex01.c` | Run with 10, 10000 and 1000000 trials (0.425, 0.5018, 0.4996); a count ≤ 0 is rejected. |
| 2 | Toss a simulated coin until three heads come up in a row and report the number of tosses. | `ex02.c` | Several runs checked by eye: each ends with exactly three `heads` and the count equals the number of lines. |
| 3 | Slot machine: $50 stake, $1 per spin of three wheels with six equally likely symbols, payoffs from the book's table. | `ex03.c` | 100000 automatic spins produced all 216 combinations; the payoff printed for each one was checked against the table. Answers `yes`/`no` (or `y`/`n`); anything else is asked again. |
| 4 | Two versions of `strcmp`, one indexing the strings as arrays and one walking them with pointers, with no library calls. | `ex04.c` | `StrcmpArray`, `StrcmpPointer`. A table of 12 pairs is compared with the sign of the library `strcmp` (0 failures). |
| 5 | `Capitalize`: first letter upper case, the other letters lower case, written with `strlib.h`. | `ex05.c` | Interactive test; blank line stops. Tried `BOOLEAN`, `boolean`, strings starting with a nonletter, one-character strings. |
| 6 | `IsPalindrome` predicate and a test program for it. | `ex06.c` | 13 fixed cases with known answers (empty string, odd/even lengths, mismatches at the ends and in the middle), then an interactive loop. The comparison is case-sensitive. |
| 7 | `EncodeString`: cyclic letter-shift cipher (any positive or negative key), keeping case and nonletters. | `ex07.c` | Reproduces the book's sample run (keys 4, 13, −1); also tried keys −27 and 260001. |
| 8 | `SubString` rewritten using only `string.h` functions, with the three boundary rules. | `ex08.c` | Does not include `strlib.h`; memory comes from `GetBlock`. 12 table-driven cases covering rules a, b, c (0 failures). |
| 9 | `wc`: count the lines, words and characters of a text file. | `ex09.c`, `twinkle.txt` | The book calls this program `wc.c`. On `twinkle.txt` it prints 4 / 22 / 114 as in the book. Also tried an empty file, a file without a final newline, and a missing file. |
| 10 | Madlibs: read a story with `<placeholders>`, ask for a replacement for each, then show the completed story. | `ex10.c`, `carroll.txt` | Reproduces the book's sample run. The story is written to a temporary file `madlibs.tmp` in the current folder, which is deleted at the end. The book's long dashes are typed as `--` in `carroll.txt`. A placeholder must be closed on the same line. |
| 11 | `card.h` interface: `rankT`, `suitT`, `cardT`, `NewCard`, `Rank`, `Suit`, `CardName`. | `ex11/card.h`, `ex11/card.c`, `ex11/cardtest.c` | `cardtest` builds all 52 cards, checks the selectors and prints the names. |
| 12 | Build a 52-card deck, shuffle it with the exchange strategy described in the book, and print it in four rows of thirteen. | `ex12.c` (+ `ex11/card.h`, `ex11/card.c`) | Output checked to contain each of the 52 cards exactly once, in a different order on each run. |
| 13 | Hangman (eight wrong guesses allowed) with a `randword.h` interface (`InitDictionary`, `ChooseRandomWord`) that picks the secret word from a file; written twice. | `ex13/randword.h`, `ex13/randword.c`, `ex13/hangman.c` (`strlib.h` version), `ex13/hangman2.c` (`string.h` version), `ex13/words.txt` | The word file is `words.txt` in the current folder, or the file named on the command line. With a one-word file containing `computer`, both versions reproduce the book's sample run and give identical output on a losing game. Repeating a letter already tried is not penalized. The dictionary holds at most 1000 words. |

## How to build and run

The book's library must be built first (`make -C ../cslib`; the chapter Makefile does it if needed).

```sh
make            # builds every program of the chapter
make ex07       # builds one program
./ex07
make clean
```

Programs that read data files look for them in the current folder:

```sh
./ex09                      # then type: twinkle.txt
./ex10                      # then type: carroll.txt
cd ex13 && ./hangman        # uses words.txt
./ex13/hangman2 ex13/words.txt
```
