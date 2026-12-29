# Chapter 6 — Backtracking Algorithms: review questions

1. **Principal characteristic.** The algorithm works through a sequence of decision points; whenever a choice turns out to lead to a dead end, it goes back to the most recent decision point and tries a different alternative, and gives up only when every alternative has been tried.

2. **Right-hand rule.** Put your right hand on a wall and walk without ever lifting it: you follow the wall around every corner and into every dead end, and eventually reach an exit. Keeping the left hand on the wall works just as well (the route is simply traversed the other way round). Either rule can fail only when the walls next to the starting point form an island that is not connected to the outer wall.

3. **Recursive insight.** A maze can be solved from a given square if and only if at least one of the mazes obtained by marking that square and stepping to a neighboring square through an open passage can be solved. Those mazes are simpler because they have one more marked square.

4. **Simple cases of `SolveMaze`.** (a) The current point is outside the maze: the maze is solved. (b) The current square is already marked: there is no solution to be found through it.

5. **Why mark squares.** The marks record where the current path has already been, so that the search never walks in circles. Without them the function would step from a square to its neighbor and from there straight back again, over and over; the recursion would never reach a simple case and the program would run until the stack overflowed.

6. **`UnmarkSquare`.** It removes from the path a square from which no solution was found, so that when `SolveMaze` succeeds the marked squares are exactly those of the solution path. It is not essential: the function returns the same answer without it, and usually faster when the maze contains loops (exercise 3).

7. **Boolean result.** It tells the caller whether the recursive call found a way out. On `TRUE` the caller stops trying directions and passes the success up, which ends the whole recursion; on `FALSE` it goes on to the next direction.

8. **How backtracking happens.** Each call to `SolveMaze` is one decision point, and its stack frame remembers the square and the direction being tried. When a call discovers that no direction works, it returns `FALSE`; that return is the backtracking step. Control is then back in the `for` loop of the previous call, whose variables are intact, and the loop simply continues with the next direction. No explicit code is needed to retrace the steps.

9. **Nim with 13 coins.** It is a bad position for the player to move. Whatever number *k* (1 to 3) that player takes, the opponent can take 4 − *k* and leave 9, then 5, then 1 coin, which the first player is forced to take.

10. **Good position.** `nCoins % 4 != 1`

11. **Minimax.** A strategy for two-player games in which you choose the move that leaves the opponent with the worst possible best reply. The name says what is computed: you *mini*mize the *max*imum rating the opponent can achieve (equivalently, you assume the opponent always answers with the best move).

12. **Ply.** A single move made by one of the players; a turn in which both players move is two ply.

13. **Game tree.** The opponent will answer each move with the reply that is worst for you, so the four moves are worth min(+4, +9, −4) = −4, min(+3, +2) = +2, min(+4, +3, −2, +5) = −2 and min(−1, 0, +5) = −1. The best move is the second one, and its rating from your perspective is +2.

14. **Abstract minimax.** Because the strategy is the same for every two-player game. Written in terms of abstract states and moves, the code can be reused unchanged for a new game: only the data types and the game-specific functions have to be rewritten, and the search logic is not buried in the details of one game.

15. **Two data structures.** `stateT`, which holds everything that describes the current state of the game, and `moveT`, which describes a single move.

16. **Arguments of `FindBestMove`.** `state` is the position to analyze (including whose turn it is). `depth` is the number of moves the search has already looked ahead, so that it can be compared with `MaxDepth` to cut the recursion off. `pRating` is the address of an integer in which the function stores the rating of the move it returns, so that the caller gets two results.

17. **`EvaluateStaticPosition`.** It rates a position, from the point of view of the player to move, without looking at any further moves. It is the simple case of the minimax recursion: `EvaluatePosition` calls it when the game is over or when the search has reached `MaxDepth`. When the search always runs to the end of the game it only has to recognize wins, losses and draws; with a limited depth it must estimate who is ahead.
