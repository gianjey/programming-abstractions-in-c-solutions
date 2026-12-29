# Chapter 13 – Trees: review questions

1. **Conditions for a tree.** (a) If the collection contains any nodes at all, one particular node, the root, is at the top of the hierarchy. (b) Every other node is connected to the root by a unique line of descent.

2. **Real-world trees.** Family trees; game trees (the positions reachable from the current one); the biological classification of living organisms; the organization chart of a company; the directory hierarchy of a file system. (Others: the table of contents of a book, the phrase structure of a sentence, a knockout tournament.)

3. **Terminology.** The *parent* of a node is the single node directly above it; the *children* of a node are the nodes directly below it. The *ancestors* of a node are the nodes on its line of descent from the root (its parent, the parent's parent, and so on); the *descendants* of a node are the nodes that have it as an ancestor (its children, their children, and so on). *Siblings* are nodes with the same parent.

4. **House of Tudor.** Root: Henry VII. Leaves: James I, Mary (daughter of Henry VIII), Elizabeth I, Edward VI, Arthur, Jane Grey, Catherine Grey. Interior nodes: Margaret, James, Mary Queen of Scots, Henry VIII, Mary (daughter of Henry VII), Frances. The height is 5: the longest path, Henry VII – Margaret – James – Mary Queen of Scots – James I, contains five nodes.

5. **Why trees are recursive.** Every node is itself the root of a smaller tree (a subtree) made of that node and its descendants, so a tree is a node together with a collection of trees. The same branching pattern is repeated at every level, and the type that describes a node refers to itself.

6. **Tudor tree as a `familyTreeT`.** Each node is a record with the name and an array of `MaxChildren` pointers to nodes, in which the unused positions (shown as `/`) are `NULL`; the tree itself is a pointer to the Henry VII node. With `MaxChildren` equal to 4 or more (only the first four positions are drawn):

   ```
   tree
    |
    v
   [ Henry VII | * | * | * | * ]
                 |   |   |   |
                 |   |   |   +--> [ Mary | * | / | / | / ]
                 |   |   |                 |
                 |   |   |                 +--> [ Frances | * | * | / | / ]
                 |   |   |                                  |   |
                 |   |   |                                  |   +--> [ Catherine Grey | / | / | / | / ]
                 |   |   |                                  +--> [ Jane Grey | / | / | / | / ]
                 |   |   |
                 |   |   +--> [ Arthur | / | / | / | / ]
                 |   |
                 |   +--> [ Henry VIII | * | * | * | / ]
                 |                       |   |   |
                 |                       |   |   +--> [ Edward VI | / | / | / | / ]
                 |                       |   +--> [ Elizabeth I | / | / | / | / ]
                 |                       +--> [ Mary | / | / | / | / ]
                 |
                 +--> [ Margaret | * | / | / | / ]
                                   |
                                   +--> [ James | * | / | / | / ]
                                                  |
                                                  +--> [ Mary Queen of Scots | * | / | / | / ]
                                                                               |
                                                                               +--> [ James I | / | / | / | / ]
   ```

7. **Defining property of a binary search tree.** Every node contains a key, the keys are unique, and at every node the key is greater than all the keys in its left subtree and less than all the keys in its right subtree.

8. **`FindNode` versus `InsertNode`.** `FindNode` only examines the tree, so it can receive the tree itself, a `treeT`, by value. `InsertNode` may have to change a pointer that belongs to the caller: when the key is new, the `NULL` pointer at the point of insertion (possibly the variable holding the root) must be replaced by a pointer to the new node. It therefore takes the address of the tree pointer, a `treeT *`.

9. **The dwarves of *The Hobbit*.** (Keys compared as strings.)

   ```
                         Dwalin
                 ________/    \________
             Balin                     Kili
                  \                   /    \
                  Dori            Fili      Nori
                  /                  \         \
              Bifur                 Gloin       Ori
                  \                            /   \
                  Bofur                     Oin     Thorin
                      \
                      Bombur
   ```

   In words: Dwalin has children Balin (left) and Kili (right). Balin has only a right child, Dori; Dori has only a left child, Bifur; Bifur has only a right child, Bofur; Bofur has only a right child, Bombur. Kili has children Fili (left) and Nori (right); Fili has only a right child, Gloin; Nori has only a right child, Ori; Ori has children Oin (left) and Thorin (right).

10. **Finding Bombur.** Six comparisons, with Dwalin (go left), Balin (go right), Dori (go left), Bifur (go right), Bofur (go right) and Bombur (found).

11. **Traversals of the tree of question 9.**
    - Preorder: Dwalin, Balin, Dori, Bifur, Bofur, Bombur, Kili, Fili, Gloin, Nori, Ori, Oin, Thorin.
    - Inorder: Balin, Bifur, Bofur, Bombur, Dori, Dwalin, Fili, Gloin, Kili, Nori, Oin, Ori, Thorin.
    - Postorder: Bombur, Bofur, Bifur, Dori, Balin, Gloin, Fili, Oin, Thorin, Ori, Nori, Kili, Dwalin.

12. **Order-independent traversal.** The inorder traversal: it always visits the keys in ascending order, whatever the shape of the tree.

13. **Balanced.** A binary tree is balanced if, at every node, the heights of the left and right subtrees differ by at most one.

14. **Which trees are balanced.**
    - a. Balanced (at the root both subtrees have height 2; each child of the root has subtrees of heights 1 and 0).
    - b. Not balanced. The root is fine (both subtrees have height 3), but its two children are out of balance: each has a chain of height 2 on one side and nothing on the other.
    - c. Balanced (the root has subtrees of heights 3 and 2, its left child subtrees of heights 1 and 2, and every other node differs by at most one).

15. **False.** An unbalanced tree is still a legal binary search tree, so `FindNode` and `InsertNode` continue to give correct results; they only become slower, up to O(N) in the worst case.

16. **Balance factor.** It is the height of the node's right subtree minus the height of its left subtree (so −1 means the left side is one level taller, +1 the right side, 0 equal heights).

17. **Balance factors.** U: 0; Y: −1; I: 0; O: +1; A: 0; E: +2.

18. **Restoring the balance.** E is out of balance (+2) and its right child O leans the same way (+1), so a single left rotation around E is enough. O becomes the root, E becomes its left child and takes I, the former left subtree of O, as its right child:

    ```
               O (0)
             /       \
         E (0)       Y (-1)
         /   \       /
     A (0)  I (0)  U (0)
    ```

19. **True.** After an insertion into an AVL tree, one single or one double rotation at the lowest node that is out of balance restores that subtree to the height it had before the insertion, so no node further up needs any correction.

20. **Adding N, O, F, Ne, Na, Mg.** (Keys compared as strings with upper case before lower case, as in the rest of the example; balance factors in parentheses.)

    - **N** goes to the right of Li; He (right child of the root) becomes +2 with Li at +1, so a single left rotation around He is applied:

      ```
                H (0)
              /       \
         Be (0)        Li (0)
         /    \        /    \
      B (0)  C (0)  He (0)  N (0)
      ```

    - **O** goes to the right of N; no rotation. Balance factors: N +1, Li +1, H +1.

      ```
                H (+1)
              /        \
         Be (0)         Li (+1)
         /    \         /     \
      B (0)  C (0)  He (0)    N (+1)
                                 \
                                 O (0)
      ```

    - **F** goes to the right of C; no rotation. Balance factors: C +1, Be +1, H back to 0.

      ```
                  H (0)
               /         \
         Be (+1)           Li (+1)
         /     \           /     \
      B (0)   C (+1)   He (0)    N (+1)
                 \                  \
                 F (0)              O (0)
      ```

    - **Ne** goes to the left of O; N becomes +2 while O is −1, so a double rotation is needed (O is rotated right, then N left) and Ne takes the place of N:

      ```
                  H (0)
               /         \
         Be (+1)           Li (+1)
         /     \           /     \
      B (0)   C (+1)   He (0)    Ne (0)
                 \               /    \
                 F (0)        N (0)   O (0)
      ```

    - **Na** goes to the right of N; Li becomes +2 while Ne is −1, so another double rotation is applied (Ne is rotated right, then Li left) and N moves up to become the right child of the root:

      ```
                    H (0)
               /             \
         Be (+1)               N (0)
         /     \            /        \
      B (0)   C (+1)    Li (-1)       Ne (0)
                 \       /            /    \
                 F (0) He (0)     Na (0)   O (0)
      ```

    - **Mg** goes to the right of Li; no rotation, and Li returns to 0:

      ```
                    H (0)
               /             \
         Be (+1)               N (0)
         /     \            /         \
      B (0)   C (+1)    Li (0)         Ne (0)
                 \      /    \         /    \
                 F (0) He (0) Mg (0) Na (0)  O (0)
      ```

21. **Advantages of the `bst.h` design.** (a) The client defines the structure of the data in a node. (b) Keys are not limited to strings: any type can be a key as long as the client supplies a comparison function. (c) Nodes can be deleted as well as inserted. (d) The balancing algorithm, if any, is entirely on the implementation side of the interface, so it can be changed without affecting clients.

22. **Why `NewBST` needs the node size.** It is the implementation, not the client, that allocates nodes, because only the implementation knows when a new node is needed (when the key being inserted is not already there). It must therefore know how much space the client's data takes, both to allocate a block large enough for that data plus its own bookkeeping (the child pointers) and to know where in the block its own data begins.

23. **What `InsertBSTNode` does.** The client passes the tree, the address of a key and a `clientData` pointer. The implementation searches the tree with the client's comparison function, which it calls with the address of the key and the address of the current node. If it finds the key, it returns the address of the existing node and creates nothing. If it reaches a `NULL` link, it allocates a block large enough for the client's node followed by its own data, sets the child pointers to `NULL`, calls the client's initialization function as `nodeInitFn(np, kp, clientData)` so that the client can store the key and initialize the other fields, stores the address of the new node in the link where the search ended, and returns that address. The client can then use the result to read or update the rest of the node.

24. **Deleting an interior node.** A node with at most one child is simply replaced by that child. A node with two children is replaced by the rightmost node of its left subtree (the leftmost node of its right subtree would do equally well): that node, whose key is the immediate neighbour of the deleted one, is first detached by putting its own only child in its place and is then moved into the position of the deleted node, so the tree stays connected and ordered.
