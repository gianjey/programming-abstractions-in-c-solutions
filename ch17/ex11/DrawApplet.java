/*
 * File: DrawApplet.java
 * ---------------------
 * Chapter 17, exercise 11.  This program lets the user draw
 * shapes with the mouse.  It is the drawing program of exercise
 * 10 (the applet of the book extended with straight lines, a
 * Fill button, selection of a shape by clicking inside it, and
 * a Delete button) with one more improvement: while a shape is
 * being drawn, its outline follows the mouse.  That feature is
 * implemented entirely in DrawCanvas.java; this file is the
 * same as in exercise 10.
 *
 * How to use it: choose a color and a tool from the menus, then
 * drag the mouse from one corner of the figure to the opposite
 * one; the outline of the figure is displayed as the mouse
 * moves.  The shape just drawn is the current shape.  Click (press
 * and release without moving) inside a shape to make that one
 * the current shape; it comes to the top.  Fill and Delete act
 * on the current shape; Reset removes everything.
 *
 * As in the book, the class holds the interactors (the same
 * Reset button and the same two menus, with the same entries,
 * plus what the exercise adds) and leaves all the painting to
 * a separate DrawCanvas.  The implementation is this
 * repository's own and is driven by data: the colors and the
 * tools are listed in the constant arrays ColorNames, Colors
 * and ToolNames, from which the menus are built, and every
 * interactor is given, when it is created, the piece of code
 * that it runs.
 *
 * Differences from the Java of the book, which no longer works
 * on current systems:
 *
 *  - Applets cannot be run any more.  The class extends Panel
 *    (the superclass of Applet), keeps the init method that an
 *    applet would have, and has a main method that shows the
 *    panel in a Frame.
 *
 *  - The action method, through which a 1997 applet was told
 *    about all its interactors, has been replaced in the Java
 *    library by listeners.  Here each button and each menu has
 *    a listener of its own, which calls one method of the
 *    canvas or of this class, so there is no method that has to
 *    find out which interactor was used.
 */

import java.awt.BorderLayout;
import java.awt.Button;
import java.awt.Choice;
import java.awt.Color;
import java.awt.Frame;
import java.awt.Panel;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;

public class DrawApplet extends Panel
{
    private static final long serialVersionUID = 1L;

    /*
     * Constants: ColorNames, Colors, ToolNames
     * ----------------------------------------
     * The entries of the two menus, in the order in which they
     * are shown; the first of each is the initial selection.
     * Colors[i] is the color called ColorNames[i].  The name of
     * a tool is the name of the class of shape that it draws,
     * and is passed as it is to the canvas.
     */

    private static final String[] ColorNames = {
        "Black", "Red", "Green", "Blue",
        "Cyan", "Magenta", "Yellow", "White"
    };

    private static final Color[] Colors = {
        Color.black, Color.red, Color.green, Color.blue,
        Color.cyan, Color.magenta, Color.yellow, Color.white
    };

    private static final String[] ToolNames = {
        "Rect", "Square", "Oval", "Circle", "Line"
    };

    private DrawCanvas canvas;      /* Surface used for drawing      */
    private Choice colorMenu;       /* Shows the names of the colors */
    private Choice toolMenu;        /* Shows the names of the tools  */

    /*
     * Public method: init
     * -------------------
     * Creates the canvas and the interactors.  The interactors
     * go in a strip along the top; the canvas takes the rest of
     * the window.  At the end the canvas is told the color and
     * the tool that the menus show.
     */

    public void init()
    {
        canvas = new DrawCanvas();
        canvas.init();
        setLayout(new BorderLayout());
        add(makeControlStrip(), BorderLayout.NORTH);
        add(canvas, BorderLayout.CENTER);
        colorPicked();
        toolPicked();
    }

    /*
     * Private method: makeControlStrip
     * --------------------------------
     * Returns a panel that holds, from left to right, the three
     * buttons, the menu of colors and the menu of tools.  The
     * canvas must already exist, because the interactors refer
     * to it.
     */

    private Panel makeControlStrip()
    {
        Panel strip = new Panel();

        strip.add(makeButton("Reset", canvas::reset));
        strip.add(makeButton("Fill", canvas::fillCurrentShape));
        strip.add(makeButton("Delete", canvas::deleteCurrentShape));
        colorMenu = makeMenu(ColorNames, this::colorPicked);
        strip.add(colorMenu);
        toolMenu = makeMenu(ToolNames, this::toolPicked);
        strip.add(toolMenu);
        return (strip);
    }

    /*
     * Private methods: makeButton, makeMenu
     * Usage: button = makeButton(label, response);
     *        menu = makeMenu(entries, response);
     * -------------------------------------------
     * Create a button with the given label, or a menu with the
     * given entries.  The response is run every time the user
     * clicks the button, or selects an entry of the menu.
     */

    private Button makeButton(String label, Runnable response)
    {
        Button button = new Button(label);

        button.addActionListener(event -> response.run());
        return (button);
    }

    private Choice makeMenu(String[] entries, Runnable response)
    {
        Choice menu = new Choice();

        for (String entry : entries) {
            menu.add(entry);
        }
        menu.addItemListener(event -> response.run());
        return (menu);
    }

    /*
     * Private methods: colorPicked, toolPicked
     * ----------------------------------------
     * Pass on to the canvas the selection shown by the menu of
     * colors and by the menu of tools.
     */

    private void colorPicked()
    {
        canvas.setColor(Colors[colorMenu.getSelectedIndex()]);
    }

    private void toolPicked()
    {
        canvas.setTool(toolMenu.getSelectedItem());
    }

    /*
     * Method: getCanvas
     * -----------------
     * Gives the test program access to the canvas.
     */

    DrawCanvas getCanvas()
    {
        return (canvas);
    }

    /*
     * Main program
     * ------------
     * Takes the place of the Web page and of the browser: it
     * creates the panel, calls init as a browser would for an
     * applet, and shows the panel in a window.
     */

    public static void main(String[] args)
    {
        Frame frame = new Frame("Draw Applet");
        DrawApplet applet = new DrawApplet();

        frame.addWindowListener(new WindowAdapter() {
            public void windowClosing(WindowEvent e)
            {
                System.exit(0);
            }
        });
        applet.init();
        frame.add(applet);
        frame.setSize(520, 400);
        frame.setVisible(true);
    }
}
