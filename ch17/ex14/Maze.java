/*
 * File: Maze.java
 * ---------------
 * Chapter 17, exercise 14.  This class holds the state of a
 * maze under construction and implements the step of the
 * maze-generation algorithm described in the exercise.  It
 * contains no graphics; MazeCanvas displays it.
 *
 * The maze is a grid of rooms, numbered as in the book from 1
 * in the upper-left corner, row by row.  Between each pair of
 * adjacent rooms there is a wall, which starts out GRAY
 * (undecided) and ends up either REMOVED (a passageway) or
 * SOLID (a permanent barrier).
 *
 * Every room has a color, represented here by an integer: 0
 * stands for white, the color of a room not yet reached, and
 * each positive number for a different color.  The algorithm
 * keeps this property true at all times: two rooms have the
 * same nonwhite color if and only if they are joined by a path
 * of removed walls, and that path is the only one.  One step
 * takes a gray wall and looks at the colors on its two sides:
 *
 *   1. both white: remove the wall and paint both rooms in a
 *      color never used before;
 *   2. one white: remove the wall and paint the white room in
 *      the color of the other;
 *   3. two different colors: remove the wall and repaint all
 *      the rooms of one color in the other color;
 *   4. the same color: the rooms are already connected, so make
 *      the wall solid.
 *
 * When no gray wall is left all the rooms have the same color,
 * which means that every pair of rooms is connected by exactly
 * one path.
 */

public class Maze
{
    /* States of a wall. */

    public static final int GRAY = 0;
    public static final int REMOVED = 1;
    public static final int SOLID = 2;

    /* Color number of a room that has not been painted yet. */

    public static final int WHITE = 0;

    /*
     * Instance variables
     * ------------------
     * The array eastWall holds the state of the wall between
     * each room and the room to its right; southWall does the
     * same for the room below.  The entries for the last column
     * and the last row, respectively, are not used.  Rooms are
     * indexed from 0 inside the class.
     */

    private int rows, cols;
    private int[] roomColor;
    private int[] eastWall;
    private int[] southWall;
    private int colorCount;         /* Number of colors handed out */

    /*
     * Constructor: Maze
     * Usage: maze = new Maze(rows, cols);
     * -----------------------------------
     * Creates a maze of the given size in its initial state:
     * all rooms white and all walls gray.
     */

    public Maze(int rows, int cols)
    {
        if (rows < 1 || cols < 1) {
            throw new IllegalArgumentException("Maze: illegal size");
        }
        this.rows = rows;
        this.cols = cols;
        roomColor = new int[rows * cols];
        eastWall = new int[rows * cols];
        southWall = new int[rows * cols];
        colorCount = 0;
    }

    /*
     * Public methods: getRows, getCols, getRoomCount, getWallCount
     * ------------------------------------------------------------
     * Return the dimensions of the maze, the number of rooms and
     * the number of walls between rooms.
     */

    public int getRows()
    {
        return (rows);
    }

    public int getCols()
    {
        return (cols);
    }

    public int getRoomCount()
    {
        return (rows * cols);
    }

    public int getWallCount()
    {
        return (rows * (cols - 1) + cols * (rows - 1));
    }

    /*
     * Public method: getColor
     * Usage: color = maze.getColor(room);
     * -----------------------------------
     * Returns the color number of a room: WHITE or a positive
     * number.
     */

    public int getColor(int room)
    {
        checkRoom(room);
        return (roomColor[room - 1]);
    }

    /*
     * Public method: adjacent
     * Usage: if (maze.adjacent(room1, room2)) . . .
     * ---------------------------------------------
     * Returns true if the two rooms are next to each other in
     * the same row or in the same column, which is to say if
     * there is a wall between them.
     */

    public boolean adjacent(int room1, int room2)
    {
        int low = Math.min(room1, room2) - 1;
        int high = Math.max(room1, room2) - 1;

        checkRoom(room1);
        checkRoom(room2);
        return ((high == low + 1 && high % cols != 0) || high == low + cols);
    }

    /*
     * Public method: getWall
     * Usage: state = maze.getWall(room1, room2);
     * ------------------------------------------
     * Returns the state of the wall between two adjacent rooms:
     * GRAY, REMOVED or SOLID.
     */

    public int getWall(int room1, int room2)
    {
        int low = Math.min(room1, room2) - 1;

        checkAdjacent(room1, room2);
        if (Math.abs(room1 - room2) == 1) {
            return (eastWall[low]);
        } else {
            return (southWall[low]);
        }
    }

    /*
     * Public method: countWalls
     * Usage: n = maze.countWalls(state);
     * ----------------------------------
     * Returns the number of walls that are in the given state.
     */

    public int countWalls(int state)
    {
        int n = 0;

        for (int room = 1; room <= getRoomCount(); room++) {
            if (room % cols != 0 && getWall(room, room + 1) == state) n++;
            if (room + cols <= getRoomCount()
                && getWall(room, room + cols) == state) n++;
        }
        return (n);
    }

    /*
     * Public method: isComplete
     * Usage: if (maze.isComplete()) . . .
     * -----------------------------------
     * Returns true when every wall has been decided.
     */

    public boolean isComplete()
    {
        return (countWalls(GRAY) == 0);
    }

    /*
     * Public method: step
     * Usage: which = maze.step(room1, room2);
     * ---------------------------------------
     * Executes one step of the algorithm on the wall between
     * two adjacent rooms.  The result is the number of the case
     * that applied, from 1 to 4 as listed at the top of this
     * file, or 0 if the wall was no longer gray, in which case
     * nothing changes.
     */

    public int step(int room1, int room2)
    {
        int color1, color2;

        if (getWall(room1, room2) != GRAY) return (0);
        color1 = getColor(room1);
        color2 = getColor(room2);
        if (color1 == WHITE && color2 == WHITE) {
            colorCount++;
            roomColor[room1 - 1] = colorCount;
            roomColor[room2 - 1] = colorCount;
            setWall(room1, room2, REMOVED);
            return (1);
        } else if (color1 == WHITE) {
            roomColor[room1 - 1] = color2;
            setWall(room1, room2, REMOVED);
            return (2);
        } else if (color2 == WHITE) {
            roomColor[room2 - 1] = color1;
            setWall(room1, room2, REMOVED);
            return (2);
        } else if (color1 != color2) {
            for (int i = 0; i < roomColor.length; i++) {
                if (roomColor[i] == color2) roomColor[i] = color1;
            }
            setWall(room1, room2, REMOVED);
            return (3);
        } else {
            setWall(room1, room2, SOLID);
            return (4);
        }
    }

    /*
     * Public method: getColorCount
     * ----------------------------
     * Returns how many different colors have been handed out so
     * far; they are numbered from 1 to this value.
     */

    public int getColorCount()
    {
        return (colorCount);
    }

    /* Private methods */

    private void setWall(int room1, int room2, int state)
    {
        int low = Math.min(room1, room2) - 1;

        if (Math.abs(room1 - room2) == 1) {
            eastWall[low] = state;
        } else {
            southWall[low] = state;
        }
    }

    private void checkRoom(int room)
    {
        if (room < 1 || room > rows * cols) {
            throw new IllegalArgumentException("Maze: no room " + room);
        }
    }

    private void checkAdjacent(int room1, int room2)
    {
        if (!adjacent(room1, room2)) {
            throw new IllegalArgumentException("Maze: rooms " + room1
                                               + " and " + room2
                                               + " are not adjacent");
        }
    }
}
