/*
 * File: FractalApplet.java
 * ------------------------
 * Chapter 17, exercise 9.  This program displays a Koch fractal
 * and lets the user control it with two Choice menus: one sets
 * the color (the same eight colors as the DrawApplet example of
 * the book) and the other sets the order, from 0 to 5.  The
 * fractal itself is drawn by a separate FractalCanvas object,
 * so that painting cannot interfere with the menus.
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
 *    about its interactors, has been replaced in the Java
 *    library by listeners.  This class registers itself as the
 *    ItemListener of the two menus; itemStateChanged then does
 *    what action would have done: it looks at which interactor
 *    the event comes from and reacts.
 */

import java.awt.BorderLayout;
import java.awt.Choice;
import java.awt.Color;
import java.awt.Frame;
import java.awt.Panel;
import java.awt.event.ItemEvent;
import java.awt.event.ItemListener;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;

public class FractalApplet extends Panel implements ItemListener
{
    private static final long serialVersionUID = 1L;

    static final int MaxOrder = 5;      /* Highest order offered     */
    static final int InitialOrder = 2;  /* Order shown at the start  */

    /*
     * Constants: ColorNames, Colors
     * -----------------------------
     * The entries of the color menu, in the order in which they
     * are shown, and the color that each name stands for:
     * Colors[i] is the color called ColorNames[i].
     */

    private static final String[] ColorNames = {
        "Black", "Red", "Green", "Blue",
        "Cyan", "Magenta", "Yellow", "White"
    };

    private static final Color[] Colors = {
        Color.black, Color.red, Color.green, Color.blue,
        Color.cyan, Color.magenta, Color.yellow, Color.white
    };

    private Choice colorChoice;         /* Menu of color choices     */
    private Choice orderChoice;         /* Menu of orders            */
    private FractalCanvas canvas;       /* Where the fractal appears */

    /*
     * Public method: init
     * -------------------
     * Creates the menus and the canvas.  The menus go side by
     * side in a strip along the top; the canvas takes the rest
     * of the window and follows its size.
     */

    public void init()
    {
        Panel controls = new Panel();

        setLayout(new BorderLayout());
        initColorChoice();
        initOrderChoice();
        controls.add(colorChoice);
        controls.add(orderChoice);
        add(controls, BorderLayout.NORTH);
        initCanvas();
        add(canvas, BorderLayout.CENTER);
    }

    /*
     * Public method: itemStateChanged
     * -------------------------------
     * Called when the user selects an item in one of the menus.
     * The source of the event says which menu it was.
     */

    public void itemStateChanged(ItemEvent e)
    {
        if (e.getSource() == colorChoice) {
            selectColor(colorChoice.getSelectedItem());
        } else if (e.getSource() == orderChoice) {
            selectOrder(orderChoice.getSelectedItem());
        }
    }

    /*
     * Methods: selectColor, selectOrder
     * Usage: selectColor(name);
     *        selectOrder(digits);
     * ---------------------------------
     * Apply a menu selection, given as the text of the selected
     * item, to the canvas.  A name that is not in the menu of
     * colors stands for no color (null).
     */

    void selectColor(String name)
    {
        Color color = null;

        for (int i = 0; i < ColorNames.length; i++) {
            if (ColorNames[i].equals(name)) color = Colors[i];
        }
        canvas.setColor(color);
    }

    void selectOrder(String digits)
    {
        canvas.setOrder(Integer.parseInt(digits));
    }

    FractalCanvas getCanvas()
    {
        return (canvas);
    }

    /*
     * Private method: initColorChoice
     * -------------------------------
     * Creates the menu of colors from the array of their names.
     */

    private void initColorChoice()
    {
        colorChoice = new Choice();
        for (String name : ColorNames) {
            colorChoice.add(name);
        }
        colorChoice.addItemListener(this);
    }

    /*
     * Private method: initOrderChoice
     * -------------------------------
     * Creates the menu of orders, 0 to MaxOrder.
     */

    private void initOrderChoice()
    {
        orderChoice = new Choice();
        for (int i = 0; i <= MaxOrder; i++) {
            orderChoice.add(Integer.toString(i));
        }
        orderChoice.select(Integer.toString(InitialOrder));
        orderChoice.addItemListener(this);
    }

    /*
     * Private method: initCanvas
     * --------------------------
     * Creates the canvas and brings it in line with what the
     * menus show.
     */

    private void initCanvas()
    {
        canvas = new FractalCanvas();
        canvas.setBackground(Color.white);
        selectColor(colorChoice.getSelectedItem());
        selectOrder(orderChoice.getSelectedItem());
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
        Frame frame = new Frame("Fractal Applet");
        FractalApplet applet = new FractalApplet();

        frame.addWindowListener(new WindowAdapter() {
            public void windowClosing(WindowEvent e)
            {
                System.exit(0);
            }
        });
        applet.init();
        frame.add(applet);
        frame.setSize(420, 360);
        frame.setVisible(true);
    }
}
