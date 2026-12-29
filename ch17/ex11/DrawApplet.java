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
 * The design follows the DrawApplet class presented in the book:
 * this class holds the interactors and leaves all the painting
 * to a separate DrawCanvas.  The code is written from scratch.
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
 *    listener of its buttons and menus; actionPerformed and
 *    itemStateChanged both pass the interactor concerned to the
 *    method interactorUsed, which is what the body of action
 *    would have been.
 */

import java.awt.BorderLayout;
import java.awt.Button;
import java.awt.Choice;
import java.awt.Color;
import java.awt.Frame;
import java.awt.Panel;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.ItemEvent;
import java.awt.event.ItemListener;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;
import java.util.Hashtable;

public class DrawApplet extends Panel
    implements ActionListener, ItemListener
{
    private static final long serialVersionUID = 1L;

    private Panel controls;             /* Strip holding the interactors */
    private Button resetButton;         /* Button to reset the display   */
    private Button fillButton;          /* Button to fill current shape  */
    private Button deleteButton;        /* Button to delete it           */
    private Hashtable<String, Color> colorTable;  /* Names to colors     */
    private Choice colorChoice;         /* Menu of color choices         */
    private Choice toolChoice;          /* Menu of drawing tools         */
    private DrawCanvas canvas;          /* Surface used for drawing      */

    /*
     * Public method: init
     * -------------------
     * Creates the interactors and the canvas.  The interactors
     * go in a strip along the top; the canvas takes the rest of
     * the window.
     */

    public void init()
    {
        setLayout(new BorderLayout());
        controls = new Panel();
        add(controls, BorderLayout.NORTH);
        initButtons();
        initColorChoice();
        initToolChoice();
        initCanvas();
    }

    /*
     * Public methods: actionPerformed, itemStateChanged
     * -------------------------------------------------
     * Called by the system when the user clicks a button or
     * selects an item in a menu.
     */

    public void actionPerformed(ActionEvent e)
    {
        interactorUsed(e.getSource());
    }

    public void itemStateChanged(ItemEvent e)
    {
        interactorUsed(e.getSource());
    }

    /*
     * Private method: interactorUsed
     * ------------------------------
     * Responds to the use of the interactor given as argument by
     * calling the corresponding method of the canvas.
     */

    private void interactorUsed(Object target)
    {
        if (target == resetButton) {
            canvas.reset();
        } else if (target == fillButton) {
            canvas.fillCurrentShape();
        } else if (target == deleteButton) {
            canvas.deleteCurrentShape();
        } else if (target == colorChoice) {
            canvas.setColor(colorTable.get(colorChoice.getSelectedItem()));
        } else if (target == toolChoice) {
            canvas.setTool(toolChoice.getSelectedItem());
        }
    }

    /*
     * Private methods: initButtons, addButton
     * ---------------------------------------
     * Create the three buttons.
     */

    private void initButtons()
    {
        resetButton = addButton("Reset");
        fillButton = addButton("Fill");
        deleteButton = addButton("Delete");
    }

    private Button addButton(String label)
    {
        Button button = new Button(label);

        button.addActionListener(this);
        controls.add(button);
        return (button);
    }

    /*
     * Private methods: initColorChoice, addColorChoice
     * ------------------------------------------------
     * Create the color menu together with the table that maps
     * each color name to the Color object.
     */

    private void initColorChoice()
    {
        colorTable = new Hashtable<String, Color>();
        colorChoice = new Choice();
        addColorChoice("Black", Color.black);
        addColorChoice("Red", Color.red);
        addColorChoice("Green", Color.green);
        addColorChoice("Blue", Color.blue);
        addColorChoice("Cyan", Color.cyan);
        addColorChoice("Magenta", Color.magenta);
        addColorChoice("Yellow", Color.yellow);
        addColorChoice("White", Color.white);
        colorChoice.addItemListener(this);
        controls.add(colorChoice);
    }

    private void addColorChoice(String name, Color color)
    {
        colorTable.put(name, color);
        colorChoice.add(name);
    }

    /*
     * Private method: initToolChoice
     * ------------------------------
     * Creates the menu of tools, one for each concrete class of
     * shape; the names are those of the classes.
     */

    private void initToolChoice()
    {
        toolChoice = new Choice();
        toolChoice.add("Rect");
        toolChoice.add("Square");
        toolChoice.add("Oval");
        toolChoice.add("Circle");
        toolChoice.add("Line");
        toolChoice.addItemListener(this);
        controls.add(toolChoice);
    }

    /*
     * Private method: initCanvas
     * --------------------------
     * Creates the drawing canvas and brings its color and tool
     * in line with what the menus show.
     */

    private void initCanvas()
    {
        canvas = new DrawCanvas();
        canvas.init();
        canvas.setColor(colorTable.get(colorChoice.getSelectedItem()));
        canvas.setTool(toolChoice.getSelectedItem());
        add(canvas, BorderLayout.CENTER);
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
