/*
 * File: HelloApplet.java
 * ----------------------
 * Chapter 17, exercise 3.  This program displays the message
 * "Hello, world!" centered in its window, using a general
 * method drawCenteredString built on the FontMetrics class.
 *
 * The book writes this program as an applet.  Applets no longer
 * run in current Java systems, so the class extends Panel (the
 * superclass of Applet) and has a main method that shows it in
 * a Frame.  The paint method is what the applet's would be.
 */

import java.awt.Color;
import java.awt.FontMetrics;
import java.awt.Frame;
import java.awt.Graphics;
import java.awt.Panel;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;

public class HelloApplet extends Panel
{
    private static final long serialVersionUID = 1L;

    private static final String Message = "Hello, world!";

    /*
     * Public method: paint
     * --------------------
     * Draws the message so that it is centered on the middle
     * point of the window, whatever the size of the window is.
     */

    public void paint(Graphics g)
    {
        drawCenteredString(g, Message,
                           getSize().width / 2, getSize().height / 2);
    }

    /*
     * Method: drawCenteredString
     * Usage: drawCenteredString(g, s, x, y);
     * --------------------------------------
     * Draws the string s in the graphics context g so that it is
     * centered horizontally and vertically at the point (x, y).
     * The drawString method wants the left end of the baseline,
     * which lies half the string width to the left of x and half
     * the ascent (the height above the baseline) below y.
     */

    void drawCenteredString(Graphics g, String s, int x, int y)
    {
        FontMetrics fm = g.getFontMetrics(g.getFont());

        g.drawString(s, x - fm.stringWidth(s) / 2, y + fm.getAscent() / 2);
    }

    /*
     * Main program
     * ------------
     * Takes the place of the Web page: it puts the panel in a
     * window of the size an HTML applet tag would specify.
     */

    public static void main(String[] args)
    {
        Frame frame = new Frame("Hello Applet");

        frame.addWindowListener(new WindowAdapter() {
            public void windowClosing(WindowEvent e)
            {
                System.exit(0);
            }
        });
        HelloApplet applet = new HelloApplet();
        applet.setBackground(Color.white);
        frame.add(applet);
        frame.setSize(300, 150);
        frame.setVisible(true);
    }
}
