# Chapter 14 - Expression Trees: review questions

1. **Interpreter vs compiler.** A compiler translates the source program into machine instructions that the hardware executes later, as a separate step. An interpreter never produces such a translation: it reads the program and carries out its operations directly, as it goes.

2. **Read-eval-print loop.** The cycle at the heart of an interpreter: read an expression from the user, evaluate it, print the result, and repeat.

3. **Three phases of reading an expression.**
   - *Input*: get a line of text from the user.
   - *Lexical analysis*: divide the line into tokens (numbers, names, operators).
   - *Parsing*: check that the tokens form a legal expression and work out its structure.

4. **Recursive definition.** A sequence of symbols is an expression if it is
   1. an integer constant,
   2. a variable name,
   3. an expression enclosed in parentheses, or
   4. two expressions separated by an operator.

5. **Which lines are expressions.**
   - a. `(((0)))` - legal (rule 1, then rule 3 three times).
   - b. `2x + 3y` - not legal: `2x` and `3y` are neither constants nor names, and there is no operator between `2` and `x`.
   - c. `x - (y * (x / y))` - legal.
   - d. `-y` - not legal: every operator needs an expression on each side; there is no unary minus.
   - e. `x = (y = 2 * x - 3 * y)` - legal.
   - f. `10 - 9 + 8 / 7 * 6 - 5 + 4 * 3 / 2 - 1` - legal.

6. **Parse trees with the usual precedence.** Every node below is an `exp`; a node with three children is rule 3 `( exp )` or rule 4 `exp op exp`, a leaf is rule 1 or 2.

   a. `(((0)))`

   ```
   exp
   ├─ (
   ├─ exp
   │  ├─ (
   │  ├─ exp
   │  │  ├─ (
   │  │  ├─ exp ── 0
   │  │  └─ )
   │  └─ )
   └─ )
   ```

   c. `x - (y * (x / y))`

   ```
   exp
   ├─ exp ── x
   ├─ -
   └─ exp
      ├─ (
      ├─ exp
      │  ├─ exp ── y
      │  ├─ *
      │  └─ exp
      │     ├─ (
      │     ├─ exp
      │     │  ├─ exp ── x
      │     │  ├─ /
      │     │  └─ exp ── y
      │     └─ )
      └─ )
   ```

   e. `x = (y = 2 * x - 3 * y)`

   ```
   exp
   ├─ exp ── x
   ├─ =
   └─ exp
      ├─ (
      ├─ exp
      │  ├─ exp ── y
      │  ├─ =
      │  └─ exp
      │     ├─ exp
      │     │  ├─ exp ── 2
      │     │  ├─ *
      │     │  └─ exp ── x
      │     ├─ -
      │     └─ exp
      │        ├─ exp ── 3
      │        ├─ *
      │        └─ exp ── y
      └─ )
   ```

   f. `10 - 9 + 8 / 7 * 6 - 5 + 4 * 3 / 2 - 1`, which groups as `((((10 - 9) + ((8 / 7) * 6)) - 5) + ((4 * 3) / 2)) - 1`

   ```
   exp
   ├─ exp
   │  ├─ exp
   │  │  ├─ exp
   │  │  │  ├─ exp
   │  │  │  │  ├─ exp ── 10
   │  │  │  │  ├─ -
   │  │  │  │  └─ exp ── 9
   │  │  │  ├─ +
   │  │  │  └─ exp
   │  │  │     ├─ exp
   │  │  │     │  ├─ exp ── 8
   │  │  │     │  ├─ /
   │  │  │     │  └─ exp ── 7
   │  │  │     ├─ *
   │  │  │     └─ exp ── 6
   │  │  ├─ -
   │  │  └─ exp ── 5
   │  ├─ +
   │  └─ exp
   │     ├─ exp
   │     │  ├─ exp ── 4
   │     │  ├─ *
   │     │  └─ exp ── 3
   │     ├─ /
   │     └─ exp ── 2
   ├─ -
   └─ exp ── 1
   ```

7. **Ambiguous ones.** e and f. In e the part `y = 2 * x - 3 * y` has four operators with no parentheses between them, and in f there are nine; rule 4 can split each of them at any operator, so several parse trees exist. Expressions a and c are fully determined by their parentheses (at most one operator per parenthesized group), so each has a single parse tree.

8. **Parse trees vs expression trees.** A parse tree records how the grammar rules were applied to the text: it has a node for every application of a rule and keeps every token, parentheses included. An expression tree keeps only what the expression means: operators in the interior nodes, constants and names in the leaves. Parentheses and the intermediate `exp` nodes disappear, because the shape of the tree already gives the order of the operations.

9. **Three node types.** Integer nodes (a constant), identifier nodes (a variable name) and compound nodes (an operator applied to two subexpressions).

10. **Functions exported by `exp.h`.** The constructors `NewIntegerExp`, `NewIdentifierExp`, `NewCompoundExp` and the selectors `ExpType`, `ExpInteger`, `ExpIdentifier`, `ExpOperator`, `ExpLHS`, `ExpRHS`.

11. **Why `ParseExp` and `EvalExp` are elsewhere.** The parser and the evaluator are phases of the interpreter in their own right, and are kept in separate modules (`parser.h`, `eval.h`) because:
    - that is how real interpreters are organized, so the example shows how the pieces fit together;
    - the program is easier to maintain and extend if the module structure is right from the start;
    - a separate module can be replaced by another implementation (the chapter itself gives two parsers) without touching the expression type.

12. **`union` vs `struct`.** In a `struct` every member has its own storage, one after the other, and all members hold values at the same time. In a `union` all members share the same storage, which is as large as the largest member, so only one member holds a meaningful value at any time.

13. **Size of `u`.** 8 bytes: the size of the largest member, the `double` (the `int` needs 2 and the `string`, a pointer, 4).

14. **Layout of `u`.** All three members start at the same address and overlap:

    ```
    byte:        0    1    2    3    4    5    6    7
               +----+----+----+----+----+----+----+----+
    intRep     |#########|                             |
    stringRep  |###################|                   |
    doubleRep  |#######################################|
               +----+----+----+----+----+----+----+----+
    ```

15. **Tagged union.** A union stored in a record together with a field (the tag, or type code) that says which member of the union is currently in use. The tag is what makes the union usable safely: the union alone gives no way to know how to interpret its bits, while with the tag one type can represent several alternative forms and the code can test which one it has - exactly what the nodes of an expression tree need.

16. **Why `expressionCDT` is defined as a single unit.** If the union were given its own type name, a programmer could declare a value of that union type without the tag and pass it around, and nothing could tell what it contains. With the union nested, unnamed, inside the record, a union value can never exist apart from its type code.

17. **Structure diagram of `y = (x + 1) / (x - 2)`.** Four operators, so four compound nodes, plus two identifier nodes for the two `x`, one for `y` and two integer nodes. As in Figure 14-4 every node is four words: the type code and the three words of the value field, of which integer and identifier nodes use only the first. Each row below is one node; `--> Nk` is a pointer to node Nk, and the indentation shows the tree.

    ```
          type code        value (3 words)
        +----------------+-----+--------+--------+
    N1  | CompoundType   |  =  | --> N2 | --> N3 |
        +----------------+-----+--------+--------+
          +----------------+-----+--------+--------+
    N2    | IdentifierType |  y  |        |        |
          +----------------+-----+--------+--------+
          +----------------+-----+--------+--------+
    N3    | CompoundType   |  /  | --> N4 | --> N7 |
          +----------------+-----+--------+--------+
            +----------------+-----+--------+--------+
    N4      | CompoundType   |  +  | --> N5 | --> N6 |
            +----------------+-----+--------+--------+
              +----------------+-----+--------+--------+
    N5        | IdentifierType |  x  |        |        |
              +----------------+-----+--------+--------+
              +----------------+-----+--------+--------+
    N6        | IntegerType    |  1  |        |        |
              +----------------+-----+--------+--------+
            +----------------+-----+--------+--------+
    N7      | CompoundType   |  -  | --> N8 | --> N9 |
            +----------------+-----+--------+--------+
              +----------------+-----+--------+--------+
    N8        | IdentifierType |  x  |        |        |
              +----------------+-----+--------+--------+
              +----------------+-----+--------+--------+
    N9        | IntegerType    |  2  |        |        |
              +----------------+-----+--------+--------+
    ```

    In a compound node the three value words are the operator, the pointer to the left subexpression and the pointer to the right subexpression. In an identifier node the first value word is really a pointer to the characters of the name. N5 and N8 are two distinct nodes with equal contents.

18. **Why grammars are useful.** A grammar states the syntax of the language precisely, as rules that derive each construct from simpler ones. Such a description can be turned almost mechanically into a parser (by hand, as in recursive descent, or by a parser generator), which replaces ad hoc, error-prone parsing code with a systematic method.

19. **BNF.** Backus-Naur Form, after John Backus and Peter Naur.

20. **Terminal vs nonterminal.** A terminal symbol appears in the token stream itself: a specific token such as `(`, or a class of tokens such as *integer* or *identifier*; each terminal matches exactly one token. A nonterminal (E, T) stands for an abstract syntactic class, is defined by the rules of the grammar and usually matches a whole sequence of tokens.

21. **Iversonian precedence.** Operators are applied strictly right to left: `1 + (4 * (3 / (2 - 1)))` = 1 + (4 * (3 / 1)) = 1 + 12 = **13**.

22. **Standard precedence.** `((1 + ((4 * 3) / 2)) - 1)` = 1 + 6 - 1 = **6**.

23. **Recursive-descent parser.** A parser written as a set of mutually recursive functions, one for each nonterminal of the grammar; each function reads the tokens that match its rules, calling the functions of the nonterminals that appear in them (`ReadE` and `ReadT` in the chapter).

24. **Second argument of `ReadE`.** It is the precedence of the operator whose right operand is being read (0 at the top level or inside parentheses). `ReadE` absorbs only operators with a higher precedence; when it meets one whose precedence is lower or equal it stops and gives it back, so that the caller applies its own operator first.

25. **Is `EvalExp` recursive?** Yes. It does not call itself directly, but it calls `EvalCompound`, which calls `EvalExp` on the two subexpressions: the recursion is mutual.

26. **Why `=` is special in `EvalCompound`.** For the other operators both operands are evaluated and combined. In an assignment the left operand must not be evaluated: it is the name of the variable that receives the value (and it may not even have a value yet). So only the right side is evaluated, and the result is stored under the name taken from the left side.
