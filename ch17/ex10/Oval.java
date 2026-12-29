/*
 * File: Oval.java
 * ---------------
 * Chapter 17, exercises 10 and 11.  The class of ovals in the
 * Shape hierarchy (see Shape.java).
 */

import java.awt.Graphics;

public class Oval extends Shape
{
    /*
     * Constructor: Oval
     * Usage: shape = new Oval(x0, y0, x1, y1);
     * ----------------------------------------
     * Creates the oval inscribed in the rectangle that has
     * (x0, y0) and (x1, y1) as diagonally opposite corners.  The
     * form without arguments exists for the benefit of the
     * Circle subclass, which fills in the fields itself.
     */

    protected Oval() {}

    public Oval(int x0, int y0, int x1, int y1)
    {
        x = Math.min(x0, x1);
        y = Math.min(y0, y1);
        width = Math.abs(x1 - x0);
        height = Math.abs(y1 - y0);
    }

    /*
     * Public method: draw
     * -------------------
     * Draws the oval.  A filled oval is drawn as the solid
     * interior plus the outline, so that it covers the same
     * pixels as the outline version.
     */

    public void draw(Graphics g)
    {
        g.setColor(color);
        if (filled) {
            g.fillOval(x, y, width, height);
        }
        g.drawOval(x, y, width, height);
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

        dx = (x - (this.x + width / 2.0)) / (width / 2.0 + 0.5);
        dy = (y - (this.y + height / 2.0)) / (height / 2.0 + 0.5);
        return (dx * dx + dy * dy <= 1.0);
    }
}
