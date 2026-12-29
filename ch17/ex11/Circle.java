/*
 * File: Circle.java
 * -----------------
 * Chapter 17, exercises 10 and 11.  The class of circles: the
 * ovals whose width and height are equal (see Shape.java).
 * Drawing and the inside test are inherited from Oval.
 */

public class Circle extends Oval
{
    /*
     * Constructor: Circle
     * Usage: shape = new Circle(x0, y0, x1, y1);
     * ------------------------------------------
     * Takes the same arguments as Oval.  The diameter is the
     * smaller of the two distances covered by the mouse, and the
     * box around the circle keeps the corner (x0, y0), where the
     * mouse went down, extending from there toward (x1, y1).
     */

    public Circle(int x0, int y0, int x1, int y1)
    {
        super(squareBoxFrom(x0, y0, x1, y1));
    }
}
