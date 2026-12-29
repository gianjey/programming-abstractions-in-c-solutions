/*
 * File: Rect.java
 * ---------------
 * Chapter 17, exercises 10 and 11.  The class of rectangles in
 * the Shape hierarchy (see Shape.java).
 */

import java.awt.Graphics;
import java.awt.Rectangle;

public class Rect extends Shape
{
    /*
     * Constructor: Rect
     * Usage: shape = new Rect(x0, y0, x1, y1);
     * ----------------------------------------
     * Creates the rectangle that has (x0, y0) and (x1, y1) as
     * diagonally opposite corners, in any order: these are the
     * points where the mouse button goes down and comes up.
     */

    public Rect(int x0, int y0, int x1, int y1)
    {
        this(boxBetween(x0, y0, x1, y1));
    }

    /*
     * Protected constructor: Rect
     * ---------------------------
     * Creates the rectangle that coincides with the given box.
     * The Square subclass uses it, after working out a box of
     * its own.
     */

    protected Rect(Rectangle box)
    {
        super(box);
    }

    /*
     * Protected methods: paintBoundary, paintInterior
     * -----------------------------------------------
     * The outline covers the pixels from the left edge of the
     * box to left + width and from the top to top + height,
     * inclusive; the interior is made one pixel larger each way
     * than the box so that it covers exactly the same area.
     */

    protected void paintBoundary(Graphics g)
    {
        g.drawRect(left(), top(), wide(), high());
    }

    protected void paintInterior(Graphics g)
    {
        g.fillRect(left(), top(), wide() + 1, high() + 1);
    }

    /*
     * Public method: inside
     * ---------------------
     * A point is inside a rectangle if both its column and its
     * row cross the box.
     */

    public boolean inside(int x, int y)
    {
        return (spansColumn(x, 0) && spansRow(y, 0));
    }
}
