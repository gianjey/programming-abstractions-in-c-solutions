/*
 * File: MazeCanvas.java
 * ---------------------
 * Chapter 17, exercise 14.  A MazeCanvas displays a Maze (see
 * Maze.java) and lets the user build it one wall at a time.
 *
 * The display resembles the diagrams of the book: each room is
 * a numbered square painted in its color, undecided walls are
 * thin gray lines, solid walls are thick black lines and
 * removed walls are simply absent.  The outer boundary is solid
 * except for two openings, above the first room and below the
 * last one, which are the entrance and the exit.
 *
 * A press of the mouse button on or near a wall executes one
 * step of the algorithm on that wall.  Below the maze the
 * canvas shows a line of text saying what the last step did.
 *
 * The Maze class numbers the colors; this class decides what
 * each number looks like.  Since the supply of predefined
 * colors would soon run out, every new color is generated at
 * random, as the exercise suggests.
 *
 * In the Java of the book a component was told about the mouse
 * by calling its mouseDown method.  That mechanism has since
 * been replaced by listeners: here the canvas is its own
 * MouseListener, and mousePressed passes the coordinates on to
 * the method mouseDown.
 */

import java.awt.Canvas;
import java.awt.Color;
import java.awt.FontMetrics;
import java.awt.Graphics;
import java.awt.event.MouseEvent;
import java.awt.event.MouseListener;
import java.util.Vector;

public class MazeCanvas extends Canvas implements MouseListener
{
    private static final long serialVersionUID = 1L;

    /*
     * Constants
     * ---------
     * Dimensions in pixels.  The size of a room is not fixed: it
     * is computed so that the maze fills the canvas.
     */

    private static final int Margin = 20;       /* Around the maze        */
    private static final int StatusHeight = 24; /* Strip for the message  */
    private static final int GrayThickness = 2; /* Undecided walls        */
    private static final int SolidThickness = 4;/* Solid walls, boundary  */

    private transient Maze maze;        /* The maze being displayed       */
    private Vector<Color> colors;       /* Color for each color number    */
    private String status;              /* Message shown below the maze   */

    /*
     * Public constructor: MazeCanvas
     * Usage: canvas = new MazeCanvas(rows, cols);
     * -------------------------------------------
     * Creates a canvas showing a new maze of the given size.
     */

    public MazeCanvas(int rows, int cols)
    {
        colors = new Vector<Color>();
        createMaze(rows, cols);
    }

    /*
     * Public method: init
     * -------------------
     * Completes the setup of a new canvas: background color, and
     * the canvas itself as the receiver of its mouse events.  It
     * must be called once, after the constructor.
     */

    public void init()
    {
        setBackground(Color.white);
        addMouseListener(this);
    }

    /*
     * Public method: reset
     * Usage: canvas.reset();
     * ----------------------
     * Starts again with a new maze of the same size.
     */

    public void reset()
    {
        createMaze(maze.getRows(), maze.getCols());
        repaint();
    }

    private void createMaze(int rows, int cols)
    {
        maze = new Maze(rows, cols);
        colors.removeAllElements();
        colors.addElement(Color.white);         /* Color number 0 */
        status = "Click on a gray wall.";
    }

    /*
     * Public methods: getMaze, getStatus
     * ----------------------------------
     * Return the maze on display and the current message.
     */

    public Maze getMaze()
    {
        return (maze);
    }

    public String getStatus()
    {
        return (status);
    }

    /*
     * Public method: mouseDown
     * Usage: canvas.mouseDown(x, y);
     * ------------------------------
     * Responds to a press of the mouse button at (x, y): if the
     * point is on or near a wall, executes one step of the
     * algorithm on that wall.
     */

    public void mouseDown(int x, int y)
    {
        int[] wall = findWall(x, y);

        if (wall == null) {
            status = "No wall there: click on a gray wall.";
            repaint();
        } else {
            stepWall(wall[0], wall[1]);
        }
    }

    /*
     * Public method: stepWall
     * Usage: canvas.stepWall(room1, room2);
     * -------------------------------------
     * Executes one step of the algorithm on the wall between two
     * adjacent rooms, records a description of what happened and
     * asks for the display to be brought up to date.
     */

    public void stepWall(int room1, int room2)
    {
        String wall = "Wall " + room1 + "-" + room2 + ": ";

        switch (maze.step(room1, room2)) {
          case 0:
            status = wall + "already decided.";
            break;
          case 1:
            status = wall + "both rooms white; removed, new color.";
            break;
          case 2:
            status = wall + "one room white; removed, color extended.";
            break;
          case 3:
            status = wall + "different colors; removed, chains merged.";
            break;
          case 4:
            status = wall + "same color; made solid.";
            break;
        }
        if (maze.isComplete()) status += "  Maze complete.";
        repaint();
    }

    /*
     * Public methods: stepRandomWall, finish
     * Usage: canvas.stepRandomWall();
     *        canvas.finish();
     * --------------------------------------
     * The first method executes one step on a gray wall chosen
     * at random, if there is one left.  The second repeats that
     * until the maze is complete, which amounts to running the
     * whole algorithm with the walls taken in random order.
     */

    public void stepRandomWall()
    {
        Vector<int[]> gray = new Vector<int[]>();
        int cols = maze.getCols();

        for (int room = 1; room <= maze.getRoomCount(); room++) {
            if (room % cols != 0
                && maze.getWall(room, room + 1) == Maze.GRAY) {
                gray.addElement(new int[] { room, room + 1 });
            }
            if (room + cols <= maze.getRoomCount()
                && maze.getWall(room, room + cols) == Maze.GRAY) {
                gray.addElement(new int[] { room, room + cols });
            }
        }
        if (gray.isEmpty()) {
            status = "Maze complete: no gray walls left.";
            repaint();
        } else {
            int[] wall = gray.elementAt(randomInteger(0, gray.size() - 1));
            stepWall(wall[0], wall[1]);
        }
    }

    public void finish()
    {
        while (!maze.isComplete()) {
            stepRandomWall();
        }
        status = "Maze complete.";
        repaint();
    }

    /*
     * Public method: paint
     * --------------------
     * Draws the maze in three layers: the colored rooms with
     * their numbers, then the gray walls, then the solid walls
     * and the outer boundary, so that black always ends up on
     * top where lines meet.  The message goes at the bottom.
     */

    public void paint(Graphics g)
    {
        int cell = cellSize();
        int x0 = originX(), y0 = originY();
        int rows = maze.getRows(), cols = maze.getCols();
        FontMetrics fm = g.getFontMetrics(g.getFont());

        for (int room = 1; room <= maze.getRoomCount(); room++) {
            int x = x0 + ((room - 1) % cols) * cell;
            int y = y0 + ((room - 1) / cols) * cell;
            String label = Integer.toString(room);

            g.setColor(colorFor(maze.getColor(room)));
            g.fillRect(x, y, cell, cell);
            g.setColor(Color.black);
            g.drawString(label, x + (cell - fm.stringWidth(label)) / 2,
                         y + cell / 2 + fm.getAscent() / 2);
        }
        drawWalls(g, Maze.GRAY, Color.gray, GrayThickness);
        drawWalls(g, Maze.SOLID, Color.black, SolidThickness);
        g.setColor(Color.black);
        /* Top (open above room 1) and bottom (open below the last room). */
        drawThickLine(g, x0 + cell, y0, x0 + cols * cell, y0, SolidThickness);
        drawThickLine(g, x0, y0 + rows * cell, x0 + (cols - 1) * cell,
                      y0 + rows * cell, SolidThickness);
        /* Left and right sides. */
        drawThickLine(g, x0, y0, x0, y0 + rows * cell, SolidThickness);
        drawThickLine(g, x0 + cols * cell, y0, x0 + cols * cell,
                      y0 + rows * cell, SolidThickness);
        g.drawString(status, Margin,
                     getSize().height - StatusHeight / 2);
    }

    /*
     * Private method: drawWalls
     * -------------------------
     * Draws all the walls between rooms that are in the given
     * state, in the given color and thickness.
     */

    private void drawWalls(Graphics g, int state, Color color, int thickness)
    {
        int cols = maze.getCols();

        g.setColor(color);
        for (int room = 1; room <= maze.getRoomCount(); room++) {
            if (room % cols != 0 && maze.getWall(room, room + 1) == state) {
                int[] ends = wallEnds(room, room + 1);
                drawThickLine(g, ends[0], ends[1], ends[2], ends[3],
                              thickness);
            }
            if (room + cols <= maze.getRoomCount()
                && maze.getWall(room, room + cols) == state) {
                int[] ends = wallEnds(room, room + cols);
                drawThickLine(g, ends[0], ends[1], ends[2], ends[3],
                              thickness);
            }
        }
    }

    /*
     * Private method: drawThickLine
     * -----------------------------
     * Draws a horizontal or vertical line of the given thickness
     * centered on the segment from (x0, y0) to (x1, y1), as a
     * solid rectangle.  The ends are extended by half the
     * thickness so that lines meeting at a corner join cleanly.
     */

    private void drawThickLine(Graphics g, int x0, int y0, int x1, int y1,
                               int thickness)
    {
        int half = thickness / 2;

        g.fillRect(x0 - half, y0 - half,
                   x1 - x0 + thickness, y1 - y0 + thickness);
    }

    /*
     * Methods: cellSize, originX, originY
     * -----------------------------------
     * Return the side of a room in pixels and the coordinates of
     * the upper-left corner of the maze, for the present size of
     * the canvas.  The maze is as large as fits above the
     * message strip and is centered horizontally.
     */

    int cellSize()
    {
        int across = (getSize().width - 2 * Margin) / maze.getCols();
        int down = (getSize().height - 2 * Margin - StatusHeight)
                     / maze.getRows();

        return (Math.max(Math.min(across, down), 4));
    }

    int originX()
    {
        return ((getSize().width - cellSize() * maze.getCols()) / 2);
    }

    int originY()
    {
        return (Margin);
    }

    /*
     * Method: wallEnds
     * Usage: ends = wallEnds(room1, room2);
     * -------------------------------------
     * Returns the coordinates { x0, y0, x1, y1 } of the two ends
     * of the wall between two adjacent rooms, the first being
     * the upper or the left one.
     */

    int[] wallEnds(int room1, int room2)
    {
        int cell = cellSize();
        int low = Math.min(room1, room2) - 1;
        int high = Math.max(room1, room2) - 1;
        int cols = maze.getCols();
        int x = originX() + (high % cols) * cell;
        int y = originY() + (high / cols) * cell;

        if (high == low + cols) {
            return (new int[] { x, y, x + cell, y });       /* Horizontal */
        } else {
            return (new int[] { x, y, x, y + cell });       /* Vertical   */
        }
    }

    /*
     * Method: findWall
     * Usage: wall = findWall(x, y);
     * -----------------------------
     * Returns the wall closest to the point (x, y) as a pair of
     * room numbers { room1, room2 }, or null if no wall is
     * within a quarter of a room of the point.  The search looks
     * at every wall between rooms, whatever its state.
     */

    int[] findWall(int x, int y)
    {
        int[] best = null;
        double bestDistance = Math.max(cellSize() / 4.0, 3);
        int cols = maze.getCols();

        for (int room = 1; room <= maze.getRoomCount(); room++) {
            int[] others = { room + 1, room + cols };   /* Right, below */
            for (int i = 0; i < others.length; i++) {
                if (others[i] <= maze.getRoomCount()
                    && maze.adjacent(room, others[i])) {
                    double d = distanceToWall(x, y,
                                              wallEnds(room, others[i]));
                    if (d < bestDistance) {
                        bestDistance = d;
                        best = new int[] { room, others[i] };
                    }
                }
            }
        }
        return (best);
    }

    /*
     * Private method: distanceToWall
     * ------------------------------
     * Returns the distance from the point (x, y) to the nearest
     * point of a horizontal or vertical segment.
     */

    private double distanceToWall(int x, int y, int[] ends)
    {
        int nearX = Math.max(ends[0], Math.min(x, ends[2]));
        int nearY = Math.max(ends[1], Math.min(y, ends[3]));

        return (Math.sqrt((x - nearX) * (x - nearX)
                          + (y - nearY) * (y - nearY)));
    }

    /*
     * Method: colorFor
     * Usage: color = colorFor(number);
     * --------------------------------
     * Returns the color that stands for a color number of the
     * maze, creating new random colors as new numbers appear.
     */

    Color colorFor(int number)
    {
        while (colors.size() <= number) {
            colors.addElement(chooseRandomColor());
        }
        return (colors.elementAt(number));
    }

    /*
     * Private methods: chooseRandomColor, randomInteger
     * -------------------------------------------------
     * The first returns a randomly defined color, in the manner
     * of the method given in the exercise.  Some restrictions
     * keep the display legible: the components are not too low,
     * so that the room number shows on the color, and they are
     * not all nearly equal, so that the color cannot be taken
     * for white or for the gray of the walls.  A color already
     * in use is not chosen again.  The second method returns a
     * random integer between low and high, inclusive, like the
     * method of the same name in the chapter.
     */

    private Color chooseRandomColor()
    {
        Color color;
        int red, green, blue, spread;

        do {
            red = randomInteger(110, 255);
            green = randomInteger(110, 255);
            blue = randomInteger(110, 255);
            spread = Math.max(red, Math.max(green, blue))
                       - Math.min(red, Math.min(green, blue));
            color = new Color(red, green, blue);
        } while (spread < 60 || colors.contains(color));
        return (color);
    }

    private int randomInteger(int low, int high)
    {
        return (low + (int) ((high - low + 1) * Math.random()));
    }

    /*
     * MouseListener methods
     * ---------------------
     * Only presses matter here.
     */

    public void mousePressed(MouseEvent e)
    {
        mouseDown(e.getX(), e.getY());
    }

    public void mouseReleased(MouseEvent e) {}
    public void mouseClicked(MouseEvent e) {}
    public void mouseEntered(MouseEvent e) {}
    public void mouseExited(MouseEvent e) {}
}
