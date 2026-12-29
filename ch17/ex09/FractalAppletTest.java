/*
 * File: FractalAppletTest.java
 * ----------------------------
 * Chapter 17, exercise 9.  Test for the fractal program that
 * opens no window.
 *
 * Part 1 paints a FractalCanvas on an off-screen image for each
 * order from 0 to 5 and checks the number of lines drawn (3
 * times 4 to the order), that the pen comes back to where it
 * started, that only the chosen color is used, that the figure
 * is centered and fits in the canvas, and that the corners of
 * the starting triangle are where they should be.
 *
 * Part 2 needs a graphical environment (menus cannot be created
 * without one) and is skipped in headless mode.  It builds the
 * whole FractalApplet with init, without showing it, and checks
 * that selections reach the canvas.
 */

import java.awt.Color;
import java.awt.Graphics;
import java.awt.GraphicsEnvironment;
import java.awt.image.BufferedImage;

public class FractalAppletTest
{
    private static final int White = 0xFFFFFF;
    private static int failures = 0;

    public static void main(String[] args)
    {
        int previousInk = 0;

        for (int order = 0; order <= FractalApplet.MaxOrder; order++) {
            int ink = testCanvas(order, 400, 300, Color.blue);
            check("order " + order + " uses more ink than order "
                  + (order - 1), ink > previousInk);
            previousInk = ink;
        }
        testCanvas(3, 301, 517, Color.red);
        testTriangle();
        if (GraphicsEnvironment.isHeadless()) {
            System.out.println("Headless mode: applet construction test "
                               + "skipped.");
        } else {
            testApplet();
        }
        if (failures == 0) {
            System.out.println("All fractal tests passed.");
            System.exit(0);
        } else {
            System.out.println(failures + " fractal test(s) FAILED.");
            System.exit(1);
        }
    }

    /* Paints one fractal and returns the number of colored pixels. */

    private static int testCanvas(int order, int width, int height,
                                  Color color)
    {
        FractalCanvas canvas = new FractalCanvas();
        BufferedImage image = paint(canvas, order, width, height, color);
        int expected = 3 * (int) Math.pow(4, order);
        int ink = 0, other = 0;
        int minX = width, maxX = -1, minY = height, maxY = -1;
        double radius = 0.9 * Math.min(width, height) / 2.0;
        double startX = width / 2.0 - radius * Math.sqrt(3) / 2;
        double startY = height / 2.0 + radius / 2;

        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                int c = image.getRGB(x, y) & White;
                if (c == (color.getRGB() & White)) {
                    ink++;
                    minX = Math.min(minX, x);
                    maxX = Math.max(maxX, x);
                    minY = Math.min(minY, y);
                    maxY = Math.max(maxY, y);
                } else if (c != White) {
                    other++;
                }
            }
        }
        System.out.println("Order " + order + " in " + width + "x" + height
                           + ": " + canvas.getSegmentCount() + " lines, "
                           + ink + " pixels, x " + minX + ".." + maxX
                           + ", y " + minY + ".." + maxY);
        check("  line count is " + expected,
              canvas.getSegmentCount() == expected);
        check("  the outline is closed",
              Math.abs(canvas.getPenX() - startX) < 1e-6
              && Math.abs(canvas.getPenY() - startY) < 1e-6);
        check("  only the chosen color appears", ink > 0 && other == 0);
        check("  centered horizontally",
              Math.abs((minX + maxX) / 2.0 - width / 2.0) <= 1.5);
        check("  inside the canvas",
              minX > 0 && maxX < width - 1 && minY > 0 && maxY < height - 1);
        if (order >= 1) {
            /* From order 1 on the figure is as tall as the circle. */
            check("  centered vertically",
                  Math.abs((minY + maxY) / 2.0 - height / 2.0) <= 1.5);
            check("  height equals the diameter of the circle",
                  Math.abs((maxY - minY) - 2 * radius) <= 2);
        }
        return (ink);
    }

    /* Checks the three corners and one empty point of the order-0 figure. */

    private static void testTriangle()
    {
        FractalCanvas canvas = new FractalCanvas();
        BufferedImage image = paint(canvas, 0, 400, 300, Color.black);
        double radius = 0.9 * 300 / 2.0;
        int left = (int) Math.round(200 - radius * Math.sqrt(3) / 2);
        int right = (int) Math.round(200 + radius * Math.sqrt(3) / 2);
        int base = (int) Math.round(150 + radius / 2);
        int top = (int) Math.round(150 - radius);

        System.out.println("Order 0 triangle: corners (" + left + ", " + base
                           + ") (" + right + ", " + base + ") (200, " + top
                           + ")");
        check("  lower-left corner", (image.getRGB(left, base) & White) == 0);
        check("  lower-right corner",
              (image.getRGB(right, base) & White) == 0);
        check("  top corner", (image.getRGB(200, top) & White) == 0);
        check("  middle of the base", (image.getRGB(200, base) & White) == 0);
        check("  center is empty", (image.getRGB(200, 150) & White) == White);
        check("  nothing below the base (order 0 has no bumps)",
              (image.getRGB(200, base + 10) & White) == White);
        image = paint(canvas, 1, 400, 300, Color.black);
        check("  order 1 has a bump below the base",
              (image.getRGB(200, (int) Math.round(150 + radius)) & White) == 0);
    }

    private static BufferedImage paint(FractalCanvas canvas, int order,
                                       int width, int height, Color color)
    {
        BufferedImage image =
            new BufferedImage(width, height, BufferedImage.TYPE_INT_RGB);
        Graphics g = image.getGraphics();

        g.setColor(Color.white);
        g.fillRect(0, 0, width, height);
        canvas.setSize(width, height);
        canvas.setOrder(order);
        canvas.setColor(color);
        canvas.paint(g);
        g.dispose();
        return (image);
    }

    /* Builds the complete user interface (not shown) and drives it. */

    private static void testApplet()
    {
        FractalApplet applet = new FractalApplet();

        applet.init();
        System.out.println("Applet built: " + applet.getComponentCount()
                           + " top-level components");
        check("  initial color is black",
              applet.getCanvas().getColor().equals(Color.black));
        check("  initial order is " + FractalApplet.InitialOrder,
              applet.getCanvas().getOrder() == FractalApplet.InitialOrder);
        applet.selectColor("Magenta");
        applet.selectOrder("5");
        check("  selecting Magenta",
              applet.getCanvas().getColor().equals(Color.magenta));
        check("  selecting order 5", applet.getCanvas().getOrder() == 5);
    }

    private static void check(String what, boolean ok)
    {
        if (!ok) {
            failures++;
            System.out.println("FAILED " + what);
        } else if (what.startsWith("  ")) {
            System.out.println("  ok" + what.substring(1));
        }
    }
}
