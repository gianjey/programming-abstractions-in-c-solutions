# Chapter 6 — Backtracking Algorithms

Answers to the review questions are in [review-questions.md](review-questions.md).

| Ex. | Task | Files | Notes |
|-----|------|-------|-------|
| 1 | Implement the `mazelib.h` interface of the chapter in a file `mazelib.c` that keeps the maze in private static variables and reads it from a text map. | `ex01/mazelib.h`, `ex01/mazelib.c`, `ex01/maze.c` (test program), data files `maze.txt`, `loop.txt`, `closed.txt` | Walls are stored once per edge in two arrays (south and west sides), plus an array of marks; mazes up to 50 × 50. The exercise text calls the reading function `ReadMapFile`, but the interface it refers to declares `ReadMazeMap`, which is the name used here. `maze.c` prints the maze rebuilt from `WallExists`, solves it with a `SolveMaze` that follows the algorithm of the chapter (the code is this repository's own, not the book's listing) and prints the path. Tested on the three data files (`maze.txt` is the maze drawn in exercise 2: the path found is the first 13-square solution shown there; `closed.txt` has no exit) and on a missing file (error message). |
| 2 | `ShortestPathLength(pt)`: length of the shortest way out of the maze from a square, or `NoSolution` (10000). | `ex02.c` | Uses `ex01/mazelib.c`. `maze.txt` → 11, as the book states; `loop.txt` → 9; `closed.txt` → no solution. Exhaustive search: fine for small mazes, exponential in open areas. |
| 3 | Count the calls to `SolveMaze` on the maze of the exercise with and without the `UnmarkSquare` call, and say what happens. | `ex03.c`, `ex03.md`, `loop.txt` | Uses `ex01/mazelib.c`. Output: 6317 calls with unmarking, 63 without. The discussion is in `ex03.md`. |
| 4 | `FindPath(pt, path, pathSize)`: store a solution path in an array of points and return its length, 0 if there is none. | `ex04.c` | Uses `ex01/mazelib.c`. `maze.txt` → 14 points from (0, 5) to (6, 0), the last one outside the maze; `loop.txt` → 10 points; `closed.txt` → "No solution exists." Also returns 0 if the array is too small (checked with sizes 13 and 14 on `maze.txt`). |
| 5 | Maze program that also draws the maze and the final solution path with the graphics library. | `ex05.c` | Uses `ex01/mazelib.c` and only its interface. Writes `graphics.ps`: walls as lines, a circle on the start square, crosses on the path. Checked in the PostScript for `maze.txt` (45 wall segments, 12 crosses, 1 circle at the expected coordinates), `loop.txt` and `closed.txt` (maze and start only). The picture is drawn once at the end because the library cannot erase lines. |
| 6 | Paint-bucket simulation: blacken the white region connected to a chosen pixel, given `GetPixelState`, `SetPixelState` and `OutsidePixelBounds`. | `ex06.c`, `house.txt` | The three functions are implemented over a private array loaded from a text picture (`#` black, `.` white; at most 78 × 60). Coordinates are column and row from the upper left corner, starting at 0. On `house.txt`: (9, 20) fills only the door, (9, 5) fills the wall but not the windows, (0, 0) fills only the sky to the left of the roof; a pixel off the screen is refused. |
| 7 | Find a knight's tour of the chessboard by backtracking. | `ex07.c` | Asks for the starting square. Candidate moves are tried from the square with fewest onward moves (Warnsdorff's rule) so that the search ends quickly; backtracking is still there. A script checked the output for all 64 starting squares: every tour visits 64 different squares by legal knight moves. |
| 8 | N queens: place N non-attacking queens on an N × N board, or report that it cannot be done. | `ex08.c` | N from 1 to 25. Tested N = 1, 4, 8, 25 (a script checked that the queens printed for N = 4 to 15 and 25 do not attack one another) and N = 2, 3 (no solutions). |
| 9 | Solve the Instant Insanity puzzle (four colored cubes in a row, no color repeated on any of the four long sides) by backtracking. | `ex09.c` | The cubes of the book are coded in the array `cubes` from their unfolded diagrams. The program prints one solution; all four sides show four different colors. An independent brute-force script found 8 arrangements, i.e. a single solution up to turning the whole row. |
| 10 | The 13-coin nim game rewritten on the general two-player structure (`stateT`, `moveT`, `FindBestMove`, `EvaluatePosition`). | `ex10.c` | The exercise says to keep `main`, `FindBestMove` and `EvaluatePosition` exactly as printed in the book; since the book's listing is not reproduced in this repository, the three functions were written again with the same names, prototypes and behaviour (they call the game-specific functions in the same way, so the book's versions can be dropped in unchanged). The moves 2, 3, 1 reproduce the sample game of the book line by line. Also tested: illegal input, and the computer moving first (it loses against best play and says so). |
| 11 | Nim variant: 17 coins, take 1 to 4, the player holding an even number of coins at the end wins. | `ex11.c` | Same general code as exercise 10. A test harness compared `ChooseComputerMove` with an independent table of won and lost positions in all 306 states: in each of the 234 winning ones the chosen move leaves the opponent lost. The human moves first, and the first player can win with perfect play. |
| 12 | Three-row nim (3, 4, 5 coins; any number from one row; taking the last coin loses) played perfectly with minimax. | `ex12.c` | Rows are set in `initialCoins` (`NRows` rows, at most 10 coins each). Same kind of harness as exercise 11: optimal move in all 101 winning states out of 119. No memory of analyzed positions, so the time grows fast with more coins; 3-4-5 answers in about a second. |
| 13 | Tic-tac-toe with `MaxDepth` 4 and a new `EvaluateStaticPosition` good enough that the program never loses. | `ex13.c` | The book's tic-tac-toe program is not reproduced: the program keeps its organization (general `main`, `FindBestMove`, `EvaluatePosition`, `MaxDepth`, game-specific `EvaluateStaticPosition`) but is written from scratch, with each player's squares stored as a set of bits and its own board display and messages. The evaluation recognizes immediate wins, double threats and counts open lines. A harness played the program against every possible sequence of human moves: 657 games with the human first (540 wins, 117 draws) and 194 with the computer first (190 wins, 4 draws), no losses. With the original win/lose/neutral evaluation and the same depth the same harness finds 106 and 10 losses. Compile with `-DFirstPlayer=Human` to let the human start. |

The test harnesses mentioned for exercises 11–13 are not in the repository: they were small throw-away programs that included the solution file and called its functions.

## How to build and run

The book library must be built first (`make` in `../cslib`; the chapter Makefile does it if needed).

```
make            # builds every program of the chapter
make ex08       # builds a single program
./ex08
make ex01/maze  # test program of exercise 1
ex01/maze
make clean
```

Run the programs from this directory: the maze programs (exercises 1–5) and the paint program (exercise 6) ask for a data file and take `maze.txt`, `loop.txt` or `house.txt` when the answer is an empty line. Exercise 5 writes `graphics.ps` in the current directory.

The programs read with the book's `simpio` functions, which keep asking when the input ends; when feeding them from a pipe, supply every answer they need.
