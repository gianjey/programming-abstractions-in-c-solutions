# Chapter 15 — Sets: review questions

1. **True.** A set has no order, so {3, 2, 1} and {1, 2, 3} are the same set.

2. **False.** The elements of a set are distinct; adding an element that is already there changes nothing.

3. ∅ is the empty set, which has no elements; **Z** is the set of all integers; **N** is the set of natural numbers (the nonnegative integers 0, 1, 2, …); **R** is the set of all real numbers.

4. *x* ∈ *S* means "*x* is an element (a member) of the set *S*"; *x* ∉ *S* means "*x* is not an element of *S*".

5. {0, 1, 4, 9, 16, 25, 36, 49, 64, 81, 100} — the perfect squares up to 100 (0 is included because 0 ∈ **N**).

6. As printed, the set starts with 1 and continues with the multiples of 9, so a rule is

   {*x* | *x* ∈ **N** and (*x* = 1 or (*x* > 0 and *x* ≤ 81 and *x* mod 9 = 0))}

   (If the leading 1 is a misprint for 0, the rule is simply {*x* | *x* ∈ **N** and *x* ≤ 81 and *x* mod 9 = 0}.)

7. Union ∪, intersection ∩, set difference − (a minus sign).

8. a. {a, b, c, e}
   b. {a, c}
   c. {b}
   d. {b} — as printed, both operands of the union are the same set {b}, and *S* ∪ *S* = *S*.

9. *A* is a subset of *B* (*A* ⊆ *B*) if every element of *A* is also in *B*; this includes the case *A* = *B*. *A* is a proper subset (*A* ⊂ *B*) if it is a subset and the two sets are not equal, i.e. *B* has at least one element that is not in *A*.

10. **N** is a proper subset of **Z** (and **Z** of **R**). Another example: the even natural numbers are a proper subset of **N**.

11. With three overlapping circles *A*, *B*, *C* (two circles for c and d), the shaded regions are:
    a. *A* ∪ (*B* ∩ *C*): the whole circle *A*, plus the lens where *B* and *C* overlap (the part of that lens outside *A* is the only shading outside *A*).
    b. (*A* − *C*) ∩ (*B* − *C*): the part of the lens *A* ∩ *B* that lies outside *C*. It equals (*A* ∩ *B*) − *C*.
    c. (*A* − *B*) ∪ (*B* − *A*): both circles except the lens where they overlap (the symmetric difference).
    d. (*A* ∪ *B*) − (*A* ∪ *B*): as printed, a set minus itself, so nothing is shaded (∅). (If the second operand was meant to be *A* ∩ *B*, the picture is the same as in c.)

12. a. The three regions that belong to exactly two of the sets (the centre, common to all three, is not shaded):
       ((*A* ∩ *B*) ∪ (*A* ∩ *C*) ∪ (*B* ∩ *C*)) − (*A* ∩ *B* ∩ *C*)
    b. The whole lens *A* ∩ *B* (centre included) together with the part of *C* outside both other circles:
       (*A* ∩ *B*) ∪ (*C* − (*A* ∪ *B*))

13. For each identity, draw the left side and the right side and check that the same region is shaded:
    - **Idempotence** *S* ∪ *S* = *S*, *S* ∩ *S* = *S*: one circle, entirely shaded, in both cases.
    - **Absorption** *A* ∩ (*A* ∪ *B*) = *A*, *A* ∪ (*A* ∩ *B*) = *A*: two circles. *A* ∪ *B* shades both; intersecting with *A* leaves circle *A*. *A* ∩ *B* shades the lens; adding *A* gives circle *A* again.
    - **Commutative laws** *A* ∪ *B* = *B* ∪ *A*, *A* ∩ *B* = *B* ∩ *A*: both circles shaded for the union, the lens for the intersection; the picture does not depend on which circle is named first.
    - **Associative laws** *A* ∪ (*B* ∪ *C*) = (*A* ∪ *B*) ∪ *C*: all three circles shaded on both sides. *A* ∩ (*B* ∩ *C*) = (*A* ∩ *B*) ∩ *C*: only the central region common to the three circles on both sides.
    - **Distributive laws** *A* ∩ (*B* ∪ *C*) = (*A* ∩ *B*) ∪ (*A* ∩ *C*): the part of *A* that lies inside *B* or *C* (the two lenses of *A*, centre included). *A* ∪ (*B* ∩ *C*) = (*A* ∪ *B*) ∩ (*A* ∪ *C*): all of *A* plus the lens *B* ∩ *C*.
    - **DeMorgan's laws** *A* − (*B* ∪ *C*) = (*A* − *B*) ∩ (*A* − *C*): the part of *A* outside both *B* and *C*. *A* − (*B* ∩ *C*) = (*A* − *B*) ∪ (*A* − *C*): all of *A* except the central region common to the three circles.

14. The cardinality of a set is the number of elements it contains (what `NElements` returns).

15. 1. **A named element type (`setElementT`) that the client edits in the interface.** Simple and efficient, and already used for `stack.h` and `queue.h`; but the client must edit the interface, and a program cannot use two element types at once.
    2. **Pointer sets only.** The most general choice — any value can be stored through a pointer; but clients with integers must allocate memory for every element, which is expensive, and the efficient representations for integer sets cannot be used.
    3. **Integer sets only.** Simple and efficient, and it serves most clients; clients with other types can store the values in an array and use sets of indices, but that is extra work for them and does not fit every problem.
    4. **A union type that holds either an integer or a pointer.** A single type covers both cases; but every client has to build the union values, and the implementation cannot know which member is in use unless a type tag is added, with more overhead. (The idea is still useful *inside* the implementation.)
    5. **Two separate interfaces (`intset.h` and `ptrset.h`).** Each kind of client gets a suitable, efficient package; but there are two nearly identical interfaces to learn and two implementations to maintain.
    6. **One interface that supports two classes of sets.** The solution adopted: a single `setADT`, with separate functions only where an element appears in the prototype. It keeps the interface conceptually unified and still serves both groups of clients; the cost is a few doubled functions and class checks at run time instead of compile time.

16. Integer sets (`IntSet`), whose elements are of type `int` or any other scalar type, and pointer sets (`PtrSet`), whose elements are of type `void *` and are compared with a client-supplied comparison function.

17. The constructors (`NewIntSet` / `NewPtrSet`) and the functions whose prototypes mention an individual element: `AddIntElement` / `AddPtrElement`, `DeleteIntElement` / `DeletePtrElement`, `IsIntElement` / `IsPtrElement`. A C prototype must state the type of each parameter, and the element is an `int` in one class and a `void *` in the other, so these functions need two forms. The other functions (`FreeSet`, `NElements`, `SetIsEmpty`, `SetEqual`, `IsSubset`, `Union`, `Intersection`, `SetDifference`, …) only take and return values of type `setADT`, which is the same for both classes, so one form is enough.

18. A comparison function (a `cmpFnT`) that compares two elements of the client's type, for example `StringCmpFn` for a set of strings. The implementation needs it to decide whether two elements are equal and how to order them.

19. Instead of printing each permutation as soon as it is generated, `RecursivePermute` adds a copy of it to a pointer set of strings created with `NewPtrSet(StringCmpFn)`. Since a set keeps only one copy of each element, permutations generated more than once (when the string has repeated letters) are stored once. At the end `ListPermutations` goes through the set with an iterator and prints each element — once, and in alphabetical order.

20. A binary search tree (the `bst.h` package of Chapter 13). Its keys are unique, just like the elements of a set; finding, inserting and deleting a key are exactly the membership, add and delete operations of a set, and they take O(log *N*) time when the tree is balanced; and an inorder walk visits the keys in sorted order, which makes iteration easy.

21. With the iterator package: call `NewIterator(set)`, call `StepIterator(iterator, &x)` in a `while` loop — each call stores the next element in `x` and returns `TRUE`, or returns `FALSE` when the elements are exhausted — and finally call `FreeIterator(iterator)`. The elements arrive in the order defined by the comparison function.

22. Because the same three functions and the same idiom then work for every collection type — symbol tables, sets, and any type defined later. Clients learn one mechanism, each new package does not have to export iterator functions with new names, existing clients of symbol-table iterators are unaffected, and code can be written that iterates without knowing what kind of collection it has.

23. The iterator functions take the collection as a `void *`. Every collection type reserves, at the very beginning of its concrete record, a header that contains a password and a pointer to a function able to build an iterator for that type; the constructor of the type fills in the header by calling `EnableIteration`. `NewIterator` treats its argument as a pointer to such a header, verifies the password, and calls the function stored there. That type-specific function creates an empty iterator with `NewIteratorList`, giving the element size and a comparison function (or `UnsortedFn`), and then calls `AddToIteratorList` for each element of the collection. The iterator itself is a linked list (with head and tail pointers) of cells, each allocated with enough extra room after the link for one element of the given size; the elements are copied in and out with `memcpy`. `AddToIteratorList` keeps the list sorted by the comparison function, or appends when it is unsorted. `StepIterator` copies the first element to the client's variable, removes that cell and returns `TRUE`, or returns `FALSE` when the list is empty; `FreeIterator` frees whatever is left. All the work is therefore done when the iterator is created, on a snapshot of the collection.

24. It is a run-time safety check. `NewIterator` receives a `void *`, so the compiler cannot verify that the argument really is a collection type. The constructor of each collection type stores a special, unlikely bit pattern at the start of the header; if `NewIterator` does not find it, it reports an error instead of treating arbitrary data as a function pointer and crashing.

25. Because the module has two different groups of clients. `iterator.h` is for programmers who only want to *use* iterators; `itertype.h` is for the (fewer, more expert) programmers who *implement* a new collection type and need the header type, `EnableIteration`, `NewIteratorList` and `AddToIteratorList`. Keeping the interfaces separate spares ordinary clients details they do not need.

26. 1. Put an `iteratorHeaderT` as the first field of the concrete structure of the type.
    2. Make the constructor call `EnableIteration(collection, newFn)`, which stores the password and the address of the function that creates iterators for the type.
    3. Write that function: it calls `NewIteratorList` to create an empty iterator, calls `AddToIteratorList` once for each element, and returns the iterator.

27. For efficiency. When the comparison function is `UnsortedFn`, every element is appended at the end, as in a queue, and the tail pointer makes that a constant-time operation. Even with a real comparison function, `AddToIteratorList` first checks whether the new element belongs after the current last one; if it does, it is appended without searching. When the elements arrive already (or mostly) in order, building the list takes linear instead of quadratic time.

28. ```c
    int SumIntSet(setADT set)
    {
        iteratorADT iterator;
        int x, sum;

        sum = 0;
        iterator = NewIterator(set);
        while (StepIterator(iterator, &x)) {
            sum += x;
        }
        FreeIterator(iterator);
        return (sum);
    }
    ```

29. An array of Boolean values, indexed by the possible elements, in which the entry at index *k* is `TRUE` exactly when *k* is a member of the set.

30. The elements must be integers (or values that map to integers, such as characters or enumeration constants) restricted to a fixed, reasonably small range known in advance, 0 to `RangeSize` − 1, since the vector needs one entry per possible value.

31. (index 0 on the left)

    | index | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
    |-------|---|---|---|---|---|---|---|---|---|---|
    | a. {1, …, 9} | F | T | T | T | T | T | T | T | T | T |
    | b. {5}       | F | F | F | F | F | T | F | F | F | F |

32. The 1 bits are bits 16–25 of word 1 (codes 48–57, the digits `'0'`–`'9'`), bits 1–26 of word 2 (codes 65–90, `'A'`–`'Z'`) and bits 1–26 of word 3 (codes 97–122, `'a'`–`'z'`). The set is the set of letters and digits, which corresponds to the function `isalnum`.

33. Yes. The code never assumes 32 bits: the number of bits in a word is the constant `BitsPerLong`, computed as `BitsPerByte * sizeof (long)`, and both the number of words (`CVecWords`) and the position of a bit (`k / BitsPerLong`, `k % BitsPerLong`) are derived from it. On a 64-bit machine a 256-element vector simply occupies four words instead of eight; only the diagrams would look different.

34. With x = `0100100001001001` and y = `0000000011111111` (16-bit words):

    | | expression | value |
    |---|---|---|
    | a | `x & y` | `0000000001001001` |
    | b | `x \| y` | `0100100011111111` |
    | c | `x ^ y` | `0100100010110110` |
    | d | `x ^ x` | `0000000000000000` |
    | e | `~x` | `1011011110110110` |
    | f | `x & ~y` | `0100100000000000` |
    | g | `~x & ~y` | `1011011100000000` |
    | h | `y >> 4` | `0000000000001111` |
    | i | `x << 3` | `0100001001001000` |
    | j | `(x >> 8) & y` | `0000000001001000` |

35. x: octal `044111`, hexadecimal `0x4849`. y: octal `0377`, hexadecimal `0xFF` (`0x00FF`).

36. a. `(x & mask) != 0` (or simply `x & mask` used as a condition)
    b. `x |= mask` (i.e. `x = x | mask`)
    c. `x &= ~mask`
    d. `x ^= mask`

37. `(unsigned) 1 << k` (equivalently `1U << k`).
