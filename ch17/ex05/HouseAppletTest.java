/*
 * File: HouseAppletTest.java
 * --------------------------
 * Chapter 17, exercise 5.  Test for HouseApplet that needs no
 * screen.  It paints the panel on an off-screen image and looks
 * at the color of individual pixels: on the outline, inside the
 * windows, the door and the doorknob, and in places that must
 * stay empty.
 */

import java.awt.Color;
import java.awt.Graphics;
import java.awt.image.BufferedImage;

public class HouseAppletTest
{
    private static final int White = 0xFFFFFF;
    private static int failures = 0;
    private static BufferedImage image;

    public static void main(String[] args)
    {
        testSize(400, 260);
        testSize(333, 201);
        if (failures == 0) {
            System.out.println("All house tests passed.");
        } else {
            System.out.println(failures + " house test(s) FAILED.");
            System.exit(1);
        }
    }

    private static void testSize(int width, int height)
    {
        HouseApplet applet = new HouseApplet();
        Graphics g;
        int x = HouseApplet.houseX(width);
        int y = HouseApplet.houseY(height);
        int w = HouseApplet.HouseWidth, h = HouseApplet.HouseHeight;
        int black = Color.black.getRGB() & White;
        int gray = Color.gray.getRGB() & White;
        int green = Color.green.getRGB() & White;

        System.out.println("Window " + width + "x" + height
                           + ", front wall at (" + x + ", " + y + ")");
        image = new BufferedImage(width, height, BufferedImage.TYPE_INT_RGB);
        g = image.getGraphics();
        g.setColor(Color.white);
        g.fillRect(0, 0, width, height);
        applet.setSize(width, height);
        applet.paint(g);
        g.dispose();

        /* The house is centered: equal margins left/right and top/bottom. */
        int[] box = inkBox();
        System.out.println("  ink box x " + box[0] + ".." + box[1]
                           + ", y " + box[2] + ".." + box[3]);
        checkTrue("centered horizontally",
                  Math.abs(box[0] - (width - 1 - box[1])) <= 1);
        checkTrue("centered vertically",
                  Math.abs(box[2] - (height - 1 - box[3])) <= 1);

        /* Outline of the front wall. */
        check("left wall", x, y + h / 2, black);
        check("right wall", x + w, y + h / 2, black);
        check("top of wall", x + w / 4, y, black);
        check("floor", x + 10, y + h, black);

        /* Roof: the peak, and the midpoint of each slope. */
        check("roof peak", x + w / 2, y - HouseApplet.RoofHeight, black);
        check("left slope", x + w / 4, y - HouseApplet.RoofHeight / 2, black);
        check("right slope", x + 3 * w / 4,
              y - HouseApplet.RoofHeight / 2, black);
        check("inside the roof", x + w / 2, y - 10, White);

        /* Windows. */
        int ws = HouseApplet.WindowSize;
        int wx = x + HouseApplet.WindowInset;
        int wy = y + HouseApplet.WindowDrop;
        check("left window center", wx + ws / 2, wy + ws / 2, gray);
        check("left window corner", wx, wy, gray);
        check("left window last pixel", wx + ws - 1, wy + ws - 1, gray);
        check("just outside left window", wx + ws, wy + ws, White);
        check("right window center", x + w - HouseApplet.WindowInset - ws / 2,
              wy + ws / 2, gray);
        check("between the windows", x + w / 2, wy + ws / 2, White);

        /* Door and doorknob. */
        int dx = x + (w - HouseApplet.DoorWidth) / 2;
        int dy = y + h - HouseApplet.DoorHeight;
        int kx = dx + HouseApplet.DoorWidth - HouseApplet.KnobInset
                    - HouseApplet.KnobSize / 2;
        int ky = dy + HouseApplet.DoorHeight / 2;
        check("door upper-left", dx + 2, dy + 2, green);
        check("door lower-left", dx + 2, dy + HouseApplet.DoorHeight - 2,
              green);
        check("doorknob", kx, ky, black);
        check("door beside the knob", kx - HouseApplet.KnobSize, ky, green);
        check("wall beside the door", dx - 5, ky, White);

        /* Outside the house. */
        check("outside, left", x - 5, y + h / 2, White);
        check("outside, above the wall corner", x + 2, y - 20, White);
        check("window corner", 0, 0, White);
    }

    /* Returns { minX, maxX, minY, maxY } of the non-white pixels. */

    private static int[] inkBox()
    {
        int[] box = { Integer.MAX_VALUE, -1, Integer.MAX_VALUE, -1 };

        for (int y = 0; y < image.getHeight(); y++) {
            for (int x = 0; x < image.getWidth(); x++) {
                if ((image.getRGB(x, y) & White) != White) {
                    box[0] = Math.min(box[0], x);
                    box[1] = Math.max(box[1], x);
                    box[2] = Math.min(box[2], y);
                    box[3] = Math.max(box[3], y);
                }
            }
        }
        return (box);
    }

    private static void check(String what, int x, int y, int expected)
    {
        int actual = image.getRGB(x, y) & White;

        if (actual != expected) {
            failures++;
            System.out.println("  FAILED " + what + " at (" + x + ", " + y
                               + "): color " + Integer.toHexString(actual)
                               + ", expected "
                               + Integer.toHexString(expected));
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
