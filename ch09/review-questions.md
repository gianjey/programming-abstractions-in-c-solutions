# Chapter 9 - Efficiency and ADTs: review questions

1. **Complexity and data representation.** False. The representation chosen for the data can change the complexity
   class of the operations just as much as the choice of algorithm; the editor buffer of this chapter is an example.

2. **wysiwyg.** "What you see is what you get": an editor that shows the buffer on the screen exactly as it is while
   it is being edited.

3. **Purpose of the buffer abstraction.** It models the text an editor works on: a sequence of characters plus a
   cursor between two of them, with operations to move the cursor, insert and delete. Because clients see it only
   as an abstract type, the editor can be written once and the internal representation can be replaced (array, two
   stacks, linked list) to compare their efficiency without touching the editor.

4. **The six commands and their functions.**

   | Command | Operation | Function |
   |---|---|---|
   | `F` | cursor forward one character | `MoveCursorForward` |
   | `B` | cursor backward one character | `MoveCursorBackward` |
   | `J` | jump to the beginning | `MoveCursorToStart` |
   | `E` | jump to the end | `MoveCursorToEnd` |
   | `Ixxx` | insert the characters `xxx` at the cursor | `InsertCharacter`, called once per character |
   | `D` | delete the character after the cursor | `DeleteCharacter` |

5. **Other exported functions.** `NewBuffer`, which allocates an empty buffer; `FreeBuffer`, which releases it; and
   `DisplayBuffer`, which prints the contents and the cursor position.

6. **Linear-time operations, array.** `InsertCharacter` and `DeleteCharacter`. Every character after the cursor has
   to be shifted one position to open or close the gap, so near the beginning of the buffer the work is
   proportional to the number of characters, N. (The four cursor motions only change an integer and are O(1).)

7. **Two stacks for `A B C D | G H I J`.** The character nearest to the cursor is on top of each stack:

   ```
         before            after

       |   D   |  <- top  |   G   |  <- top
       |   C   |          |   H   |
       |   B   |          |   I   |
       |   A   |          |   J   |
       +-------+          +-------+
   ```

8. **Cursor in the two-stack representation.** It is not stored anywhere: it is the boundary between the two stacks.
   The characters before the cursor are in the `before` stack and those after it in the `after` stack, so the
   cursor position is the depth of `before`.

9. **Linear-time operations, two stacks.** `MoveCursorToStart` and `MoveCursorToEnd`, which must transfer every
   character of one stack to the other, one at a time. The other four operations are O(1).

10. **Definitions.**
    - *Cell*: one of the records that make up a linked list; it holds a data value (here a character) and a link.
    - *Link*: the pointer stored in a cell that leads to the next cell of the sequence.
    - *Linked list*: a sequence of values represented by cells chained together by links, so that the order is
      given by the pointers and not by positions in memory.
    - *Dummy cell*: an extra cell at the beginning of the list that holds no data and exists only to make the code
      uniform.

11. **End of a linked list.** The link field of the last cell contains `NULL`.

12. **Why a structure tag.** The cell contains a pointer to a cell of the same type. Inside the definition the
    `typedef` name is not defined yet, so the link must be declared with the tag: `struct cellT *link;`.

13. **Purpose of the dummy cell.** It guarantees that every character cell, including the first, has a cell before
    it. Since the cursor is represented by a pointer to the cell *before* the insertion point, the dummy cell gives
    the cursor something to point to at the beginning of the buffer, and insertion and deletion need no special case
    there (nor for the empty buffer).

14. **Position of the dummy cell.** At the beginning. Insertion and deletion change the link of the cell that
    precedes the affected position, and the only position without a preceding cell is the first one. The end of the
    list needs no help: the `NULL` link already marks it.

15. **Five steps of an insertion.**
    1. Allocate a new cell and keep its address in a temporary pointer `cp`.
    2. Store the character in `cp->ch`.
    3. Copy the link of the cursor cell into the new cell: `cp->link = buffer->cursor->link`.
    4. Make the cursor cell point to the new cell: `buffer->cursor->link = cp`.
    5. Move the cursor to the new cell: `buffer->cursor = cp`.

16. **Linked list for `H E L | L O`.** `cursor` points to the cell of the character just before the cursor, the
    first `L`:

    ```
    start ---> [ dummy ] -> [ H ] -> [ E ] -> [ L ] -> [ L ] -> [ O ] -> NULL
                                                ^
    cursor -------------------------------------+
    ```

17. **After inserting `X`.** A new cell is linked between the two `L` cells and the cursor moves to it:

    ```
    start ---> [ dummy ] -> [ H ] -> [ E ] -> [ L ] -> [ X ] -> [ L ] -> [ O ] -> NULL
                                                         ^
    cursor ----------------------------------------------+
    ```

18. **Traversing a list.** Visiting its cells one after the other, in order, by following the links from the first
    cell to the last, in order to do something with each element.

19. **Traversal idiom.**

    ```c
    for (cp = list; cp != NULL; cp = cp->link) {
        /* code using cp */
    }
    ```

20. **Linear-time operations, linked list.** `MoveCursorBackward` and `MoveCursorToEnd`. The links only lead
    forward: to back up, the function has to start again from the beginning and look for the cell that precedes the
    cursor; to reach the end it has to follow every link from the cursor to the last cell.

21. **Making all six operations O(1).** Use a doubly linked list: each cell gets a second pointer, `prev`, to the
    preceding cell. If, in addition, the list is closed in a ring (the `prev` field of the dummy cell points to the
    last cell and the `next` field of the last cell points back to the dummy cell), the end of the buffer is reached
    in one step too.

22. **Time-space tradeoff.** A situation in which an algorithm or data structure can be made faster only by using
    more memory, or more compact only by making it slower, so that the designer has to choose a point between the
    two extremes.

23. **Drawback of the doubly linked list and remedy.** Its use of memory: two pointers for every one-byte
    character, at least nine bytes per character, so nearly all the storage is overhead. The remedy is a hybrid
    design that shares the pointers among many characters, for example a doubly linked list of lines or of
    fixed-size blocks, each stored as a small array. The overhead per character becomes small and the operations
    stay fast, because the shifting is limited to one line or one block.
