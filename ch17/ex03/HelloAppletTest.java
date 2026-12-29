/*
 * File: HelloAppletTest.java
 * --------------------------
 * Chapter 17, exercise 3.  Test for drawCenteredString that
 * needs no screen.  It paints the HelloApplet panel on an
 * off-screen image for several window sizes, finds the box
 * that encloses the pixels of the message and checks that the
 * box is centered on the middle of the image.
 */

import java.awt.Color;
import java.awt.FontMetrics;
import java.awt.Graphics;
import java.awt.image.BufferedImage;

public class HelloAppletTest
{
    private static int failures = 0;

    public static void main(String[] args)
    {
        testSize(300, 150);
        testSize(301, 151);
        testSize(640, 480);
        testSize(120, 40);
        testPoint(200, 60);
        if (failures == 0) {
            System.out.println("All centering tests passed.");
        } else {
            System.out.println(failures + " centering test(s) FAILED.");
            System.exit(1);
        }
    }

    /* Paints the whole panel at the given size and checks the result. */

    private static void testSize(int width, int height)
    {
        HelloApplet applet = new HelloApplet();
        BufferedImage image = newImage(width, height);
        Graphics g = image.getGraphics();

        applet.setSize(width, height);
        g.setColor(Color.black);
        applet.paint(g);
        checkCentered(image, g, "Hello, world!", width / 2, height / 2);
        g.dispose();
    }

    /* Calls drawCenteredString directly with a point that is not the middle. */

    private static void testPoint(int x, int y)
    {
        BufferedImage image = newImage(500, 300);
        Graphics g = image.getGraphics();

        g.setColor(Color.black);
        new HelloApplet().drawCenteredString(g, "Centered", x, y);
        checkCentered(image, g, "Centered", x, y);
        g.dispose();
    }

    private static BufferedImage newImage(int width, int height)
    {
        BufferedImage image =
            new BufferedImage(width, height, BufferedImage.TYPE_INT_RGB);
        Graphics g = image.getGraphics();

        g.setColor(Color.white);
        g.fillRect(0, 0, width, height);
        g.dispose();
        return (image);
    }

    /*
     * Finds the bounding box of the non-white pixels and compares
     * its position with the point (x, y).  Horizontally the ink
     * must be centered on x within 2 pixels (side bearings and
     * integer division).  Vertically the method centers the
     * ascent, so the ink must lie in the band from y - ascent/2
     * (top of the tallest letters) to y + ascent/2 + descent.
     */

    private static void checkCentered(BufferedImage image, Graphics g,
                                      String s, int x, int y)
    {
        int minX = Integer.MAX_VALUE, maxX = -1;
        int minY = Integer.MAX_VALUE, maxY = -1;
        FontMetrics fm = g.getFontMetrics(g.getFont());

        for (int py = 0; py < image.getHeight(); py++) {
            for (int px = 0; px < image.getWidth(); px++) {
                if ((image.getRGB(px, py) & 0xFFFFFF) != 0xFFFFFF) {
                    minX = Math.min(minX, px);
                    maxX = Math.max(maxX, px);
                    minY = Math.min(minY, py);
                    maxY = Math.max(maxY, py);
                }
            }
        }
        System.out.println(image.getWidth() + "x" + image.getHeight()
                           + " \"" + s + "\" at (" + x + ", " + y
                           + "): ink x " + minX + ".." + maxX
                           + ", y " + minY + ".." + maxY
                           + "; string width " + fm.stringWidth(s)
                           + ", ascent " + fm.getAscent());
        if (maxX < 0) {
            fail("nothing was drawn");
            return;
        }
        double centerX = (minX + maxX + 1) / 2.0;
        if (Math.abs(centerX - x) > 2) {
            fail("horizontal center is " + centerX + ", expected " + x);
        }
        int top = y + fm.getAscent() / 2 - fm.getAscent();
        int bottom = y + fm.getAscent() / 2 + fm.getDescent();
        if (minY < top - 1 || maxY > bottom) {
            fail("ink outside the band " + top + ".." + bottom);
        }
        if (minY > y || maxY < y) {
            fail("the line y = " + y + " does not cross the text");
        }
    }

    private static void fail(String message)
    {
        failures++;
        System.out.println("FAILED: " + message);
    }
}
