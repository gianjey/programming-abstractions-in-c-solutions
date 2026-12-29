# Chapter 12 — Recursive Lists: review questions

1. **Recursive data type.** A type is recursive when its definition refers to itself: a value of the type contains, as a component, a smaller value of the same type.

2. **Two forms of a list.** A list is either the empty list (represented by `NULL`) or an element, the *head*, followed by another list, the *tail*.

3. **Functions of `list.h`.** `ListCons`, `ListHead` and `ListTail`. `ListCons` is the constructor (it builds a list from a head and a tail); `ListHead` and `ListTail` are the selectors (they return the components of an existing list).

4. **`list.h` versus `stack.h`.** No function of `list.h` changes the value of its arguments: each one only inspects a list or builds a new one. `Push` and `Pop`, on the other hand, must modify the stack they receive, and a `NULL` pointer gives them no memory to update. Since lists are never updated in place, nothing prevents `NULL` from standing for the empty list.

5. **Immutable type.** An abstract type whose interface gives clients no way to change a value once it has been created; operations produce new values instead of altering existing ones.

6. **Four advantages of immutable types.**
   - Their internal structure is usually simpler (the concrete type can be the list cell itself, with no extra record around it).
   - A null pointer can be used to represent the empty value.
   - Programs are easier to understand, because a value passed to a function cannot be changed behind the caller's back.
   - Different values can safely share parts of their internal data.

7. **`NthElement` with a bad index.** With a negative `n` the test `n == 0` never succeeds, so the function keeps moving to the tail (with `n` becoming more and more negative) until the list is empty, and then reports the error "No such element". The same happens when `n` is greater than or equal to the length: the list runs out before `n` reaches 0 and the function calls `Error`. In both cases the result is that error, not a value.

8. **`ListConcat(list1, list2)`.** Two new cells are allocated, one for each element of `list1`. The second new cell points to the first cell of `list2`, whose four cells are shared, not copied; `list1` and `list2` are unchanged.

   ```
   list1 ──> [X] ──> [Y] ──/

   result ─> [X] ──> [Y] ──┐          (two new cells)
                           v
   list2 ─────────────────> [A] ──> [B] ──> [C] ──> [D] ──/
   ```

9. **True.** Because nobody can change the shared cells, sharing can never be observed by a client.

10. **No function to free a list.** Cells may be shared by several lists (as in question 8), so freeing the cells of one list could destroy part of another list that is still in use; a client cannot know which cells are shared. Immutable structures of this kind rely on the system reclaiming unused memory by itself, i.e. on garbage collection.

11. **Largest 32-bit `long`.** 2³¹ − 1 = 2,147,483,647.

12. **Multiple-precision arithmetic.** The integer is not stored in a single machine word but as a sequence of small pieces (for instance its decimal digits) kept in a data structure that can grow, such as a linked list. Arithmetic is then programmed on these pieces the way it is done by hand, digit by digit with carries, so the size of a number is limited only by the available memory.

13. **Restrictions of `bigint.h`.** Negative integers are not supported; the only operations are addition and multiplication; and no attempt is made at efficiency, in either space or time.

14. **The constant 2⁶⁴.** `NewBigInt` takes an `int`, which is too small, so the value has to be given as a string: `StringToBigInt("18446744073709551616")`. (It could also be computed, e.g. by multiplying `NewBigInt(65536)` by itself to get 2³² and squaring the result.)

15. **Units digit first.** With the units digit at the head of the list, the weight of each digit is known as soon as it is reached (each position is worth ten times the previous one), whereas with the opposite order the meaning of the first digit depends on how many digits follow. This order is also the one in which addition and multiplication proceed, since carries move from the low-order digits to the high-order ones, and it gives the type a simple recursive reading: the head is `n % 10` and the tail is `n / 10`.

16. **Multiplying by 10.** Add a 0 digit at the front of the list: `DigitCons(n, 0)`.
