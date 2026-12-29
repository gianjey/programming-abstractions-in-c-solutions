# Chapter 8 — Abstract Data Types: review questions

1. **False.** An abstract data type is defined by its behavior — the operations that can be performed on it — and not by its representation, which is hidden from the client.

2. **Simplicity:** the client has fewer details to understand because the representation is hidden. **Flexibility:** the implementer may change the representation at any time, as long as the interface stays the same. **Security:** the interface is a wall that prevents the client from manipulating the underlying data in unexpected ways (and protects the client from the implementation).

3. Stack contents (bottom on the left, top on the right):

   | Operation | Value popped | Stack afterwards |
   |-----------|--------------|------------------|
   | push A    |              | A                |
   | push B    |              | A B              |
   | pop       | B            | A                |
   | push C    |              | A C              |
   | push D    |              | A C D            |
   | pop       | D            | A C              |
   | pop       | C            | A                |
   | push E    |              | A E              |
   | pop       | E            | A                |
   | pop       | A            | (empty)          |

   The pops produce B, D, C, E, A, in that order; the stack ends up empty.

4. Function calls: every call pushes a frame with the parameters, local variables and return address of the function, and returning pops it, so that calls return in the opposite order from the one in which they were made (this is what makes recursion work). Other examples: evaluating expressions in a calculator or compiler, checking that brackets are balanced, undoing operations.

5. *Reverse Polish notation.* It is a way of writing expressions in which each operator comes after the operands to which it applies (`50.0 1.5 * 3.8 2.0 / +`), named after the Polish logician Jan Łukasiewicz, who invented the prefix form of which it is the reverse. It needs no parentheses and is evaluated naturally with a stack.

6. The ability to apply the same function, or to use the same abstraction, with values of different types: a polymorphic stack package would work for stacks of integers, of strings, of records and so on.

7. The interface never names the element type directly: it is written entirely in terms of a type called `stackElementT`, defined by a single `typedef` at the top of `stack.h`. The exported version binds it to `void *`; a client that needs another base type makes a private copy of the package and edits that one line.
   - *Advantages:* the dependence on the base type is confined to one definition; clients happy with pointers can use the library version unchanged, and with `void *` it can hold any pointer type; a client that needs, say, `double` gets a type-checked stack of doubles without allocating memory for each value.
   - *Limitations:* it is not true polymorphism. With `void *` only pointer values can be stored, so basic types must be allocated on the heap and the compiler cannot check that what is popped has the type that was pushed. Changing the definition requires access to the source and a recompilation, and since there is only one `stackElementT`, a program cannot use stacks of two different base types unless it duplicates the package under different names.

8. `void *`.

9. In the interface: `typedef struct nameCDT *nameADT;` — the abstract type is a pointer to a structure whose contents are not given (an incomplete, or opaque, type). In the implementation the concrete type is defined by completing the structure: `struct nameCDT { field declarations };`.

10. The identifier that follows the keyword `struct` (for example `stackCDT` in `struct stackCDT`). It gives the structure type a name of its own, so that the type can be referred to as `struct tag` — even before, or without, the definition of its fields, which is what makes it possible to declare a pointer to it in an interface.

11. `NewStack`, `FreeStack`, `Push`, `Pop`, `StackIsEmpty`, `StackIsFull` and `StackDepth`. (Figure 8-1 also lists an eighth function, `GetStackElement`, which the interface itself describes as not being a fundamental stack operation: it is there mainly for debugging and for displaying the stack.)

12. Both are O(1): each performs a fixed number of operations whatever the number of elements in the stack.

13. Because it depends on the representation rather than on the behavior of the type: if the implementer renamed the field or changed the data structure (for example to a linked list without a counter), the client program would stop working, and a client with access to the fields could also corrupt them. The interface provides `StackDepth` for this purpose. With the interface of Figure 8-1 the mistake is impossible: `stackADT` is a pointer to an incomplete structure type, so the compiler does not know its fields and rejects `stack->count` in client code.

14. To remove the arbitrary limit on the size of a stack. With a static array the capacity (`MaxStackSize`) is fixed when the package is compiled: it is either wasteful or too small, and pushing on a full stack is an error. With a dynamic array the stack can allocate a larger array (doubling its size) whenever it fills up, so it grows as needed, limited only by the available memory — and the change does not affect clients at all.

15. State information that a module maintains between calls and keeps private to itself (typically in static global variables), so that clients can affect it only through the functions the module exports.

16. A module that keeps its state in global variables has exactly one copy of that state, so a program can use only one instance of the abstraction at a time (one scanner, one stack). When the state lives in an ADT, each value of the type is a separate instance with its own private data, and clients can create as many as they need and use them simultaneously.

17. (1) Create a scanner with `NewScanner`. (2) Give it the string to be scanned with `SetScannerString`. (3) Read the tokens one at a time with `ReadToken`, normally in a loop controlled by `MoreTokensExist`. (4) When all processing is finished (the same scanner can be reused for other strings by calling `SetScannerString` again), release it with `FreeScanner`.

18. The empty string (`""`).

19. They make sure the scanner and its client never share storage. `SetScannerString` stores a private copy of the client's string, so the scanner keeps working even if the client later changes or frees the original. `ReadToken` returns a copy of the empty string at the end of the input so that every token it returns, like those produced by `SubString`, is freshly allocated heap memory that belongs to the client, which can treat (and free) all tokens in the same way.
