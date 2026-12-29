/*
 * File: Rect.java
 * ---------------
 * Chapter 17, exercises 10 and 11.  The class of rectangles in
 * the Shape hierarchy (see Shape.java).
 */

import java.awt.Graphics;

public class Rect extends Shape
{
    /*
     * Constructor: Rect
     * Usage: shape = new Rect(x0, y0, x1, y1);
     * ----------------------------------------
     * Creates the rectangle that has (x0, y0) and (x1, y1) as
     * diagonally opposite corners, in any order: these are the
     * points where the mouse button goes down and comes up.  The
     * form without arguments exists for the benefit of the
     * Square subclass, which fills in the fields itself.
     */

    protected Rect() {}

    public Rect(int x0, int y0, int x1, int y1)
    {
        x = Math.min(x0, x1);
        y = Math.min(y0, y1);
        width = Math.abs(x1 - x0);
        height = Math.abs(y1 - y0);
    }

    /*
     * Public method: draw
     * -------------------
     * Draws the rectangle.  The outline covers the pixels from
     * x to x + width and from y to y + height inclusive; a
     * filled rectangle covers exactly the same area.
     */

    public void draw(Graphics g)
    {
        g.setColor(color);
        if (filled) {
            g.fillRect(x, y, width + 1, height + 1);
        } else {
            g.drawRect(x, y, width, height);
        }
    }

    /*
     * Public method: inside
     * ---------------------
     * A point is inside a rectangle if each of its coordinates
     * lies between those of two opposite corners.
     */

    public boolean inside(int x, int y)
    {
        return (x >= this.x && x <= this.x + width
                && y >= this.y && y <= this.y + height);
    }
}
