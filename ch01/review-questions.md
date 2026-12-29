# Chapter 1 — An Overview of ANSI C: review questions

1. **Source file vs. object file.** A source file is the text of the program as the programmer writes it, in C. An object file is what the compiler produces from it: the same program translated into machine instructions. The linker then joins the object files and the libraries into an executable file.

2. **Comment markers.** A comment starts with `/*` and ends with `*/`.

3. **Angle brackets vs. quotation marks.** Angle brackets (`<stdio.h>`) name a system library supplied with the compiler. Quotation marks (`"genlib.h"`) name a private library, that is, one that is not part of the system, such as the libraries of the book or those you write yourself.

4. **CentimetersPerInch.**

   ```c
   #define CentimetersPerInch 2.54
   ```

5. **Required function.** `main`.

6. **`\n`.** It is the newline character: it ends the current output line, so that what is printed next starts at the beginning of the following line.

7. **Four properties of a variable.** Its name, its type, its lifetime and its scope.

8. **Legal variable names.**

   | | Name | Legal? | Reason if not |
   |---|---|---|---|
   | a | `x` | yes | |
   | b | `formula1` | yes | |
   | c | `average_rainfall` | yes | |
   | d | `%correct` | no | `%` is not allowed in a name |
   | e | `short` | no | it is a reserved keyword |
   | f | `tiny` | yes | |
   | g | `total output` | no | a name cannot contain a space |
   | h | `aReasonablyLongVariableName` | yes | |
   | i | `12MonthTotal` | no | a name cannot start with a digit |
   | j | `marginal-cost` | no | `-` is not allowed (it is the subtraction operator) |
   | k | `b4hand` | yes | |
   | l | `_stk_depth` | yes | legal, although names that begin with an underscore are best left to the system libraries |

9. **Attributes of a data type.** Its domain (the set of values that belong to the type) and its set of operations (what can be done with those values).

10. **`short`, `int`, `long`.** All three hold integers; they differ in the amount of memory they may occupy and therefore in the range of values they can represent. The exact sizes depend on the machine; C guarantees only that `short` is no larger than `int` and `int` no larger than `long`, with at least 16 bits for `short` and `int` and at least 32 bits for `long`.

11. **ASCII.** American Standard Code for Information Interchange.

12. **Values of `bool`.** `TRUE` and `FALSE`.

13. **Reading a `double`.**

    ```c
    printf("Enter a value: ");
    x = GetReal();
    ```

    (The program must include `simpio.h`.)

14. **Displaying the variables.**

    ```c
    printf("%d\n", i);
    printf("%ld\n", l);
    printf("%g\n", f);
    printf("%g\n", d);
    printf("%c\n", c);
    printf("%s\n", s);
    ```

15. **Values and types.**

    | | Expression | Value | Type |
    |---|---|---|---|
    | a | `2 + 3` | 5 | `int` |
    | b | `19 / 5` | 3 | `int` |
    | c | `19.0 / 5` | 3.8 | `double` |
    | d | `3 * 6.0` | 18.0 | `double` |
    | e | `19 % 5` | 4 | `int` |
    | f | `2 % 7` | 2 | `int` |

16. **Unary minus vs. binary subtraction.** Unary minus has one operand, written after it, and yields the negation of that operand (`-x`). Binary subtraction has two operands, one on each side, and yields their difference (`x - y`). The unary operator also has a higher precedence.

17. **Truncation.** Discarding the fractional part of a number. It happens in integer division and when a floating-point value is converted to an integer; the result moves toward zero (it is not rounded).

18. **Precedence.**

    - a. `6 + 5 / 4 - 3` = 6 + 1 − 3 = **4**
    - b. `2 + 2 * (2 * 2 - 2) % 2 / 2` = 2 + ((2 × 2) % 2) / 2 = 2 + 0 = **2**
    - c. `10 + 9 * ((8 + 7) % 6) + 5 * 4 % 3 * 2 + 1` = 10 + 9 × 3 + ((20 % 3) × 2) + 1 = 10 + 27 + 4 + 1 = **42**
    - d. `1 + 2 + (3 + 4) * ((5 * 6 % 7 * 8) - 9) - 10` = 3 + 7 × ((30 % 7) × 8 − 9) − 10 = 3 + 7 × 7 − 10 = **42**

19. **Shorthand assignment.** Write the binary operator immediately before the equal sign: `variable op= expression;`, which means `variable = variable op (expression);`. For example `x += 2;` or `n /= 10;`.

20. **`++x` vs. `x++`.** Both add one to `x`. They differ in the value of the expression itself: `++x` increments first and yields the new value; `x++` yields the old value and increments afterwards.

21. **Short-circuit evaluation.** The operands of `&&` and `||` are evaluated from left to right and evaluation stops as soon as the result is known: if the left operand of `&&` is false, or the left operand of `||` is true, the right operand is not evaluated at all.

22. **Syntactic forms.**

    ```
    if (condition) statement

    if (condition) statement else statement

    switch (expression) {
      case constant1:
        statements
        break;
      case constant2:
        statements
        break;
      ...
      default:
        statements
        break;
    }

    while (condition) {
        statements
    }

    for (init; test; step) {
        statements
    }
    ```

23. **`switch`.** The expression in parentheses is evaluated once and its value is compared with the constants of the `case` clauses. If one of them matches, execution continues with the statements that follow that clause; if none matches, it continues with the statements after `default`, when there is one, and otherwise the whole statement does nothing. A `break` statement leaves the `switch`; without it, execution would run on into the statements of the next clause.

24. **Sentinel.** A special value, which cannot occur among the legitimate data, used to mark the end of a sequence of input values.

25. **`for` control lines.**

    - a. `for (i = 1; i <= 100; i++)`
    - b. `for (i = 0; i < 100; i += 7)`
    - c. `for (i = 100; i >= 0; i -= 2)`

26. **Function prototype.** A declaration of a function consisting of its header followed by a semicolon: the result type, the name and the types (and usually the names) of the parameters. It tells the compiler how the function is called before the definition of the function has been seen.

27. **Calling a function.** The argument expressions are evaluated in the caller. Fresh storage (a stack frame) is set aside for the parameters and the other local variables of the function. Each argument value is copied, in order, into the corresponding parameter, converting its type where necessary as an assignment would. The body of the function then runs until it reaches a `return` statement or its end. The value of the `return` expression, converted to the result type if needed, is passed back; the stack frame with all its local variables is discarded; and the caller goes on from the point of the call, using the returned value in its place.

28. **Stepwise refinement.** Also called top-down design: start from the program as a whole, express it in terms of a few major subtasks, make each of these a function, and repeat the same process on every function that is still complicated, until each piece is simple enough to be written directly.
