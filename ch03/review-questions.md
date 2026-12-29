# Chapter 3 — Libraries and Interfaces: review questions

1. **Terms.**
   - *Interface*: the boundary between a library and the programs that use it; it tells the client what the library offers and hides how it is done.
   - *Package*: the software that makes up a library, i.e. the interface (`.h` file) together with its implementation (`.c` file).
   - *Abstraction*: the conceptual model the library presents, which lets the client think about the facility without its details.
   - *Implementation*: the code that actually carries out the operations promised by the interface.
   - *Client*: a program (or programmer) that uses the library through its interface.

2. The implementer must know *how* each operation works and all the underlying details, but cannot know what the clients will do with it. The client only needs to know *what* the operations do and how to call them, and should neither know nor depend on how they are carried out.

3. As header files (`.h` files), which clients read with `#include`.

4. Function prototypes, constant definitions and type definitions.

5. An interface should be unified, simple, sufficient, general and stable.

6. Clients are written against the interface. If it changes, every client has to be revised (or at least checked and recompiled); if it stays the same, the implementation can be improved freely without disturbing any client.

7. Adding new entries (functions, types, constants) to an interface without changing the existing ones, so that existing clients keep working unchanged.

8. The interface is the only part of a package that the client reads, so its comments are the client's documentation: they must say everything needed to use each entry.

9. False. They should explain how to *use* each function; implementation details belong in the `.c` file and should be hidden from the client.

10. ```c
    #ifndef _magic_h
    #define _magic_h

    /* contents of the interface */

    #endif
    ```
    These lines make sure the compiler reads the contents only once, even if the header is included several times (directly or through other headers) in the same compilation; without them the second inclusion would redefine the same types.

11. Because they are produced by a deterministic algorithm: each value is computed from the previous one, so the sequence is perfectly predictable in principle. It only *behaves* statistically like a random sequence.

12. `RandomInteger(1000, 9999)`

13. No. The function is called only once and its value is stored in both variables, so the two dice would always show the same number. Two separate calls are needed.

14. The generator always starts from the same internal starting value unless told otherwise. This is deliberate: a program that behaves identically on each run can be debugged, since any failure is repeatable.

15. The initial value from which the generator computes its sequence. A different seed gives a different sequence; `Randomize` sets the seed from the system clock (`srand((int) time(NULL))`).

16. (1) *Normalize* the value to a real number `d` with 0 ≤ d < 1, by dividing by `(double) RAND_MAX + 1`; (2) *scale* it by multiplying by the size of the range, `high - low + 1`; (3) *truncate* the result to an integer; (4) *translate* it by adding `low`.

17. By the null character (`'\0'`, the character whose code is 0) stored right after the last character of the string.

18. Array view:
    ```c
    for (i = 0; str[i] != '\0'; i++) { ... str[i] ... }
    ```
    Pointer view:
    ```c
    for (cp = str; *cp != '\0'; cp++) { ... *cp ... }
    ```

19. With `string.h` the client is responsible for the memory: the functions write into character arrays the client must supply and make large enough. With `strlib.h` strings are abstract values: each function allocates the memory for its result dynamically and returns a new string, never modifying its arguments.

20. It compares the two *pointers*, so it is true only if `s1` and `s2` refer to the very same memory location. Two different copies of the same characters compare as unequal.

21. `s2` is the source, `s1` the destination (the order mirrors the assignment `s1 = s2`).

22. Writing more characters into a character array than it has room for, so that the data spills over into whatever memory follows it. The language does not detect it, and the consequences are unpredictable.

23. `strcmp(s1, s2) == 0`

24. a. `5`  
    b. `0`  
    c. `1`  
    d. `'C'`  
    e. `"12.00"`  
    f. `"2"`  
    g. `"ABCD"`  
    h. `""` (p1 > p2)  
    i. `"DE"` (p2 is cut down to the last position)  
    j. `"D"`

25. a. `FALSE`  
    b. `0`  
    c. positive  
    d. negative (upper-case letters come before lower-case ones in ASCII)  
    e. `3`  
    f. `9`  
    g. `2`  
    h. `-1` (the long string is being sought inside the short one)  
    i. `"catch-22"`  
    j. `"3.14"`

26. A `FILE *` value is the handle through which a program refers to an open file: it points to a structure in which the I/O library keeps what it needs to know about the file (position, buffer, status). No: the structure differs from system to system and programmers need not understand it; they just pass the pointer to the `stdio.h` functions.

27. Establishing the association between a file-pointer variable in the program and an actual file known to the operating system, so that data can then be transferred.

28. It is the *mode*, which says how the file will be used. `"r"`: open an existing file for reading. `"w"`: open for writing, creating the file if necessary and discarding any previous contents. `"a"`: open for appending, so that new data is written after the existing contents (the file is created if it does not exist).

29. By returning `NULL` instead of a file pointer; the caller must test for it.

30. `stdin`, the standard input, from which user input is read (normally the keyboard); `stdout`, the standard output, to which normal output goes (normally the screen); `stderr`, the standard error, to which error messages are written so that they are seen even if the output is redirected.

31. `getc` returns the special value `EOF`. Since `EOF` is not a character value, the result of `getc` must be stored in an `int`, not a `char`, before testing it: `while ((ch = getc(infile)) != EOF)`.

32. It pushes a character back onto the input file so that the next read gets it again. It is used when a program must read one character too many to find out that something has ended.

33. (1) Open the original file for input; (2) open a temporary file, with a different name, for output; (3) copy the input file to the temporary file, making the changes on the way; (4) close both files; (5) delete the original file; (6) rename the temporary file with the original name.

34. `ReadLine` (from `simpio.h`) allocates the memory for the line itself, so lines of any length work; it returns the line as a new string without the final newline and returns `NULL` at the end of the file. `fgets` stores the characters in an array supplied by the caller and reads at most the given size minus one, so a long line is split; it keeps the newline character in the buffer, and it returns `NULL` at the end of the file.

35. The value is not written in the control string but taken from the argument list: `printf` uses the next (integer) argument as the width or precision, before the value to be displayed. For example `printf("%*d", width, n)`.

36. False. `scanf` is hard to use correctly and a constant source of errors (forgotten `&`, poor recovery from bad input); the book avoids it in favour of reading lines and converting them.

37. a. false (0): the integer 7 is the code of the bell character, not of a digit  
    b. true (nonzero)  
    c. true (nonzero)  
    d. `'7'` (nonletters are returned unchanged)  
    e. `'A'`  
    f. `'a'`

38. Multiply the angle in degrees by π / 180.
