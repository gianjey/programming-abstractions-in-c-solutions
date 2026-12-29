# Chapter 11 – Symbol Tables: review questions

1. **Dictionaries and symbol tables.** A symbol table is a generalization of a dictionary. A dictionary associates a word with its definition; a symbol table associates an identifying tag (the key) with a value, which may be any data structure at all.

2. **Key.** The key is the tag that identifies an entry: the thing you supply in order to find the associated value, as the word is in a dictionary.

3. **Characteristic operations.** `Enter`, which associates a value with a key, and `Lookup`, which retrieves the value associated with a key.

4. **Types in `symtab.h`.** Keys are of type `string`; values are of type `void *`.

5. **Why no client-defined element type.** Besides being cumbersome, a `typedef` that fixes one value type has two drawbacks here: (a) symbol tables are used far more often than stacks or queues, and a single program commonly needs several tables with different value types, which one type definition cannot serve; (b) `Lookup` needs a sentinel in the value domain to report an undefined key, and an atomic type such as `int` has no value to spare for that purpose. Using `void *` solves both problems.

6. **`void *` keys.** Keys and values are not treated symmetrically. A value is only stored and returned, so the implementation needs to know nothing about it. A key must be compared with other keys (and, with hashing, converted into a hash code), and the implementation cannot do either to data it knows only as an untyped pointer.

7. **Integer keys.** Convert each integer into a string, for example with `IntegerToString`, and use that string as the key.

8. **Undefined entries.** `Lookup` returns the constant `UNDEFINED`, exported by `genlib.h`, which is the address of a variable private to the library and so can never be a legitimate client pointer. `NULL` was rejected because a client may well want to store `NULL` as a value, and then there would be no way to tell "the value is `NULL`" from "no value was ever entered".

9. **False.** Binary search makes `Lookup` run in O(log N) time, but `Enter` remains O(N): it can find the position in O(log N), but inserting a new key means shifting the following elements to keep the array sorted.

10. **Dictionary analogue of hashing.** The thumb tabs on the edge of a dictionary: instead of searching the whole book you go straight to the section for the first letter of the word and search only there. Hashing does the same with a function that sends each key directly to one of many short lists.

11. **First character as hash code.** Keys are far from uniformly distributed over their first characters: a few letters start many keys and most of the 256 character codes never occur. Some lists would therefore become long while most stay empty, so the speedup would be much smaller than the number of lists suggests and would depend on how common the first character of each key is. (All keys with the same first letter collide, and the number of buckets is fixed at 256.)

12. **Bucket and collision.** A bucket is one element of the hash table array, holding the (linked list of the) entries whose keys have that hash code. A collision occurs when two or more different keys hash to the same bucket.

13. **`FindCell`.** It receives a pointer to the first cell of a bucket chain and a key, and walks down the chain, following the `link` fields, until it reaches either a cell whose key is equal to the given key or the end of the chain. It returns the pointer it stopped at: the address of the matching cell, or `NULL` if the key is not in the chain. Both `Lookup` and `Enter` use it.

14. **`Multiplier`.** On each cycle the hash code accumulated so far is multiplied by this constant before the next character is added. This scrambles the bits so that the result depends on the position of every character, not just on their sum; without it, similar keys (permutations such as `abc` and `cba`, or `a3`, `b2`, `c1`) would collide. Its value affects only the performance, not the correctness, of the table.

15. **Random hash function.** A hash function must be deterministic: the same key must always give the same bucket. With a random result, `Lookup` would search a different bucket from the one in which `Enter` stored the key and would almost never find it (and `Enter` would create duplicates).

16. **Time-space tradeoff.** More buckets mean a lower load factor, shorter chains and faster `Lookup` and `Enter`, but more memory spent on the array, much of it for empty buckets. Fewer buckets save space at the cost of longer chains and slower operations.

17. **Rehashing.** Enlarging a hash table that has become too full: a bigger array of buckets is allocated and, because the hash codes depend on the number of buckets, every key of the old table is entered again in the new one.

18. **`counterT`.** Values in the table must be pointers (`void *`), so the count has to live in a record to which the table holds a pointer. The pointer also lets the program increment the count in place after a single `Lookup`. An `int` is not a pointer, cannot portably be stored in a `void *`, and has no spare value to stand for `UNDEFINED`.

19. **Missing capability.** There is no way to go through all the entries of the table (for example to display every key with its value): the client can only ask about keys it already knows. The final interface adds `MapSymbolTable` for this purpose (and iterators provide the same capability).

20. **Functions as data.** Clients can specify operations as well as data, which makes it much easier to design effective, general interfaces: one implementation (`PlotFunction`, `qsort`, `MapSymbolTable`) can work with any function or any data type because the client supplies the behavior that varies. The technique also underlies object-oriented programming.

21. **`stringFnT`.** It defines `stringFnT` as the type "pointer to a function that takes one `string` argument and returns a `string`", that is, the class of functions mapping a string to a string. Examples from `strlib.h`: `ConvertToLowerCase`, `ConvertToUpperCase`, `CopyString`.

22. **No arguments, no result.** `typedef void (*procT)(void);` (the chapter's `commandFnT` is defined in exactly this way).

23. **Parameters of `qsort`.**
    - `void *array`: the address of the first element; `void *` because the element type is unknown to `qsort`.
    - `int n`: the number of elements, since a pointer does not carry the length of the array.
    - `int elementSize`: the size of an element in bytes, needed to compute the address of each element (`(char *) array + k * elementSize`) and to move elements.
    - `cmpFnT cmpFn`: the comparison function; only the client knows how two values of its type are ordered, so `qsort` calls this function with pointers to two elements.

24. **`StringCompare`/`strcmp` and `qsort`.** Their prototypes take two strings (`char *`), whereas a comparison function must have the type `int (*)(const void *, const void *)`, so the function pointer types are incompatible. More fundamentally, `qsort` passes pointers to the array elements; in an array of strings these are pointers to strings (`char **`), not the strings themselves, so `strcmp` would compare the bytes of the pointers. A wrapper such as `StringCmpFn`, which dereferences its arguments first, is required.

25. **Callback and mapping functions.** A callback function is a function that the client passes to an implementation so that the implementation can call back to the client when it needs a client-specific operation. A mapping function is a function exported by an interface that applies a client-supplied callback function to every element of a collection (for example, `MapSymbolTable`).

26. **`clientData`.** It lets the client pass additional information of its own through the implementation to the callback function (an output file, a pointer to a variable to update, and so on), since the callback cannot see the local variables of the function that started the mapping. It also lets a callback retain state between successive calls. A client that does not need it passes `NULL`.

27. **Iterators and mapping functions.** With a mapping function the loop is inside the implementation and the client's code for each element must be packaged as a separate callback function, which can share data with its caller only through `clientData`. With an iterator the client writes the loop itself and asks for one element at a time, so the body of the loop stays in the function that needs it, has direct access to its local variables and can be left early. That is why iterators are easier to use.

28. **Iterator idiom.**

    ```c
    iterator = NewIterator(table);
    while (StepIterator(iterator, &key)) {
        /* code that uses the value of key */
    }
    FreeIterator(iterator);
    ```

29. **Building the whole list in `NewIterator`.** (a) Such iterators are easier to implement, which matters when the abstraction is extended to other types. (b) Since a list is being built anyway, delivering the values in a logical order (the keys sorted alphabetically) costs little extra. (c) The list is a snapshot of the table, so the body of the loop can change the table (add symbols, for instance) without affecting the iteration.

30. **Command dispatch with function pointers.** Each command name is entered as a key in a symbol table whose value contains a pointer to the function that implements the command. To execute a command, the program looks its name up in the table and calls the function through the pointer it finds; if the name is undefined, it reports an error.

31. **`commandEntryT`.** ANSI C does not guarantee that a pointer to a function is compatible with `void *`, the type of the values in a symbol table. The function pointer is therefore stored in a structure, and the address of the structure (a data pointer, which is compatible with `void *`) is stored in the table. This keeps the program portable.

32. **Dispatch tables versus skip chains.** (a) Efficiency: a skip chain tests the commands one after another, in linear time, while the hash table finds the command in constant time on average. (b) Readability: the cascading `if` grows long and unwieldy, whereas the table-driven functions stay short. (c) Extensibility: adding a command takes one function and one line in the initialization, and commands can even be added while the program runs.
