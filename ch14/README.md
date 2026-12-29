# Chapter 14 - Expression Trees

Answers to the review questions are in [review-questions.md](review-questions.md).

The chapter builds an interpreter for arithmetic expressions out of five modules. Most exercises extend or reuse them, so this folder has its own version of those modules in `common/`. They keep the interfaces described in the book (the names the exercises refer to); the implementations behind the interfaces were written for this repository and work differently from the book's:

| Module | Role |
|---|---|
| `common/scanadt.h/.c` | token scanner (interface of chapter 8, plus `RestOfScannerString`, used by exercise 16); it walks along the string with a pointer |
| `common/symtab.h/.c` | symbol table (interface of chapter 11), kept as a sorted array searched by bisection |
| `common/exp.h/.c` | expression trees (`expressionADT`); a node is a plain record with one field per piece of data |
| `common/parser.h/.c` | parser (`ParseExp`, `ReadE`, `ReadT`, `Precedence`): the operators are in a table and `ReadE` keeps the operators it cannot apply yet on an explicit stack |
| `common/eval.h/.c` | evaluator (`EvalExp`) and variable table; each arithmetic operator has its function in a table |
| `common/interp.c` | the read-eval-print loop of the chapter (program `interp`) |

Two differences in behaviour from the book's interpreter: the parser makes `=` group from right to left, so `a = b = 3` works, and the main programs catch errors and continue instead of stopping. Adding an operator (exercises 1 and 9) means adding a line to the operator table of the parser and a line to the table of the evaluator. An exercise that changes a module has its own version of that file in its folder and takes the rest from `common/`.

## Programming exercises

| # | Task | Files | Notes |
|---|---|---|---|
| 1 | Add the remainder operator `%` to the interpreter, at the precedence of `*` and `/`. | `ex01/` (`parser.c`, `eval.c`, `interp.c`) | Tested with `17 % 5`, mixed precedence, negative operands and `5 % 0` (reported as division by zero). |
| 2 | Make the interpreter compute with integers of any size instead of `int`. | `ex02/` (`bigint.h/.c`, `exp.h/.c`, `parser.c`, `eval.h/.c`, `interp.c`) | `bigint` keeps the function names of chapter 12 but is signed and also has subtraction and division (truncating), because the interpreter has `-` and `/`. The book's sample run is reproduced; large products and quotients were checked against Python. |
| 3 | `ChangeVariable`: build a copy of an expression tree with one variable renamed, using only `exp.h`. | `ex03.c` | The program asks for an expression and the two names and shows both trees. Tested with the book's example `x = 2 * (x + z)`, x → y. |
| 4 | Add the unary minus to the interpreter. | `ex04/` (`exp.h/.c`, `parser.c`, `eval.c`, `interp.c`) | `exp.h` gains a fourth node type (`UnaryType`, `NewUnaryExp`, `ExpOperand`). The minus applies to the term that follows: `-x * y` is `(-x) * y`. Tested with `-x`, `2 * -x`, `- - x`, `-(x + 1) * 2`, `5 - -2`. |
| 5 | Read expressions in ordinary notation and write them in reverse Polish notation. | `ex05.c` | Reproduces the book's sample run. |
| 6 | `Unparse`: display an expression tree as text with only the necessary parentheses. | `ex06/` (`unparse.h/.c`, `ex06.c`) | Parentheses are kept when dropping them would change the tree: `a - (b - c)` keeps them, `(a - b) - c` loses them. Also used by exercises 3, 8, 9 and 10. |
| 7 | `Compile`: translate a file of expressions into instructions for a stack machine. | `ex07/` (`compile.c`, `stackvm.c`, `sample.txt`) | `compile` asks for the input file and the output file (empty = screen). `sample.txt` is the book's example and gives the book's code. `stackvm` is an extra program that runs the generated code, used to check that it prints the right values. |
| 8 | `FoldConstants`: replace every subexpression made only of constants with its value. | `ex08.c` | `days = 24 * 60 * 60 * sec` becomes `days = 86400 * sec`. The tree is not rearranged, so `sec * 24 * 60` is left alone. A division by the constant 0 is not folded. |
| 9 | `Differentiate`: symbolic derivative of an expression with respect to a variable. | `ex09/` (`diff.h/.c`, `parser.c`, `eval.c`, `ex09.c`) | The parser and the evaluator gain the power operator `^` (right associative, constant integer exponent for differentiation). The program shows the first and second derivative and evaluates them at a point. For `x ^ 2 + 2 * x - 3` the output is the unsimplified form shown in the book. |
| 10 | `Simplify`: simplify an expression by converting it to a polynomial (a linked list of coefficients) and back. | `ex10/` (`simplify.h/.c`, `ex10.c`), plus `ex09/diff.c`, `ex09/parser.c` | Polynomials in one variable with integer coefficients. Expressions with two variables, an assignment, a non-constant divisor or exponent, or a division that is not exact are returned unchanged. The derivative of `x ^ 2 + 2 * x - 3` simplifies to `2 * x + 2`. A negative leading coefficient is shown as in `-1 * x ^ 2 + 5`. |
| 11 | Implement the `sexp.h` interface for LISP-style s-expressions. | `ex11/` (`sexp.h`, `sexp.c`, `ex11.c`) | `ex11` is a self-checking test (23 checks: types, `Car`/`Cdr`/`Cons`, uniqueness of atoms, errors); it needs no input. |
| 12 | `ReadSexp`: read an s-expression from a scanner, following the given grammar. | `ex12/` (`readsexp.h/.c`, `ex12.c`) | The test program shows the result in full dotted-pair notation. Extension: a punctuation character such as `+` is read as a one-character atom, so the lists of exercise 15 can be typed. No negative numbers (the grammar has none). |
| 13 | `PrintSexp`: display an s-expression in list notation. | `ex13/` (`printsexp.h/.c`, `ex13.c`) | The empty list prints as `()`. A chain that does not end in NIL is shown as `(a b . c)`. |
| 14 | `Flatten`: list all the atoms of an s-expression in printing order. | `ex14.c` | Uses ex11, ex12 and ex13. `((A B) (C (D E) F) ((G)) H)` gives `(A B C D E F G H)`; inner empty lists disappear. |
| 15 | Rewrite the interpreter so that expressions are stored as s-expressions. | `ex15/` (`parser.h/.c`, `eval.h/.c`, `interp.c`) | The command `show` turns on the display of the internal form, e.g. `(= y (* 3 (+ x 1)))`. |
| 16 | An interpreter for a minimal BASIC: numbered lines, `REM`, `LET`, `PRINT`, `INPUT`, `GOTO`, `IF ... THEN`, `END`, and the commands `RUN`, `LIST`, `HELP`, `QUIT`. | `ex16/` (`basic.c`, `statement.h/.c`, `program.h/.c`, `parser.c`) | Reproduces the book's Fibonacci session and its addition and countdown programs. Statements are checked when they are entered; a line number alone deletes the line; keywords may be in either case; every `RUN` starts with no variables. There is no way to interrupt an endless loop other than stopping the program. |

All the interactive programs stop at the line `quit` (`QUIT` in BASIC) or at the end of the input, and report an error in a line without stopping. Arithmetic is done on `int` (except in exercise 2) and overflow is not detected.

## How to build and run

Build the book library once (`make` in `../cslib`), then, in this folder:

```
make            # builds everything
make ex05       # a one-file exercise
make ex16/ex16  # an exercise kept in a folder is built inside that folder
make clean
```

The programs are `interp`, `ex03`, `ex05`, `ex08`, `ex14` in this folder and `ex01/ex01`, `ex02/ex02`, `ex04/ex04`, `ex06/ex06`, `ex07/compile`, `ex07/stackvm`, `ex09/ex09`, `ex10/ex10`, `ex11/ex11`, `ex12/ex12`, `ex13/ex13`, `ex15/ex15`, `ex16/ex16`. Run them from this folder, for example:

```
./ex05
./ex07/compile      # then type ex07/sample.txt and an output file name
./ex16/ex16
```
