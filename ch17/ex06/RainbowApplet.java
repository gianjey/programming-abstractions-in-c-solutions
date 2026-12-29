/*
 * File: RainbowApplet.java
 * ------------------------
 * Chapter 17, exercise 6.  This program draws a rainbow against
 * a cyan sky using only setColor and fillOval (plus fillRect
 * for the sky).  The bands are red, orange, yellow, green, blue
 * and magenta from the outside in.
 *
 * Each band is drawn as a solid circle whose center lies below
 * the bottom of the window; the Graphics class clips away the
 * part that falls outside.  The circles are drawn from the
 * largest to the smallest, so that each one covers the middle
 * of the previous one and leaves only a band visible.  A last
 * circle in the sky color clears the area under the rainbow.
 *
 * The book asks for an applet.  Applets no longer run in current
 * Java systems, so the class extends Panel (the superclass of
 * Applet) and has a main method that shows it in a Frame.  The
 * paint method is exactly what the applet's would be.
 */

import java.awt.Color;
import java.awt.Frame;
import java.awt.Graphics;
import java.awt.Panel;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;

public class RainbowApplet extends Panel
{
    private static final long serialVersionUID = 1L;

    /* Colors of the bands, from the outermost to the innermost. */

    static final Color[] BandColors = {
        Color.red, Color.orange, Color.yellow,
        Color.green, Color.blue, Color.magenta
    };

    static final Color SkyColor = Color.cyan;

    /*
     * Public method: paint
     * --------------------
     * All the dimensions are derived from the height h of the
     * window, so the picture scales with it: the common center
     * of the circles is one window height below the bottom
     * edge, the top of the rainbow is a quarter of the way down
     * the window and each band is a tenth of the height thick.
     */

    public void paint(Graphics g)
    {
        int width = getSize().width;
        int height = getSize().height;
        int cx = width / 2;
        int cy = centerY(height);
        int radius = outerRadius(height);

        g.setColor(SkyColor);
        g.fillRect(0, 0, width, height);
        for (int i = 0; i < BandColors.length; i++) {
            g.setColor(BandColors[i]);
            fillCircle(g, cx, cy, radius);
            radius -= bandWidth(height);
        }
        g.setColor(SkyColor);
        fillCircle(g, cx, cy, radius);
    }

    /*
     * Methods: centerY, outerRadius, bandWidth
     * ----------------------------------------
     * Return the y coordinate of the center of the circles, the
     * radius of the outermost (red) circle and the thickness of
     * one band for a window of the given height.
     */

    static int centerY(int height)
    {
        return (2 * height);
    }

    static int outerRadius(int height)
    {
        return (centerY(height) - height / 4);
    }

    static int bandWidth(int height)
    {
        return (height / 10);
    }

    /*
     * Private method: fillCircle
     * --------------------------
     * Fills the circle with center (cx, cy) and radius r.  The
     * fillOval method wants the upper-left corner and the size
     * of the box that encloses the oval.
     */

    private void fillCircle(Graphics g, int cx, int cy, int r)
    {
        g.fillOval(cx - r, cy - r, 2 * r, 2 * r);
    }

    /*
     * Main program
     * ------------
     * Takes the place of the Web page: it puts the panel in a
     * window of the size an HTML applet tag would specify.
     */

    public static void main(String[] args)
    {
        Frame frame = new Frame("Rainbow Applet");

        frame.addWindowListener(new WindowAdapter() {
            public void windowClosing(WindowEvent e)
            {
                System.exit(0);
            }
        });
        frame.add(new RainbowApplet());
        frame.setSize(420, 240);
        frame.setVisible(true);
    }
}
