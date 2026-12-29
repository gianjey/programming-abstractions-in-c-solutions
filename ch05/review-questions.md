# Chapter 5 — Recursive Procedures: review questions

1. **Hanoi insight.** A tower of N disks can be moved by first moving the top N−1 disks, as a tower, to the spare spire, then moving the single largest disk to the destination, and finally moving the N−1 disks from the spare spire onto it. The two tower moves are smaller instances of the same problem (with the roles of the spires exchanged), and they are legal because every disk in them is smaller than the disk left at the bottom.

2. **Faulty strategy.** It breaks the rules and does not reduce the problem correctly. The disk set aside in step (a) is the *smallest* one, so the N−1 disks moved in step (b) are all larger than it: the spire holding it can no longer serve as temporary storage (no larger disk may be placed on it), which leaves the subproblem only two usable spires and makes it unsolvable for more than one disk. The disk that must be isolated is the largest (bottom) one, not the top one.

3. **`MoveTower(16, 'A', 'B', 'C')`.** The first line is `A -> C` (with an even number of disks the smallest disk goes first to the temporary spire); the last line is `C -> B`. The solution has 2^16 − 1 = 65535 moves. (Checked by running `ex02` with 16 disks.)

4. **Permutation.** An arrangement of the elements of a collection in a particular order; two permutations contain the same elements and differ only in their order.

5. **Permutation insight.** Every permutation of N characters begins with one of those characters followed by a permutation of the other N−1. So the full list is obtained by choosing each character in turn as the first one and, for each choice, generating all permutations of the remaining characters, which is a smaller instance of the same problem. A string with no characters left to arrange is the simple case.

6. **`"WXYZ"`.** 4! = 24.

7. **Two functions.** The recursion needs an extra piece of state that the caller should not have to supply: the index `k` marking how many leading characters are already fixed. `ListPermutations` is the wrapper with the natural one-argument interface; it sets up that state (and works on a copy of the string so that the caller's string is not modified) and calls `RecursivePermute(str, 0)`, which does the actual recursion.

8. **Origin.** At the lower left corner of the graphics window.

9. **Absolute vs. relative.** Absolute coordinates give a position measured from the origin of the window; relative coordinates give a displacement measured from the current position of the pen. `MovePen` takes absolute coordinates, `DrawLine` takes relative ones.

10. **The eight functions.** `InitGraphics`, `MovePen`, `DrawLine`, `DrawArc`, `GetWindowWidth`, `GetWindowHeight`, `GetCurrentX`, `GetCurrentY`.

11. **`mondrian.c` simple case.** A rectangle whose area is smaller than the constant `MinArea` is too small to subdivide: the function does nothing and simply returns.

12. **Order 1 Koch fractal.** The order 0 fractal is an equilateral triangle; in order 1 the middle third of each side is replaced by a smaller outward-pointing triangular wedge, which gives a six-pointed star (a Star of David outline) with 12 edges:

    ```
              /\
         ____/  \____
         \          /
          \        /
          /        \
         /___    ___\
             \  /
              \/
    ```

13. **Order 2 segments.** 48. Each order multiplies the number of segments by 4: 3 at order 0, 12 at order 1, 48 at order 2 (in general 3 × 4^n).

14. **`DrawPolarLine(r, theta)`.** It draws a straight line of length `r` starting at the current pen position and heading in the direction `theta`, measured in degrees counterclockwise from the +x axis; the pen is left at the far end of the line. The caller thinks in terms of length and direction and never sees the conversion to the `dx`, `dy` displacements that `DrawLine` requires.
