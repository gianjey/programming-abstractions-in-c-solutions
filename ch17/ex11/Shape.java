/*
 * File: Shape.java
 * ----------------
 * Chapter 17, exercises 10 and 11.  Shape is the abstract root
 * of the hierarchy of figures used by the drawing program:
 *
 *    Shape
 *       Rect
 *          Square
 *       Oval
 *          Circle
 *       Line
 *
 * The hierarchy follows the one presented in the book (Shape,
 * Rect, Square, Oval and Circle, with the same constructor
 * arguments and the same draw, setColor and getColor methods);
 * the code is written from scratch.  Exercise 10 adds to it
 * the Line subclass, the inside method, which tells whether a
 * point lies within a shape, and the possibility of drawing a
 * shape filled instead of as an outline.
 *
 * The book defines the whole hierarchy in the single file
 * Shape.java.  Java allows only one public class per file, so
 * here each class has its own file.
 */

import java.awt.Color;
import java.awt.Graphics;

public abstract class Shape
{
    /*
     * Instance variables
     * ------------------
     * The variables x and y are the coordinates of the upper-left
     * corner of the box that encloses the shape; width and height
     * are the dimensions of that box and are never negative.
     * Each shape also records its color and whether it is to be
     * drawn solid.
     */

    protected int x, y;
    protected int width, height;
    protected Color color;
    protected boolean filled;

    /*
     * Protected constructor: Shape
     * ----------------------------
     * Called automatically by the constructors of the
     * subclasses.  It makes sure that every new shape has a
     * legal color and starts out as an outline.
     */

    protected Shape()
    {
        color = Color.black;
        filled = false;
    }

    /*
     * Abstract method: draw
     * Usage: shape.draw(g);
     * ---------------------
     * Draws the shape in the graphics context g, in its own
     * color, as an outline or solid according to its state.
     */

    public abstract void draw(Graphics g);

    /*
     * Abstract method: inside
     * Usage: if (shape.inside(x, y)) . . .
     * ------------------------------------
     * Returns true if the point (x, y) lies inside the shape or
     * on its boundary.  Like draw, this method applies to every
     * shape but is implemented separately by each kind.
     */

    public abstract boolean inside(int x, int y);

    /*
     * Public methods: setColor, getColor
     * Usage: shape.setColor(color);
     *        color = shape.getColor();
     * ----------------------------------
     * Set and return the color of the shape.
     */

    public void setColor(Color color)
    {
        this.color = color;
    }

    public Color getColor()
    {
        return (color);
    }

    /*
     * Public methods: fill, isFilled
     * Usage: shape.fill(color);
     *        if (shape.isFilled()) . . .
     * ------------------------------
     * The fill method turns the shape into a solid figure of the
     * given color.  For a shape that has no interior, such as a
     * line, the only visible effect is the change of color.
     */

    public void fill(Color color)
    {
        this.color = color;
        filled = true;
    }

    public boolean isFilled()
    {
        return (filled);
    }
}
