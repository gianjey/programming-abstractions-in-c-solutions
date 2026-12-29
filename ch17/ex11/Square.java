/*
 * File: Square.java
 * -----------------
 * Chapter 17, exercises 10 and 11.  The class of squares: the
 * rectangles whose sides are equal (see Shape.java).  Drawing
 * and the inside test are inherited from Rect.
 */

public class Square extends Rect
{
    /*
     * Constructor: Square
     * Usage: shape = new Square(x0, y0, x1, y1);
     * ------------------------------------------
     * Takes the same arguments as Rect.  The side of the square
     * is the smaller of the two distances covered by the mouse,
     * and the square keeps the corner (x0, y0), where the mouse
     * went down, extending from there toward (x1, y1).
     */

    public Square(int x0, int y0, int x1, int y1)
    {
        super(squareBoxFrom(x0, y0, x1, y1));
    }
}
