# Chapter 9 - Efficiency and ADTs

Solutions to the review questions ([review-questions.md](review-questions.md)) and to the 13 programming exercises of
the chapter, which is built around an editor buffer (`buffer.h`) implemented in several ways.

Every exercise is a folder that contains a complete program: the interface `buffer.h`, one or more implementations of
it and the command-driven editor `editor.c` used to try it. The interface and the editor follow the ones given in
the book (same function names and behavior) but the code is written from scratch: the editor looks its simple commands
up in a table and answers `Invalid command` to a line it cannot execute. The folders do not depend on each other, so
the files shared by several exercises are repeated.

The editor reads one command per line, prints the buffer after each command with a caret under the cursor, and stops
at `Q` or at end of input. Basic commands: `Itext` insert, `F` / `B` move forward / backward, `J` / `E` jump to the
start / end, `D` delete the next character, `H` help.

| # | Task | Files | Notes |
|---|---|---|---|
| 1 | Remove the fixed size limit of the array buffer by allocating the array dynamically and enlarging it when an insertion finds it full. | `ex01/arraybuf.c` (+ `buffer.h`, `editor.c`) | The array starts with 8 characters and doubles. Tested with the sample session of the chapter and with 20,000 random operations compared against a reference model. |
| 2 | Two-stack buffer in which both stacks share one array, growing toward each other from the two ends; same costs as the two-stack version of the book, with dynamic expansion. | `ex02/stackbuf.c` (+ `buffer.h`, `editor.c`) | Does not use `stack.h`: the two stacks are index ranges of the same array. Same tests as exercise 1. |
| 3 | Editor in which `F`, `B` and `D` take a repetition count written before the letter (`17F`). | `ex03/editor.c` (+ `buffer.h`, `arraybuf.c`) | A count before any other command is rejected. Counts above 1,000,000 are reduced to that value. |
| 4 | Counts may be negative (`-3D` deletes the three characters before the cursor); discussion of what the interface needs for that. | `ex04/ex04.md`, `ex04/editor.c`, `ex04/buffer.h`, `ex04/arraybuf.c` | The answer is in `ex04.md`: `buffer.h` gains the predicates `CursorAtStart` and `CursorAtEnd`, needed only to stop a backward deletion at the beginning of the buffer. |
| 5 | Word commands `WF`, `WB`, `WD`, with the necessary extension of `buffer.h` implemented for the array, two-stack and linked-list buffers. | `ex05/buffer.h`, `ex05/arraybuf.c`, `ex05/stackbuf.c`, `ex05/listbuf.c`, `ex05/editor.c` (+ `stack.h`, `stack.c`) | New functions: `MoveCursorForwardWord`, `MoveCursorBackwardWord`, `DeleteWord`. Builds three editors. The sample session of the book is reproduced by all three. Counts also work (`2WF`). |
| 6 | Copy and paste: `CopyFromBuffer(buffer, count)` and `PasteIntoBuffer(buffer)` for the three representations, with the editor commands `nC` and `P`. | `ex06/buffer.h`, `ex06/arraybuf.c`, `ex06/stackbuf.c`, `ex06/listbuf.c`, `ex06/editor.c` (+ `stack.h`, `stack.c`) | The saved text lives inside the buffer structure (an array for the array and stack versions, a second linked list for the list version). A count larger than the remaining text copies what is there. |
| 7 | Cut command `nX` written in the editor with the functions of exercise 6 only. | `ex07/editor.c` (+ the buffer files of exercise 6) | `X` = `CopyFromBuffer` followed by `n` calls to `DeleteCharacter`. |
| 8 | `SearchBuffer(buffer, str)` for the three representations: finds the next occurrence after the cursor and moves the cursor to its end; editor command `Stext`. | `ex08/buffer.h`, `ex08/arraybuf.c`, `ex08/stackbuf.c`, `ex08/listbuf.c`, `ex08/editor.c` (+ `stack.h`, `stack.c`) | Prints `Search failed.` when there is no match. The sample session of the book is reproduced by all three. The search is case-sensitive. |
| 9 | Replace command `Rold/new` written in the editor with the functions of exercise 8 only. | `ex09/editor.c` (+ the buffer files of exercise 8) | `old` cannot contain a slash; `new` may be empty. The cursor is left after the new text. |
| 10 | `BufferToString(buffer)` for the three representations. | `ex10/buffer.h`, `ex10/arraybuf.c`, `ex10/stackbuf.c`, `ex10/listbuf.c`, `ex10/editor.c` (+ `stack.h`, `stack.c`) | The editor has a `T` command that prints the string in quotes with its length. The result is a new string that the caller may free. |
| 11 | Linked-list buffer without dummy cell, in which a `NULL` cursor means "before the first character". | `ex11/listbuf.c` (+ `buffer.h`, `editor.c`) | Same tests as exercise 1. |
| 12 | Buffer as a doubly linked list, with all six editing operations in constant time. | `ex12/dlistbuf.c` (+ `buffer.h`, `editor.c`) | Circular list with a dummy cell. The random test mixes insertions, deletions and moves in both directions, so the `prev` links are exercised right after every change. |
| 13 | Buffer as a doubly linked list of blocks of up to `MaxCharsPerBlock` characters, with block splitting on insertion and release of emptied blocks. | `ex13/blockbuf.c` (+ `buffer.h`, `editor.c`) | Design decisions are documented at the top of `blockbuf.c`. Default block size 64; `ex13/editor-block4` is the same program built with `-DMaxCharsPerBlock=4`, as in the figures of the book. Tested with block sizes 2, 3, 4 and 64, also checking the structure (links, no empty block, unique cursor representation) after each of 200,000 random operations. |

In exercises 5 to 10 the "array" representation is the expandable one of exercise 1 rather than the fixed-size one
of the book, and the two-stack representation uses a small stack module (`stack.h`, `stack.c`) with the function
names of the stack interface of Chapter 8. The three buffer implementations use the representations described in the
chapter (one array, two stacks, a linked list with a dummy cell) but none of them reproduces the code of the book:
the array version shifts its text with two private functions (`OpenGap`, `CloseGap`), the two-stack version moves
characters with a private `Shift` function, and the list version keeps the dummy cell inside the buffer structure.

The random tests mentioned above were run with a separate driver that applies the same pseudo-random sequence of
operations to the buffer and to a trivial reference model and compares the two displays after every operation; the
driver is not part of the repository.

## How to build and run

The book library must be built first (`make` in `../cslib`, done automatically if `libcs.a` is missing).

```sh
make                      # builds every editor of the chapter
make ex05/editor-list     # builds one program
make clean
```

Each program is an interactive editor; it can also read its commands from a pipe or a file:

```sh
./ex01/editor
printf 'IThis is a test.\nWB\nJ\nWF\nWF\nWD\nQ\n' | ./ex05/editor-stack
printf 'ITo Erik Roberts\nJ\nRErik/Eric\nQ\n' | ./ex09/editor-array
```

Programs built by the Makefile:

- `ex01/editor`, `ex02/editor`, `ex03/editor`, `ex04/editor`, `ex11/editor`, `ex12/editor`, `ex13/editor`,
  `ex13/editor-block4`;
- for each of `ex05` ... `ex10`: `editor-array`, `editor-stack`, `editor-list`.
