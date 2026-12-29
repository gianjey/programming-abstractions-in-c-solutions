/*
 * File: HouseApplet.java
 * ----------------------
 * Chapter 17, exercise 5.  This program draws the outline of a
 * simple house: a rectangular front with a triangular roof, two
 * gray windows, a green door and a black doorknob.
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

public class HouseApplet extends Panel
{
    private static final long serialVersionUID = 1L;

    /*
     * Constants
     * ---------
     * Dimensions of the parts of the house, in pixels.  The
     * house is centered in the window; everything else is
     * positioned relative to the front wall.
     */

    static final int HouseWidth = 140;      /* Width of the front wall   */
    static final int HouseHeight = 96;      /* Height of the front wall  */
    static final int RoofHeight = 48;       /* Wall top to roof peak     */
    static final int WindowSize = 24;       /* Side of a square window   */
    static final int WindowInset = 18;      /* Wall edge to window       */
    static final int WindowDrop = 18;       /* Wall top to window top    */
    static final int DoorWidth = 32;
    static final int DoorHeight = 48;
    static final int KnobSize = 6;          /* Diameter of the doorknob  */
    static final int KnobInset = 4;         /* Door edge to doorknob     */

    /*
     * Public method: paint
     * --------------------
     * Computes the upper-left corner of the front wall so that
     * the whole house (wall plus roof) is centered and then
     * draws the parts one at a time.
     */

    public void paint(Graphics g)
    {
        int x = houseX(getSize().width);
        int y = houseY(getSize().height);

        drawFront(g, x, y);
        drawRoof(g, x, y);
        drawWindow(g, x + WindowInset, y + WindowDrop);
        drawWindow(g, x + HouseWidth - WindowInset - WindowSize,
                   y + WindowDrop);
        drawDoor(g, x + (HouseWidth - DoorWidth) / 2,
                 y + HouseHeight - DoorHeight);
    }

    /*
     * Methods: houseX, houseY
     * -----------------------
     * Return the coordinates of the upper-left corner of the
     * front wall in a window of the given width or height.
     */

    static int houseX(int windowWidth)
    {
        return ((windowWidth - HouseWidth) / 2);
    }

    static int houseY(int windowHeight)
    {
        return ((windowHeight - HouseHeight - RoofHeight) / 2 + RoofHeight);
    }

    /* Draws the outline of the front wall, whose corner is (x, y). */

    private void drawFront(Graphics g, int x, int y)
    {
        g.setColor(Color.black);
        g.drawRect(x, y, HouseWidth, HouseHeight);
    }

    /* Draws the two sloping sides of the roof above the wall at (x, y). */

    private void drawRoof(Graphics g, int x, int y)
    {
        int peakX = x + HouseWidth / 2;
        int peakY = y - RoofHeight;

        g.setColor(Color.black);
        g.drawLine(x, y, peakX, peakY);
        g.drawLine(peakX, peakY, x + HouseWidth, y);
    }

    /* Draws a solid gray window whose upper-left corner is (x, y). */

    private void drawWindow(Graphics g, int x, int y)
    {
        g.setColor(Color.gray);
        g.fillRect(x, y, WindowSize, WindowSize);
    }

    /*
     * Draws the green door whose upper-left corner is (x, y) and,
     * on top of it, the doorknob: a solid black circle halfway
     * up the door near its right edge.
     */

    private void drawDoor(Graphics g, int x, int y)
    {
        g.setColor(Color.green);
        g.fillRect(x, y, DoorWidth, DoorHeight);
        g.setColor(Color.black);
        g.fillOval(x + DoorWidth - KnobInset - KnobSize,
                   y + (DoorHeight - KnobSize) / 2, KnobSize, KnobSize);
    }

    /*
     * Main program
     * ------------
     * Takes the place of the Web page: it puts the panel in a
     * window of the size an HTML applet tag would specify.
     */

    public static void main(String[] args)
    {
        Frame frame = new Frame("House Applet");

        frame.addWindowListener(new WindowAdapter() {
            public void windowClosing(WindowEvent e)
            {
                System.exit(0);
            }
        });
        frame.add(new HouseApplet());
        frame.setSize(400, 260);
        frame.setVisible(true);
    }
}
