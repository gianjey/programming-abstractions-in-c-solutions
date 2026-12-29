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
     * Takes the same arguments as Oval.  The diameter of the
     * circle is the smaller of the two distances covered by the
     * mouse, and the enclosing square keeps the corner (x0, y0),
     * where the mouse went down, extending toward (x1, y1).
     */

    public Circle(int x0, int y0, int x1, int y1)
    {
        int diameter = Math.min(Math.abs(x1 - x0), Math.abs(y1 - y0));

        width = diameter;
        height = diameter;
        x = (x1 >= x0) ? x0 : x0 - diameter;
        y = (y1 >= y0) ? y0 : y0 - diameter;
    }
}
