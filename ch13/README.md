# Chapter 13 – Trees

Answers to the review questions are in [review-questions.md](review-questions.md).

Exercises 1 to 9 work with the simple tree types defined in the first sections of the chapter
(`familyTreeT` and the `treeT` of Section 13.2). Exercises 10 to 14 are built around the
general binary search tree interface `bst.h`, and share the files in `common/`:

| File | Contents |
|------|----------|
| `common/bst.h` | The `bst.h` interface (types and prototypes as in Figure 13-9) |
| `common/bst.c` | Implementation without balancing. As the interface requires, each node is one block holding the client's data followed by the package's own record; the code is not that of Figure 13-10 (the children of a node are an array indexed by side, and searching, inserting and deleting are loops that share one helper) |
| `common/cmpfn.h`, `common/cmpfn.c` | Comparison functions (`IntCmpFn`, `StringCmpFn`, ...) that `bst.h` relies on; `cslib` does not include them |
| `common/bsttest.c` | Self-checking test program for any implementation of `bst.h`; it is the test for exercises 11, 12 and 13 |
| `common/bstcheck.h` | Declares `BSTBalanceDataIsValid`, a debugging function that each `bst.c` of this chapter defines so that the test can verify balance factors and node colors, which clients cannot see. It is not part of the book's interface |

All these files keep the type and function names of the book's interfaces, but the code was
written for this repository. The same holds for the `bst.c` of exercises 11, 12 and 13, which
start from `common/bst.c`, and for `ex14/bsttab.c`.

## Programming exercises

| # | Task | Files | Notes |
|---|------|-------|-------|
| 1 | Write `ReadFamilyTree`, which builds a `familyTreeT` from a file whose first line is the root and whose other lines are `child:parent` pairs. | `ex01.c`, `normandy.dat` | Uses the book's node with a fixed array of children (`MaxChildren` is 5 here). The driver lists each person's children. Tested with `normandy.dat` and with bad input (missing file, unknown parent, too many children), which ends with an `Error` message. |
| 2 | Write `DisplayFamilyTree`, which prints the tree with each generation indented two more spaces. | `ex02.c`, `normandy.dat` | Output for `normandy.dat` matches the sample run in the book. |
| 3 | Redo exercises 1 and 2 with a node that holds a dynamic array of children and a count, removing the limit on the number of children. | `ex03.c` | The array starts with room for 2 children and doubles. Same output as exercise 2; also tested with a parent of 6 children. |
| 4 | Redo exercises 1 and 2 with a linked representation: each node points to its eldest child and to its next younger sibling. | `ex04.c` | Same output as exercises 2 and 3 on the same files. |
| 5 | Implement the `famtree.h` interface (`personADT`, Figure 13-13) with the dynamic-array representation. | `ex05/famtree.h`, `ex05/famtree.c`, `ex05/famio.h`, `ex05/famio.c`, `ex05/ex05.c` | `famio` contains `ReadFamilyTree`, `DisplayFamilyTree` and `FindPerson` rewritten as clients of the interface. The test displays the tree and then every person's parent and children. `IthChild` reports an error for an index out of range. |
| 6 | Write `FindCommonAncestor`, a client of `famtree.h` that returns the closest ancestor two people share. | `ex06/ex06.c` (plus the package in `ex05/`) | A person is not counted as his or her own ancestor, so for a parent and a child the answer is the parent's parent; the result is `NULL` when one of the two is the root. Tested interactively on `normandy.dat` with cousins, siblings, ancestor and descendant, the same person twice, the root, and an unknown name. |
| 7 | Write `Height` for the `treeT` of Section 13.2. | `ex07.c` | Height counts nodes, as in the chapter: 0 for the empty tree, 1 for a single node. The driver builds trees from typed keys and shows them sideways. |
| 8 | Write `IsBalanced`, visiting each node only once. | `ex08.c` | A single recursive function returns both the height and the verdict. Tested with balanced trees, chains, and trees that are unbalanced at the root or only at an inner node. |
| 9 | Write `HasBinarySearchProperty`, which checks that a binary tree is a legal binary search tree. | `ex09.c` | Verifies that an inorder walk is strictly increasing. No input: the program builds nine trees by hand, including two in which every node agrees with its own children but a deeper key is on the wrong side of the root. |
| 10 | Write a test program for the `bst` package that draws the tree with the graphics library. | `ex10/ex10.c` (plus `common/`) | Reads keys until a blank line and writes the drawing to `graphics.ps`. `graphics.h` cannot draw text, so the key halves of the boxes are empty (the exercise allows this); the program prints each key with the column and level of its box. Checked by reading the PostScript coordinates for the First…Fifth example, for 60 keys and for a single key. |
| 11 | Make the `bst` package keep the tree balanced on insertion with the AVL algorithm. | `ex11/bst.c`, tested by `common/bsttest.c` | Deletion is not part of this exercise: here it finds the node and rebuilds the tree in balanced form from all the other nodes, which is correct but O(N). The test reports 0 errors and a tree that satisfies the AVL condition at every check (height 13 for 5000 keys inserted in order). |
| 12 | Make `DeleteBSTNode` rebalance the AVL tree as well. | `ex12/bst.c`, tested by `common/bsttest.c` | Deletion rebalances on the way back to the root in O(log N). Same test as exercise 11, 0 errors, always balanced. |
| 13 | Reimplement the `bst` package with red-black trees. | `ex13/bst.c`, tested by `common/bsttest.c` | Insertion follows the three cases of Figure 13-14. Deletion, which the exercise does not describe, also restores the red-black rules. The test reports 0 errors; the tree is not always AVL-balanced (expected) but its height never exceeds 2 log2(N + 1). |
| 14 | Complete the symbol table built on `bst.h`: `FreeSymbolTable`, `MapSymbolTable` and `DeleteSymbol`. | `ex14/symtab.h`, `ex14/bsttab.c`, `ex14/ex14.c` (plus `common/`) | `MapSymbolTable` visits the keys in ascending order. No input. The same test gives identical output when linked with the `bst.c` of exercises 11, 12 and 13. |
| 15 | Implement the `lexicon.h` interface of Chapter 8 with a trie. | `ex15/lexicon.h`, `ex15/lexicon.c`, `ex15/ex15.c`, `words.txt` | Words consist of the letters A–Z, case ignored; adding anything else is an error, and `IsWord` returns `FALSE` for it. The test first rebuilds the trie of Figure 13-15, then reads `words.txt` (25 different words) and looks up the words the user types. |

## How to build and run

The book library in `../cslib` is built automatically if `libcs.a` is missing. In this folder:

```
make            # builds every program
make ex08       # builds one program
make ex12/ex12  # builds a program that lives in a folder
make clean
```

Run the programs from this folder, because the default data files (`normandy.dat`, `words.txt`)
are here:

```
./ex02              # press Enter to accept normandy.dat
ex06/ex06
ex12/ex12           # self-checking test, no input
ex10/ex10           # writes graphics.ps in the current folder
```

To try the drawing program or the symbol table with a balanced tree, link them with another
implementation of `bst.h`, for example:

```
gcc -std=gnu99 -Wall -I../cslib -Icommon -o ex10avl ex10/ex10.c ex12/bst.c common/cmpfn.c ../cslib/libcs.a -lm
```
