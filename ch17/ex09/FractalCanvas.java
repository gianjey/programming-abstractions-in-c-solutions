/*
 * File: FractalCanvas.java
 * ------------------------
 * Chapter 17, exercise 9.  A FractalCanvas is the drawing
 * surface of the fractal program: a Canvas whose paint method
 * draws a Koch fractal (the "snowflake" of Chapter 5) of a
 * given order in a given color.  Keeping the drawing in its own
 * Canvas, apart from the menus, follows the design of the
 * DrawApplet example in the book.
 *
 * The snowflake of order 0 is an equilateral triangle.  Each
 * higher order replaces every straight edge by four edges one
 * third as long: the middle third is replaced by the other two
 * sides of an equilateral triangle that points outward.
 *
 * As in Chapter 5, the figure is traced by a pen that moves by
 * a distance in a direction given in degrees (counterclockwise
 * from the positive x-axis).  The pen position is kept in
 * floating point, so that rounding to pixels does not build up,
 * and y is negated when moving because Java's y-axis points
 * down.
 */

import java.awt.Canvas;
import java.awt.Color;
import java.awt.Graphics;

public class FractalCanvas extends Canvas
{
    private static final long serialVersionUID = 1L;

    /* Fraction of the smaller canvas dimension the figure occupies. */

    private static final double FillFraction = 0.9;

    private Color color = Color.black;  /* Color of the fractal      */
    private int order = 0;              /* Order of the fractal      */

    private double penX, penY;          /* Current pen position      */
    private int segmentCount;           /* Lines drawn by last paint */

    /*
     * Public methods: setColor, setOrder
     * Usage: canvas.setColor(color);
     *        canvas.setOrder(order);
     * ----------------------------------
     * These methods let the enclosing program change what the
     * canvas shows.  Each one records the new value and asks for
     * the canvas to be repainted; the drawing itself happens
     * only in paint.
     */

    public void setColor(Color color)
    {
        this.color = color;
        repaint();
    }

    public void setOrder(int order)
    {
        this.order = order;
        repaint();
    }

    public Color getColor()
    {
        return (color);
    }

    public int getOrder()
    {
        return (order);
    }

    /*
     * Public method: paint
     * --------------------
     * Draws the fractal centered in the canvas.  Every corner of
     * a snowflake lies on or inside the circle through the three
     * corners of the starting triangle, whose radius is the edge
     * length divided by the square root of 3; the edge is chosen
     * so that this circle fills FillFraction of the canvas.  The
     * pen starts at the lower-left corner of the triangle and
     * goes around it counterclockwise: right along the base,
     * then up to the top, then back down.  With that direction
     * of travel the bumps, which turn right first, point
     * outward.
     */

    public void paint(Graphics g)
    {
        int width = getSize().width;
        int height = getSize().height;
        double radius = FillFraction * Math.min(width, height) / 2.0;
        double edge = radius * Math.sqrt(3);

        g.setColor(color);
        segmentCount = 0;
        penX = width / 2.0 - edge / 2;
        penY = height / 2.0 + radius / 2;
        drawFractalLine(g, edge, 0, order);
        drawFractalLine(g, edge, 120, order);
        drawFractalLine(g, edge, 240, order);
    }

    /*
     * Private method: drawFractalLine
     * Usage: drawFractalLine(g, len, theta, order);
     * ---------------------------------------------
     * Draws a fractal line of the given order that covers the
     * distance len in the direction theta.  A line of order 0 is
     * straight.  A line of order n consists of four lines of
     * order n - 1, each a third as long: one straight ahead, one
     * turned 60 degrees to the right, one turned 60 degrees to
     * the left, and one straight ahead again.
     */

    private void drawFractalLine(Graphics g, double len, double theta,
                                 int order)
    {
        if (order == 0) {
            drawPolarLine(g, len, theta);
        } else {
            drawFractalLine(g, len / 3, theta, order - 1);
            drawFractalLine(g, len / 3, theta - 60, order - 1);
            drawFractalLine(g, len / 3, theta + 60, order - 1);
            drawFractalLine(g, len / 3, theta, order - 1);
        }
    }

    /*
     * Private method: drawPolarLine
     * Usage: drawPolarLine(g, r, theta);
     * ----------------------------------
     * Draws a line of length r from the pen position in the
     * direction theta, measured in degrees counterclockwise from
     * the +x axis as seen on the screen, and leaves the pen at
     * the far end.
     */

    private void drawPolarLine(Graphics g, double r, double theta)
    {
        double radians = Math.toRadians(theta);
        double x = penX + r * Math.cos(radians);
        double y = penY - r * Math.sin(radians);

        g.drawLine((int) Math.round(penX), (int) Math.round(penY),
                   (int) Math.round(x), (int) Math.round(y));
        penX = x;
        penY = y;
        segmentCount++;
    }

    /*
     * Methods for testing: getSegmentCount, getPenX, getPenY
     * ------------------------------------------------------
     * Report how many straight lines the last call to paint
     * drew and where it left the pen.
     */

    int getSegmentCount()
    {
        return (segmentCount);
    }

    double getPenX()
    {
        return (penX);
    }

    double getPenY()
    {
        return (penY);
    }
}
