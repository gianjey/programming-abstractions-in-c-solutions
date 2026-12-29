/*
 * File: MazeAppletTest.java
 * -------------------------
 * Chapter 17, exercise 14.  Test for the maze program that
 * opens no window.
 *
 * Part 1 tests the Maze class: the example worked out in the
 * exercise, step by step, and then complete runs of the
 * algorithm on mazes of several sizes with the walls taken in
 * random order.  After every single step it checks the
 * invariant on which the algorithm rests (same color = joined
 * by removed walls) and, at the end, that the maze is a tree:
 * all rooms reachable and exactly rooms - 1 passageways, which
 * is the same as saying that every pair of rooms is connected
 * by exactly one path.
 *
 * Part 2 tests the MazeCanvas: where it puts the walls, which
 * wall it finds for a mouse position, the effect of presses on
 * walls, and the picture it paints on an off-screen image.  For
 * a finished maze the picture itself is explored like a real
 * maze, spreading from room 1 over everything that is not
 * painted black, to verify that what is drawn agrees with the
 * model.
 *
 * Part 3 needs a graphical environment (buttons cannot be
 * created without one) and is skipped in headless mode.  It
 * builds the whole MazeApplet with init, without showing it,
 * and clicks its buttons by sending them action events.
 */

import java.awt.Button;
import java.awt.Color;
import java.awt.Component;
import java.awt.Container;
import java.awt.Graphics;
import java.awt.GraphicsEnvironment;
import java.awt.event.ActionEvent;
import java.awt.event.MouseEvent;
import java.awt.image.BufferedImage;
import java.util.Random;
import java.util.Vector;

public class MazeAppletTest
{
    private static final int White = 0xFFFFFF;
    private static int failures = 0;

    public static void main(String[] args)
    {
        testBookExample();
        testErrors();
        testRandomRuns();
        testCanvas();
        testFinishedPicture();
        if (GraphicsEnvironment.isHeadless()) {
            System.out.println("Headless mode: applet construction test "
                               + "skipped.");
        } else {
            testApplet();
        }
        if (failures == 0) {
            System.out.println("All maze tests passed.");
            System.exit(0);
        } else {
            System.out.println(failures + " maze test(s) FAILED.");
            System.exit(1);
        }
    }

    /* The five steps illustrated in the exercise, on the 5x5 maze. */

    private static void testBookExample()
    {
        Maze maze = new Maze(5, 5);

        System.out.println("The example of the book");
        check("initially 25 white rooms and 40 gray walls",
              maze.getRoomCount() == 25 && maze.getWallCount() == 40
              && maze.countWalls(Maze.GRAY) == 40 && allWhite(maze)
              && !maze.isComplete());

        check("wall 12-13: case 1", maze.step(12, 13) == 1);
        check("  12 and 13 share a new color; the wall is gone",
              maze.getColor(12) != Maze.WHITE
              && maze.getColor(12) == maze.getColor(13)
              && maze.getWall(12, 13) == Maze.REMOVED
              && maze.getColor(8) == Maze.WHITE);

        check("wall 9-14: case 1", maze.step(9, 14) == 1);
        check("  9 and 14 share another color",
              maze.getColor(9) == maze.getColor(14)
              && maze.getColor(9) != Maze.WHITE
              && maze.getColor(9) != maze.getColor(12));

        check("wall 8-13: case 2", maze.step(8, 13) == 2);
        check("  8 takes the color of 13",
              maze.getColor(8) == maze.getColor(13)
              && maze.getWall(13, 8) == Maze.REMOVED);

        check("wall 8-9: case 3", maze.step(8, 9) == 3);
        check("  8, 9, 12, 13 and 14 now have one color",
              maze.getColor(8) == maze.getColor(9)
              && maze.getColor(9) == maze.getColor(14)
              && maze.getColor(14) == maze.getColor(12)
              && maze.getColor(12) == maze.getColor(13)
              && maze.getWall(8, 9) == Maze.REMOVED);

        check("wall 13-14: case 4", maze.step(13, 14) == 4);
        check("  the wall is solid and no color has changed",
              maze.getWall(13, 14) == Maze.SOLID
              && maze.getColor(13) == maze.getColor(14));

        check("counts: 4 removed, 1 solid, 35 gray",
              maze.countWalls(Maze.REMOVED) == 4
              && maze.countWalls(Maze.SOLID) == 1
              && maze.countWalls(Maze.GRAY) == 35);
        check("a decided wall is not processed again",
              maze.step(13, 14) == 0 && maze.step(12, 13) == 0
              && maze.getWall(13, 14) == Maze.SOLID
              && maze.getWall(12, 13) == Maze.REMOVED);
        check("the other rooms are still white",
              maze.getColor(1) == Maze.WHITE && maze.getColor(7) == Maze.WHITE
              && maze.getColor(25) == Maze.WHITE);
        check("invariant holds", invariantHolds(maze));
    }

    private static void testErrors()
    {
        Maze maze = new Maze(5, 5);

        System.out.println("Adjacency");
        check("neighbors in a row and in a column",
              maze.adjacent(1, 2) && maze.adjacent(2, 1)
              && maze.adjacent(1, 6) && maze.adjacent(25, 20));
        check("end of one row and start of the next are not adjacent",
              !maze.adjacent(5, 6) && !maze.adjacent(10, 11));
        check("diagonal, distant and identical rooms are not adjacent",
              !maze.adjacent(1, 7) && !maze.adjacent(1, 3)
              && !maze.adjacent(1, 11) && !maze.adjacent(4, 4));
        check("step on non-adjacent rooms is rejected", throwsFor(maze, 5, 6));
        check("room numbers out of range are rejected",
              throwsFor(maze, 0, 1) && throwsFor(maze, 25, 26));
    }

    private static boolean throwsFor(Maze maze, int room1, int room2)
    {
        try {
            maze.step(room1, room2);
            return (false);
        } catch (IllegalArgumentException ex) {
            return (true);
        }
    }

    /* Complete runs with the walls in random order. */

    private static void testRandomRuns()
    {
        int[][] sizes = { { 5, 5 }, { 1, 1 }, { 1, 8 }, { 8, 1 }, { 2, 2 },
                          { 3, 7 }, { 12, 9 }, { 30, 30 } };
        Random random = new Random(1997);

        System.out.println("Complete random runs");
        for (int[] size : sizes) {
            for (int run = 0; run < 20; run++) {
                Maze maze = new Maze(size[0], size[1]);
                Vector<int[]> walls = allWalls(maze);
                boolean invariant = true;
                int[] cases = new int[5];

                while (!walls.isEmpty()) {
                    int[] wall = walls.remove(random.nextInt(walls.size()));
                    cases[maze.step(wall[0], wall[1])]++;
                    if (size[0] <= 12 && !invariantHolds(maze)) {
                        invariant = false;
                    }
                }
                if (run == 0) {
                    System.out.println("  " + size[0] + "x" + size[1]
                                       + ": cases 1-4 applied " + cases[1]
                                       + ", " + cases[2] + ", " + cases[3]
                                       + ", " + cases[4] + " times; "
                                       + maze.countWalls(Maze.REMOVED)
                                       + " passageways, "
                                       + maze.countWalls(Maze.SOLID)
                                       + " solid walls");
                }
                boolean ok = maze.isComplete() && invariant
                    && cases[0] == 0 && isTree(maze) && oneColor(maze)
                    && maze.countWalls(Maze.SOLID)
                         == maze.getWallCount() - (maze.getRoomCount() - 1);
                if (!ok || run == 0) {
                    check(size[0] + "x" + size[1] + " run " + run
                          + ": complete, one color, unique paths", ok);
                }
            }
        }
    }

    /* The canvas: geometry, wall selection, effect of the mouse. */

    private static void testCanvas()
    {
        MazeCanvas canvas = new MazeCanvas(5, 5);
        Maze maze = canvas.getMaze();
        BufferedImage image;
        int cell, x0, y0;

        System.out.println("Canvas");
        canvas.init();
        canvas.setSize(400, 440);
        cell = canvas.cellSize();
        x0 = canvas.originX();
        y0 = canvas.originY();
        System.out.println("  rooms of " + cell + " pixels, maze at (" + x0
                           + ", " + y0 + ")");
        check("the maze fits in the canvas",
              cell > 10 && x0 >= 0 && x0 + 5 * cell <= 400
              && y0 + 5 * cell <= 440);
        int[] ends = canvas.wallEnds(12, 13);
        check("wall 12-13 is the vertical line between the two rooms",
              ends[0] == x0 + 2 * cell && ends[2] == ends[0]
              && ends[1] == y0 + 2 * cell && ends[3] == y0 + 3 * cell);
        ends = canvas.wallEnds(14, 9);
        check("wall 9-14 is the horizontal line between the two rooms",
              ends[0] == x0 + 3 * cell && ends[2] == x0 + 4 * cell
              && ends[1] == y0 + 2 * cell && ends[3] == ends[1]);

        /* Every wall is found from its midpoint, and from a bit off. */
        boolean found = true;
        for (int[] wall : allWalls(maze)) {
            int[] mid = midpoint(canvas, wall[0], wall[1]);
            if (!sameWall(canvas.findWall(mid[0], mid[1]), wall)
                || !sameWall(canvas.findWall(mid[0] + 3, mid[1] - 3), wall)) {
                found = false;
            }
        }
        check("all 40 walls are found at and near their midpoints", found);
        check("the center of a room is not near any wall",
              canvas.findWall(x0 + cell / 2, y0 + cell / 2) == null
              && canvas.findWall(x0 + 2 * cell + cell / 2,
                                 y0 + 3 * cell + cell / 2) == null);
        check("the outer boundary is not a wall between rooms",
              canvas.findWall(x0, y0 + cell / 2) == null
              && canvas.findWall(x0 + cell / 2, y0 + 5 * cell) == null);
        check("a point outside the maze finds nothing",
              canvas.findWall(2, 2) == null);

        /* The initial picture. */
        image = paint(canvas);
        int[] m = midpoint(canvas, 12, 13);
        check("initially rooms are white and walls gray",
              roomPixel(canvas, image, 12) == White
              && pixel(image, m[0], m[1]) == rgb(Color.gray));
        check("the boundary is black, with openings at rooms 1 and 25",
              pixel(image, x0, y0 + cell / 2) == 0
              && pixel(image, x0 + 5 * cell, y0 + cell / 2) == 0
              && pixel(image, x0 + cell + cell / 2, y0) == 0
              && pixel(image, x0 + cell / 2, y0 + 5 * cell) == 0
              && pixel(image, x0 + cell / 2, y0) == White
              && pixel(image, x0 + 4 * cell + cell / 2, y0 + 5 * cell)
                   == White);

        /* The example of the book, this time with the mouse. */
        pressWall(canvas, 12, 13);
        System.out.println("  " + canvas.getStatus());
        pressWall(canvas, 9, 14);
        pressWall(canvas, 8, 13);
        image = paint(canvas);
        int color12 = roomPixel(canvas, image, 12);
        int color9 = roomPixel(canvas, image, 9);
        check("after 12-13, 9-14, 8-13: two colors on the screen",
              color12 != White && color9 != White && color12 != color9
              && roomPixel(canvas, image, 13) == color12
              && roomPixel(canvas, image, 8) == color12
              && roomPixel(canvas, image, 14) == color9
              && roomPixel(canvas, image, 7) == White);
        check("the removed wall is painted over with the room color",
              pixel(image, m[0], m[1]) == color12);
        pressWall(canvas, 8, 9);
        System.out.println("  " + canvas.getStatus());
        image = paint(canvas);
        check("after 8-9: the five rooms have one color on the screen",
              roomPixel(canvas, image, 9) == roomPixel(canvas, image, 8)
              && roomPixel(canvas, image, 14) == roomPixel(canvas, image, 12)
              && roomPixel(canvas, image, 12) == roomPixel(canvas, image, 8)
              && roomPixel(canvas, image, 8) != White);
        pressWall(canvas, 13, 14);
        System.out.println("  " + canvas.getStatus());
        image = paint(canvas);
        m = midpoint(canvas, 13, 14);
        check("after 13-14: that wall is painted black",
              maze.getWall(13, 14) == Maze.SOLID
              && pixel(image, m[0], m[1]) == 0);
        pressWall(canvas, 13, 14);
        check("pressing a decided wall changes nothing",
              canvas.getStatus().indexOf("already decided") >= 0
              && maze.countWalls(Maze.GRAY) == 35);
        canvas.mouseDown(x0 + cell / 2, y0 + cell / 2);
        check("pressing inside a room changes nothing",
              canvas.getStatus().startsWith("No wall")
              && maze.countWalls(Maze.GRAY) == 35);

        /* A real mouse event reaches the same code. */
        m = midpoint(canvas, 1, 2);
        canvas.dispatchEvent(new MouseEvent(canvas, MouseEvent.MOUSE_PRESSED,
                                            System.currentTimeMillis(), 0,
                                            m[0], m[1], 1, false,
                                            MouseEvent.BUTTON1));
        check("a mouse event on wall 1-2 removes it",
              maze.getWall(1, 2) == Maze.REMOVED);

        /* Random steps and reset. */
        canvas.stepRandomWall();
        check("a random step decides exactly one more wall",
              maze.countWalls(Maze.GRAY) == 33);
        canvas.finish();
        check("Finish completes the maze", maze.isComplete() && isTree(maze));
        canvas.stepRandomWall();
        check("a random step on a complete maze does nothing",
              maze.isComplete() && isTree(maze)
              && canvas.getStatus().startsWith("Maze complete"));
        canvas.reset();
        check("reset gives a new, untouched maze of the same size",
              canvas.getMaze() != maze && canvas.getMaze().getRows() == 5
              && canvas.getMaze().countWalls(Maze.GRAY) == 40
              && allWhite(canvas.getMaze()));
    }

    /*
     * Finishes mazes of several sizes and walks through their
     * pictures: starting from the middle of room 1, spread over
     * all the pixels that are not black, staying inside the
     * rectangle of the maze.  Every room must be reached (the
     * picture is connected), and for each pair of adjacent rooms
     * the wall must be painted black exactly when the model says
     * it is solid.
     */

    private static void testFinishedPicture()
    {
        int[][] sizes = { { 5, 5 }, { 3, 8 }, { 10, 10 } };

        System.out.println("Picture of a finished maze");
        for (int[] size : sizes) {
            MazeCanvas canvas = new MazeCanvas(size[0], size[1]);
            Maze maze = canvas.getMaze();
            BufferedImage image;
            boolean wallsAgree = true, oneColor = true;

            canvas.init();
            canvas.setSize(500, 460);
            canvas.finish();
            image = paint(canvas);
            for (int[] wall : allWalls(maze)) {
                int[] mid = midpoint(canvas, wall[0], wall[1]);
                boolean black = pixel(image, mid[0], mid[1]) == 0;
                if (black != (maze.getWall(wall[0], wall[1]) == Maze.SOLID)) {
                    wallsAgree = false;
                }
            }
            for (int room = 1; room <= maze.getRoomCount(); room++) {
                if (roomPixel(canvas, image, room)
                    != roomPixel(canvas, image, 1)) oneColor = false;
            }
            check(size[0] + "x" + size[1] + ": black walls are exactly the "
                  + "solid ones", wallsAgree);
            check(size[0] + "x" + size[1] + ": all rooms painted in one "
                  + "color, not white",
                  oneColor && roomPixel(canvas, image, 1) != White);
            check(size[0] + "x" + size[1] + ": every room can be reached "
                  + "in the picture", floodReachesAll(canvas, image));
        }
    }

    private static boolean floodReachesAll(MazeCanvas canvas,
                                           BufferedImage image)
    {
        Maze maze = canvas.getMaze();
        int cell = canvas.cellSize();
        int left = canvas.originX(), top = canvas.originY();
        int right = left + maze.getCols() * cell;
        int bottom = top + maze.getRows() * cell;
        boolean[][] seen = new boolean[image.getHeight()][image.getWidth()];
        Vector<int[]> pending = new Vector<int[]>();
        int[] start = roomCorner(canvas, 1);

        pending.addElement(start);
        seen[start[1]][start[0]] = true;
        while (!pending.isEmpty()) {
            int[] p = pending.remove(pending.size() - 1);
            int[][] next = { { p[0] + 1, p[1] }, { p[0] - 1, p[1] },
                             { p[0], p[1] + 1 }, { p[0], p[1] - 1 } };
            for (int[] q : next) {
                if (q[0] > left && q[0] < right && q[1] > top && q[1] < bottom
                    && !seen[q[1]][q[0]] && pixel(image, q[0], q[1]) != 0) {
                    seen[q[1]][q[0]] = true;
                    pending.addElement(q);
                }
            }
        }
        for (int room = 1; room <= maze.getRoomCount(); room++) {
            int[] c = roomCorner(canvas, room);
            if (!seen[c[1]][c[0]]) return (false);
        }
        return (true);
    }

    /* The complete user interface (not shown), driven through events. */

    private static void testApplet()
    {
        MazeApplet applet = new MazeApplet(4, 6);
        Container controls;
        Maze maze;

        System.out.println("Applet");
        applet.init();
        applet.getCanvas().setSize(400, 400);
        maze = applet.getCanvas().getMaze();
        controls = (Container) applet.getComponent(0);
        check("three buttons and a 4x6 maze",
              controls.getComponentCount() == 3 && maze.getRows() == 4
              && maze.getCols() == 6 && maze.getWallCount() == 38);
        click(controls, "Random wall");
        check("Random wall button: one wall removed",
              maze.countWalls(Maze.REMOVED) == 1
              && maze.countWalls(Maze.GRAY) == 37);
        click(controls, "Finish");
        check("Finish button: maze complete with unique paths",
              maze.isComplete() && isTree(maze));
        click(controls, "New maze");
        check("New maze button", applet.getCanvas().getMaze() != maze
              && applet.getCanvas().getMaze().countWalls(Maze.GRAY) == 38);
        check("default size is 5x5", defaultRows() == 5);
    }

    private static int defaultRows()
    {
        MazeApplet applet = new MazeApplet();

        applet.init();
        return (applet.getCanvas().getMaze().getRows());
    }

    private static void click(Container controls, String label)
    {
        for (Component c : controls.getComponents()) {
            Button b = (Button) c;
            if (b.getLabel().equals(label)) {
                b.dispatchEvent(new ActionEvent(b,
                                                ActionEvent.ACTION_PERFORMED,
                                                label));
                return;
            }
        }
        throw new IllegalArgumentException("No button " + label);
    }

    /* ----- Properties of a maze ----- */

    private static Vector<int[]> allWalls(Maze maze)
    {
        Vector<int[]> walls = new Vector<int[]>();

        for (int a = 1; a <= maze.getRoomCount(); a++) {
            for (int b = a + 1; b <= maze.getRoomCount(); b++) {
                if (maze.adjacent(a, b)) walls.addElement(new int[] { a, b });
            }
        }
        return (walls);
    }

    private static boolean allWhite(Maze maze)
    {
        for (int room = 1; room <= maze.getRoomCount(); room++) {
            if (maze.getColor(room) != Maze.WHITE) return (false);
        }
        return (true);
    }

    private static boolean oneColor(Maze maze)
    {
        for (int room = 1; room <= maze.getRoomCount(); room++) {
            if (maze.getColor(room) != maze.getColor(1)) return (false);
        }
        return (maze.getRoomCount() == 1 || maze.getColor(1) != Maze.WHITE);
    }

    /*
     * Labels each room with the smallest room number it can
     * reach through removed walls and returns the labels
     * (index 0 is not used).
     */

    private static int[] components(Maze maze)
    {
        int n = maze.getRoomCount();
        int[] label = new int[n + 1];
        Vector<int[]> walls = allWalls(maze);
        boolean changed = true;

        for (int room = 1; room <= n; room++) {
            label[room] = room;
        }
        while (changed) {
            changed = false;
            for (int[] wall : walls) {
                if (maze.getWall(wall[0], wall[1]) == Maze.REMOVED
                    && label[wall[0]] != label[wall[1]]) {
                    int low = Math.min(label[wall[0]], label[wall[1]]);
                    label[wall[0]] = low;
                    label[wall[1]] = low;
                    changed = true;
                }
            }
        }
        return (label);
    }

    /*
     * The invariant: a room is white exactly when no removed
     * wall touches it; two rooms that are not white have the
     * same color exactly when removed walls connect them; and
     * each connected group has one passageway fewer than rooms,
     * so that it contains no closed circuit.
     */

    private static boolean invariantHolds(Maze maze)
    {
        int n = maze.getRoomCount();
        int[] label = components(maze);
        int[] size = new int[n + 1];
        int groups = 0, nonWhite = 0;

        for (int room = 1; room <= n; room++) {
            size[label[room]]++;
        }
        for (int room = 1; room <= n; room++) {
            boolean alone = size[label[room]] == 1;
            if ((maze.getColor(room) == Maze.WHITE) != alone) return (false);
            if (maze.getColor(room) != Maze.WHITE) nonWhite++;
            if (size[room] > 1) groups++;
        }
        for (int a = 1; a <= n; a++) {
            for (int b = a + 1; b <= n; b++) {
                if (maze.getColor(a) != Maze.WHITE
                    && maze.getColor(b) != Maze.WHITE
                    && (maze.getColor(a) == maze.getColor(b))
                         != (label[a] == label[b])) {
                    return (false);
                }
            }
        }
        return (maze.countWalls(Maze.REMOVED) == nonWhite - groups);
    }

    /* All rooms connected by exactly rooms - 1 passageways. */

    private static boolean isTree(Maze maze)
    {
        int[] label = components(maze);

        for (int room = 1; room <= maze.getRoomCount(); room++) {
            if (label[room] != 1) return (false);
        }
        return (maze.countWalls(Maze.REMOVED) == maze.getRoomCount() - 1);
    }

    /* ----- Helpers for the canvas ----- */

    private static int[] midpoint(MazeCanvas canvas, int room1, int room2)
    {
        int[] ends = canvas.wallEnds(room1, room2);

        return (new int[] { (ends[0] + ends[2]) / 2, (ends[1] + ends[3]) / 2 });
    }

    private static boolean sameWall(int[] found, int[] wall)
    {
        return (found != null && Math.min(found[0], found[1]) == wall[0]
                && Math.max(found[0], found[1]) == wall[1]);
    }

    private static void pressWall(MazeCanvas canvas, int room1, int room2)
    {
        int[] mid = midpoint(canvas, room1, room2);

        canvas.mouseDown(mid[0], mid[1]);
    }

    /* A point in the upper-left part of a room, clear of the number. */

    private static int[] roomCorner(MazeCanvas canvas, int room)
    {
        int cell = canvas.cellSize();
        int cols = canvas.getMaze().getCols();

        return (new int[] {
            canvas.originX() + ((room - 1) % cols) * cell + cell / 5,
            canvas.originY() + ((room - 1) / cols) * cell + cell / 5 });
    }

    private static int roomPixel(MazeCanvas canvas, BufferedImage image,
                                 int room)
    {
        int[] p = roomCorner(canvas, room);

        return (pixel(image, p[0], p[1]));
    }

    private static BufferedImage paint(MazeCanvas canvas)
    {
        BufferedImage image =
            new BufferedImage(canvas.getSize().width, canvas.getSize().height,
                              BufferedImage.TYPE_INT_RGB);
        Graphics g = image.getGraphics();

        g.setColor(Color.white);
        g.fillRect(0, 0, image.getWidth(), image.getHeight());
        g.setColor(Color.black);
        canvas.paint(g);
        g.dispose();
        return (image);
    }

    private static int pixel(BufferedImage image, int x, int y)
    {
        return (image.getRGB(x, y) & White);
    }

    private static int rgb(Color color)
    {
        return (color.getRGB() & White);
    }

    private static void check(String what, boolean ok)
    {
        System.out.println("  " + (ok ? "ok " : "FAILED ") + what);
        if (!ok) failures++;
    }
}
