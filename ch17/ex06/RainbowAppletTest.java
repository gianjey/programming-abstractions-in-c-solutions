/*
 * File: RainbowAppletTest.java
 * ----------------------------
 * Chapter 17, exercise 6.  Test for RainbowApplet that needs no
 * screen.  It paints the panel on an off-screen image and
 * checks the colors met going down the middle column (sky, the
 * six bands in order, sky again), the corners, and that the
 * picture is symmetric and contains no other color.  (In the
 * row summaries the letters are the initials of the colors.)
 */

import java.awt.Color;
import java.awt.Graphics;
import java.awt.image.BufferedImage;

public class RainbowAppletTest
{
    private static int failures = 0;

    public static void main(String[] args)
    {
        testSize(420, 200);
        testSize(301, 157);
        if (failures == 0) {
            System.out.println("All rainbow tests passed.");
        } else {
            System.out.println(failures + " rainbow test(s) FAILED.");
            System.exit(1);
        }
    }

    private static void testSize(int width, int height)
    {
        RainbowApplet applet = new RainbowApplet();
        BufferedImage image =
            new BufferedImage(width, height, BufferedImage.TYPE_INT_RGB);
        Graphics g = image.getGraphics();
        int cx = width / 2;
        int band = RainbowApplet.bandWidth(height);
        int top = RainbowApplet.centerY(height)
                    - RainbowApplet.outerRadius(height);
        int sky = rgb(RainbowApplet.SkyColor);

        applet.setSize(width, height);
        applet.paint(g);
        g.dispose();
        System.out.println("Window " + width + "x" + height + ": top of the "
                           + "rainbow at y = " + top + ", bands of " + band);

        /* Sequence of colors down the middle column. */
        String sequence = "";
        int previous = -1;
        for (int y = 0; y < height; y++) {
            int c = image.getRGB(cx, y) & 0xFFFFFF;
            if (c != previous) {
                sequence += " " + name(c) + "@" + y;
                previous = c;
            }
        }
        System.out.println("  middle column:" + sequence);

        /* Middle of each band, two pixels inside each edge. */
        check(image, "sky above", cx, top - 3, sky);
        for (int i = 0; i < RainbowApplet.BandColors.length; i++) {
            int c = rgb(RainbowApplet.BandColors[i]);
            check(image, name(c) + " band, upper edge",
                  cx, top + i * band + 2, c);
            check(image, name(c) + " band, lower edge",
                  cx, top + (i + 1) * band - 2, c);
        }
        check(image, "sky under the rainbow", cx, top + 6 * band + 2, sky);
        check(image, "bottom center", cx, height - 1, sky);
        check(image, "top-left corner", 0, 0, sky);
        check(image, "top-right corner", width - 1, 0, sky);

        /*
         * Only the seven colors appear, and the left half mirrors
         * the right half.  The mirror image of a pixel is allowed to
         * be one pixel off, because the rasterized edges of the
         * circles are not exactly symmetric.
         */
        boolean onlyKnown = true, symmetric = true;
        for (int y = 0; y < height; y++) {
            String row = "";
            int last = -1;
            for (int x = 0; x < width; x++) {
                int c = image.getRGB(x, y) & 0xFFFFFF;
                if (name(c).startsWith("#")) onlyKnown = false;
                if (c != last) {
                    row += name(c).charAt(0);
                    last = c;
                }
                boolean found = false;
                for (int m = 2 * cx - 2 - x; m <= 2 * cx - x; m++) {
                    if (m < 0 || m >= width
                        || (image.getRGB(m, y) & 0xFFFFFF) == c) {
                        found = true;
                    }
                }
                if (!found) symmetric = false;
            }
            if (y == height - 1) {
                System.out.println("  bottom row: " + row);
            }
        }
        checkTrue("only the sky and band colors are used", onlyKnown);
        checkTrue("left half mirrors right half", symmetric);
    }

    private static int rgb(Color color)
    {
        return (color.getRGB() & 0xFFFFFF);
    }

    private static String name(int c)
    {
        String[] names = { "red", "orange", "yellow", "green", "blue",
                           "magenta" };

        if (c == rgb(RainbowApplet.SkyColor)) return ("cyan");
        for (int i = 0; i < names.length; i++) {
            if (c == rgb(RainbowApplet.BandColors[i])) return (names[i]);
        }
        return ("#" + Integer.toHexString(c));
    }

    private static void check(BufferedImage image, String what,
                              int x, int y, int expected)
    {
        int actual = image.getRGB(x, y) & 0xFFFFFF;

        if (actual != expected) {
            failures++;
            System.out.println("  FAILED " + what + " at (" + x + ", " + y
                               + "): " + name(actual) + ", expected "
                               + name(expected));
        } else {
            System.out.println("  ok " + what);
        }
    }

    private static void checkTrue(String what, boolean ok)
    {
        System.out.println("  " + (ok ? "ok " : "FAILED ") + what);
        if (!ok) failures++;
    }
}
