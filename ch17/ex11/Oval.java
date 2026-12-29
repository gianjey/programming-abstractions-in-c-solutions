/*
 * File: Oval.java
 * ---------------
 * Chapter 17, exercises 10 and 11.  The class of ovals in the
 * Shape hierarchy (see Shape.java).
 */

import java.awt.Graphics;
import java.awt.Rectangle;

public class Oval extends Shape
{
    /*
     * Constructor: Oval
     * Usage: shape = new Oval(x0, y0, x1, y1);
     * ----------------------------------------
     * Creates the oval inscribed in the rectangle that has
     * (x0, y0) and (x1, y1) as diagonally opposite corners.
     */

    public Oval(int x0, int y0, int x1, int y1)
    {
        this(boxBetween(x0, y0, x1, y1));
    }

    /*
     * Protected constructor: Oval
     * ---------------------------
     * Creates the oval inscribed in the given box.  The Circle
     * subclass uses it, after working out a box of its own.
     */

    protected Oval(Rectangle box)
    {
        super(box);
    }

    /*
     * Protected methods: paintBoundary, paintInterior
     * -----------------------------------------------
     * A filled oval is the solid interior plus the outline, so
     * that it covers the same pixels as the outline version.
     */

    protected void paintBoundary(Graphics g)
    {
        g.drawOval(left(), top(), wide(), high());
    }

    protected void paintInterior(Graphics g)
    {
        g.fillOval(left(), top(), wide(), high());
    }

    /*
     * Public method: inside
     * ---------------------
     * The book supplies a version of this method; this one is
     * a different formulation of the same test.  An oval is a
     * circle stretched by different amounts along the two axes.
     * Dividing the distances of the point from the center by the
     * two radii undoes the stretching, and the point is inside
     * if it then falls within a circle of radius 1.
     *
     * Each radius is taken half a pixel larger than half the
     * dimension of the box.  The pixels on the outline then
     * count as inside, as they do for a rectangle, and an oval
     * that is very thin, or has no width or height at all (the
     * outline of which is a straight segment), can still be
     * selected by clicking on it.
     */

    public boolean inside(int x, int y)
    {
        double dx, dy;

        dx = (x - (left() + wide() / 2.0)) / (wide() / 2.0 + 0.5);
        dy = (y - (top() + high() / 2.0)) / (high() / 2.0 + 0.5);
        return (dx * dx + dy * dy <= 1.0);
    }
}
