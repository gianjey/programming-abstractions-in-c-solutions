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
 * The class names, the constructor arguments of the concrete
 * classes and the methods draw, setColor and getColor are those
 * of the hierarchy in the book, because the exercises refer to
 * them.  The implementation is this repository's own and is
 * organized differently:
 *
 *  - the position and size of a shape are kept here, in a
 *    private java.awt.Rectangle, and nowhere else.  The static
 *    methods boxBetween and squareBoxFrom turn the two points
 *    of a mouse gesture into such a box, and the constructors
 *    of the subclasses hand the result to this class;
 *
 *  - draw is implemented once, here.  It sets the color and
 *    calls paintInterior (only for a filled shape) and then
 *    paintBoundary, which are what each subclass supplies.
 *
 * Exercise 10 adds the Line subclass, the inside method, which
 * tells whether a point lies within a shape and is implemented
 * separately by each kind of shape, and the possibility of
 * drawing a shape filled instead of as an outline.
 *
 * The book defines the whole hierarchy in the single file
 * Shape.java.  Java allows only one public class per file, so
 * here each class has its own file.
 */

import java.awt.Color;
import java.awt.Graphics;
import java.awt.Rectangle;

public abstract class Shape
{
    private final Rectangle box;    /* Smallest box around the shape */
    private Color ink;              /* Color it is drawn in          */
    private boolean solid;          /* True once it has been filled  */

    /*
     * Protected constructor: Shape
     * ----------------------------
     * Every shape is created from its enclosing box, whose
     * dimensions must not be negative.  A new shape is a black
     * outline.
     */

    protected Shape(Rectangle box)
    {
        this.box = new Rectangle(box);
        ink = Color.black;
        solid = false;
    }

    /*
     * Static methods: boxBetween, squareBoxFrom
     * Usage: box = Shape.boxBetween(x0, y0, x1, y1);
     *        box = Shape.squareBoxFrom(x0, y0, x1, y1);
     * -------------------------------------------------
     * Both compute an enclosing box from the point where the
     * mouse button went down, (x0, y0), and the point where it
     * is now, (x1, y1).  The first returns the box that has the
     * two points as opposite corners, whichever way the mouse
     * went.  The second returns a box with equal sides: it keeps
     * the corner (x0, y0) and grows toward (x1, y1) as far as
     * the shorter of the two distances covered allows.
     */

    protected static Rectangle boxBetween(int x0, int y0, int x1, int y1)
    {
        Rectangle span = new Rectangle(x0, y0, 0, 0);

        span.add(x1, y1);
        return (span);
    }

    protected static Rectangle squareBoxFrom(int x0, int y0, int x1, int y1)
    {
        int reach = Math.min(Math.abs(x1 - x0), Math.abs(y1 - y0));

        return (boxBetween(x0, y0,
                           x0 + reach * Integer.signum(x1 - x0),
                           y0 + reach * Integer.signum(y1 - y0)));
    }

    /*
     * Public method: draw
     * Usage: shape.draw(g);
     * ---------------------
     * Draws the shape in the graphics context g, in its own
     * color: the interior first if the shape has been filled,
     * then the boundary.
     */

    public final void draw(Graphics g)
    {
        g.setColor(ink);
        if (solid) paintInterior(g);
        paintBoundary(g);
    }

    /*
     * Protected methods: paintBoundary, paintInterior
     * -----------------------------------------------
     * The two parts of draw that depend on the kind of shape.
     * The color has already been set when they are called.  A
     * shape that encloses no area, such as a line, keeps the
     * version of paintInterior given here, which paints nothing.
     */

    protected abstract void paintBoundary(Graphics g);

    protected void paintInterior(Graphics g)
    {
        /* Nothing to paint by default */
    }

    /*
     * Abstract method: inside
     * Usage: if (shape.inside(x, y)) . . .
     * ------------------------------------
     * Returns true if the point (x, y) lies inside the shape or
     * on its boundary.
     */

    public abstract boolean inside(int x, int y);

    /*
     * Public method: getBounds
     * Usage: box = shape.getBounds();
     * -------------------------------
     * Returns a copy of the enclosing box: x and y are the
     * coordinates of its upper-left corner, width and height the
     * distances to the opposite corner.
     */

    public Rectangle getBounds()
    {
        return (new Rectangle(box));
    }

    /*
     * Protected methods: left, top, wide, high
     * ----------------------------------------
     * Give the subclasses the position and the dimensions of
     * the enclosing box.
     */

    protected int left()
    {
        return (box.x);
    }

    protected int top()
    {
        return (box.y);
    }

    protected int wide()
    {
        return (box.width);
    }

    protected int high()
    {
        return (box.height);
    }

    /*
     * Protected methods: spansColumn, spansRow
     * Usage: if (spansColumn(x, margin)) . . .
     *        if (spansRow(y, margin)) . . .
     * ----------------------------------------
     * Tell whether the column x, or the row y, crosses the
     * enclosing box enlarged by margin pixels on each side.  The
     * edges of the box count as part of it.
     */

    protected boolean spansColumn(int x, int margin)
    {
        return (x >= box.x - margin && x <= box.x + box.width + margin);
    }

    protected boolean spansRow(int y, int margin)
    {
        return (y >= box.y - margin && y <= box.y + box.height + margin);
    }

    /*
     * Public methods: setColor, getColor
     * Usage: shape.setColor(color);
     *        color = shape.getColor();
     * ----------------------------------
     * Set and return the color of the shape.
     */

    public void setColor(Color color)
    {
        ink = color;
    }

    public Color getColor()
    {
        return (ink);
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
        ink = color;
        solid = true;
    }

    public boolean isFilled()
    {
        return (solid);
    }
}
