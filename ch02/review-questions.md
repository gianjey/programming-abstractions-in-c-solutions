# Chapter 2 – Data Types in C: review questions

1. **Pointer, array, record.** A *pointer* is a data value that is the address in memory of another piece of data. An *array* is an ordered, homogeneous collection of values: all its elements have the same type and each is selected by an integer index. A *record* is a heterogeneous collection of values (its fields, each with a name and possibly a different type) that together form one logical unit.

2. **`polygonT`.**

   ```c
   typedef enum { Triangle, Square, Pentagon, Hexagon, Octagon } polygonT;
   ```

   To make each constant equal to the number of sides, give the values explicitly:

   ```c
   typedef enum {
       Triangle = 3, Square = 4, Pentagon = 5, Hexagon = 6, Octagon = 8
   } polygonT;
   ```

   (`Square`, `Pentagon` and `Hexagon` could be left without a value, since each constant is one more than the previous one; `Octagon = 8` is needed because 7 is skipped.)

3. **Enumeration type instead of `#define`.** (a) The programmer does not have to choose the internal codes by hand. (b) The type has a name of its own, so declarations say what a variable means instead of just `int`, which makes the program easier to read. (c) On many systems debugging is easier, because the compiler passes the names of the constants to the debugger, which can then show `January` rather than `1`.

4. **True.** Enumeration types, characters and the integer types are all scalar types; a scalar value used in an expression is converted to its underlying integer, so every integer operation applies.

5. **`LeftFrom`.** For `North`, whose internal value is 0, `dir - 1` is –1, and `-1 % 4` is –1 in C (on older compilers the result for a negative operand was not even defined), which is not a legal `directionT`; the answer should be `West` (3). Add 3 instead of subtracting 1, so the left operand is never negative:

   ```c
   directionT LeftFrom(directionT dir)
   {
       return ((dir + 3) % 4);
   }
   ```

6. **`typedef`.** It gives a new name to a type. Write a declaration exactly as if you were declaring a variable of the type you want, and put `typedef` in front: the identifier that would have been the variable becomes instead the name of that type, usable from then on like any built-in type name.

7. **Bit, byte, word, address.** A *bit* is the smallest unit of information, a single binary digit that is either 0 or 1. A *byte* is a group of eight bits, the unit large enough to hold one character. A *word* is a larger group of bytes (often four), usually the size the machine uses for an integer. An *address* is the number that identifies a byte in memory; bytes are numbered consecutively from 0, and a value occupying several bytes is identified by the address of its first byte.

8. **False.** The size of an `int` depends on the machine and the compiler (two bytes on some systems, four on most current ones, possibly more).

9. **True.** By definition `sizeof(char)` is 1: a `char` always occupies exactly one byte.

10. **`sizeof`.** It gives the number of bytes needed to store a value. It can be applied to a type name in parentheses, `sizeof(int)`, or to an expression, `sizeof x`, in which case the result is the size of the type of that expression (the expression is not evaluated).

11. **Four uses of pointers.** (a) They let you refer to a large data structure in a compact way, by its address. (b) They make it easy to share data between different parts of a program. (c) They make it possible to reserve new memory while the program runs. (d) They can record relationships among data items, for example that one item follows another.

12. **Lvalue.** An expression that refers to a memory location capable of holding data, and that can therefore appear on the left of an assignment: a simple variable, an array element such as `a[i]`, a field such as `r.f`, a dereferenced pointer `*p`. Constants and arithmetic results such as `x + 1` are values but not lvalues.

13. `p1` is a pointer to `int` (`int *`); `p2` is a plain `int`. The asterisk belongs to the variable that follows it, not to the type.

14. `bool *pFlag;`

15. `&` (address-of), which yields the address of an lvalue, and `*` (value-pointed-to), which yields the lvalue a pointer points to. Applying `*` is called *dereferencing*.

16. **Pointer assignment vs. value assignment.** Pointer assignment, `p1 = p2;`, copies the address: afterwards the two pointers point to the same location and the data are untouched. Value assignment, `*p1 = *p2;`, copies the data from the location `p2` points to into the location `p1` points to: the pointers do not change and still refer to two separate locations, which now hold equal values.

17. **Memory diagrams.**

    After `v1 = 10; v2 = 25; p1 = &v1; p2 = &v2;`

    ```
    v1 [ 10 ] <---- p1
    v2 [ 25 ] <---- p2
    ```

    After `*p1 += *p2;` (the value of `v2` is added to `v1`)

    ```
    v1 [ 35 ] <---- p1
    v2 [ 25 ] <---- p2
    ```

    After `p2 = p1;` (both pointers now point to `v1`)

    ```
    v1 [ 35 ] <---- p1, p2
    v2 [ 25 ]
    ```

    After `*p2 = *p1 + *p2;` (35 + 35 is stored in `v1`)

    ```
    v1 [ 70 ] <---- p1, p2
    v2 [ 25 ]
    ```

18. `NULL` is represented internally as the address 0.

19. **Call by reference.** Instead of passing a copy of a value, the caller passes the address of a variable (`&x`) and the function declares the parameter as a pointer; by dereferencing it the function can read and change the caller's own variable. This is how a function in C returns results through its arguments.

20. **Array declarations.**

    ```c
    #define NReals    100
    #define NFlags     16
    #define MaxLines 1000

    double realArray[NReals];
    bool inUse[NFlags];
    string lines[MaxLines];
    ```

21. **`squares`.**

    ```c
    #define NSquares 11

    int squares[NSquares];
    int i;

    for (i = 0; i < NSquares; i++) {
        squares[i] = i * i;
    }
    ```

22. The *allocated size* is the number of elements given in the declaration, i.e. the room reserved for the array, which is fixed. The *effective size* is the number of elements actually in use at a given moment; it is kept in a separate variable and can be at most the allocated size.

23. **`int rectangular[2][3]`** is stored row by row, four bytes per element:

    ```
    1000  rectangular[0][0]
    1004  rectangular[0][1]
    1008  rectangular[0][2]
    1012  rectangular[1][0]
    1016  rectangular[1][1]
    1020  rectangular[1][2]
    ```

    The array occupies addresses 1000 to 1023.

24. **Chessboard.** `char board[8][8];` The simplest way to set the starting position is a static initializer written at the declaration, one inner list per row:

    ```c
    static char board[8][8] = {
        { 'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R' },
        { 'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P' },
        { '-', '-', '-', '-', '-', '-', '-', '-' },
        { '-', '-', '-', '-', '-', '-', '-', '-' },
        { '-', '-', '-', '-', '-', '-', '-', '-' },
        { '-', '-', '-', '-', '-', '-', '-', '-' },
        { 'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p' },
        { 'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r' }
    };
    ```

    The alternative is to assign the elements at run time: a pair of nested `for` loops that fills rows 2–5 with `'-'`, rows 1 and 6 with `'P'` and `'p'`, and copies the back rows from the string `"RNBQKBNR"` (in lower case for row 7).

25. **`&intArray[j + 3]`.** The computer adds 3 to the value of `j` to get the index, multiplies the index by the size of an `int` (4 on most machines) to get a byte offset, and adds that offset to the base address of `intArray`. The resulting address is the value of the expression; the element itself is never fetched.

26. `arr[2]` is the *value* (an lvalue) of the third element of the array. `arr + 2` is a *pointer*: the address of that element, identical to `&arr[2]`. Hence `arr[2]` is the same as `*(arr + 2)`.

27. 1000 + 5 × 8 = **1040**.

28. **False.** `p++` makes `p` point to the next element, so the address grows by the size of the base type (by 1 only when that type is `char`).

29. **Declaring a record variable.** First define the record type: a `typedef struct { ... } nameT;` that lists the fields with their types and names. Then declare a variable of that type, `nameT var;`, like any other variable.

30. **`*p.cost`.** The dot operator has higher precedence than `*`, so the expression means `*(p.cost)`: it tries to select a field from `p`, which is a pointer and not a record, and is illegal. Write `(*p).cost` or, better, `p->cost`.

31. **The heap.** The pool of unallocated memory available to a program while it runs, from which it can obtain blocks on request (dynamic allocation). It is the memory left between the area that holds the program and its global variables and the stack, which holds local variables.

32. **`void *`.** It is the type of a general pointer: an address whose base type is not specified. It lets a function such as `malloc` return, or accept, a pointer that can refer to data of any type. A `void *` cannot be dereferenced; it is converted to a specific pointer type (C does this automatically on assignment) before use.

33. **genlib allocation functions.**
    - `GetBlock(nbytes)` allocates a block of `nbytes` bytes from the heap and returns its address as a `void *`; unlike `malloc`, it reports an error itself if no memory is available, so the result need not be checked.
    - `FreeBlock(ptr)` returns to the heap a block previously obtained with `GetBlock`.
    - `New(type)`, where `type` is a pointer type, allocates enough space for the value the pointer type points to and returns a pointer of that type, e.g. `emp = New(employeeT);`.
    - `NewArray(n, type)` allocates an array of `n` elements of the given type and returns a pointer to its first element, e.g. `arr = NewArray(10, int);`.

34. **Garbage collection.** A strategy in which the run-time system, not the programmer, finds the heap memory the program can no longer reach and reclaims it automatically, so the program never has to free memory explicitly.
