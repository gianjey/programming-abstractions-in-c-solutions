/*
 * File: Line.java
 * ---------------
 * Chapter 17, exercises 10 and 11.  The class of straight line
 * segments, added to the Shape hierarchy by exercise 10 (see
 * Shape.java).
 */

import java.awt.Graphics;

public class Line extends Shape
{
    /*
     * Constant: Tolerance
     * -------------------
     * A line has no width, so no point is inside it in the
     * mathematical sense.  To make it possible to select a line
     * with the mouse, a point counts as inside if it is no more
     * than this number of pixels away from the line.
     */

    public static final int Tolerance = 2;

    /*
     * Instance variables
     * ------------------
     * The enclosing box kept by Shape is not enough to describe
     * a line, because it does not say which of the two diagonals
     * the line is.  The endpoints are therefore stored as well.
     */

    private int x0, y0, x1, y1;

    /*
     * Constructor: Line
     * Usage: shape = new Line(x0, y0, x1, y1);
     * ----------------------------------------
     * Creates the line from (x0, y0) to (x1, y1).
     */

    public Line(int x0, int y0, int x1, int y1)
    {
        this.x0 = x0;
        this.y0 = y0;
        this.x1 = x1;
        this.y1 = y1;
        x = Math.min(x0, x1);
        y = Math.min(y0, y1);
        width = Math.abs(x1 - x0);
        height = Math.abs(y1 - y0);
    }

    /*
     * Public method: draw
     * -------------------
     * Draws the line.  There is nothing to fill, so a filled
     * line looks like any other line of its color.
     */

    public void draw(Graphics g)
    {
        g.setColor(color);
        g.drawLine(x0, y0, x1, y1);
    }

    /*
     * Public method: inside
     * ---------------------
     * Uses the strategy suggested in the exercise: find the
     * point of the line that has the same x coordinate as the
     * test point and see whether its y coordinate is close
     * enough to y.  The x coordinate must also fall within the
     * extent of the line (give or take the tolerance), because
     * the segment does not go on forever.
     *
     * For a steep line this would be too strict -- the line
     * moves several pixels in y for each pixel in x, and a
     * vertical line has no single y for its x -- so when the
     * line is taller than it is wide the roles of x and y are
     * exchanged.  A line reduced to one point is handled
     * separately.
     */

    public boolean inside(int x, int y)
    {
        double onLine;

        if (width == 0 && height == 0) {
            return (Math.abs(x - x0) <= Tolerance
                    && Math.abs(y - y0) <= Tolerance);
        }
        if (width >= height) {
            if (x < this.x - Tolerance || x > this.x + width + Tolerance) {
                return (false);
            }
            onLine = y0 + (double) (y1 - y0) * (x - x0) / (x1 - x0);
            return (Math.abs(y - onLine) <= Tolerance);
        } else {
            if (y < this.y - Tolerance || y > this.y + height + Tolerance) {
                return (false);
            }
            onLine = x0 + (double) (x1 - x0) * (y - y0) / (y1 - y0);
            return (Math.abs(x - onLine) <= Tolerance);
        }
    }
}
