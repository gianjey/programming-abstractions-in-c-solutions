/*
 * File: MazeApplet.java
 * ---------------------
 * Chapter 17, exercise 14.  This program demonstrates the
 * construction of a random maze in which every pair of rooms is
 * connected by exactly one path.  It displays a grid of rooms
 * separated by gray walls; each click on a wall executes one
 * step of the algorithm on that wall, removing it or making it
 * solid, and the rooms are repainted in their new colors.  The
 * algorithm itself is in Maze.java and the display, together
 * with the handling of the mouse, in MazeCanvas.java.
 *
 * Besides what the exercise asks for, three buttons make the
 * program more convenient: "Random wall" executes a step on a
 * gray wall picked at random, "Finish" runs the algorithm to
 * the end, and "New maze" starts over.
 *
 * The maze has 5 rows and 5 columns, as in the book; other
 * dimensions can be given on the command line:
 *
 *    java MazeApplet rows columns
 *
 * Differences from the Java of the book, which no longer works
 * on current systems: applets cannot be run any more, so the
 * class extends Panel (the superclass of Applet), keeps the init
 * method that an applet would have, and has a main method that
 * shows the panel in a Frame; and the action method has been
 * replaced in the Java library by listeners, so this class
 * registers itself as the ActionListener of its buttons.
 */

import java.awt.BorderLayout;
import java.awt.Button;
import java.awt.Frame;
import java.awt.Panel;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;

public class MazeApplet extends Panel implements ActionListener
{
    private static final long serialVersionUID = 1L;

    private int rows, cols;             /* Dimensions of the maze     */
    private Button randomButton;        /* One step on a random wall  */
    private Button finishButton;        /* Runs to completion         */
    private Button resetButton;         /* Starts a new maze          */
    private MazeCanvas canvas;          /* Displays the maze          */

    /*
     * Constructors: MazeApplet
     * Usage: applet = new MazeApplet();
     *        applet = new MazeApplet(rows, cols);
     * ---------------------------------------
     * Create the program for a maze of 5 by 5 rooms or of the
     * given size.
     */

    public MazeApplet()
    {
        this(5, 5);
    }

    public MazeApplet(int rows, int cols)
    {
        this.rows = rows;
        this.cols = cols;
    }

    /*
     * Public method: init
     * -------------------
     * Creates the buttons, in a strip along the top, and the
     * canvas, which takes the rest of the window.
     */

    public void init()
    {
        Panel controls = new Panel();

        setLayout(new BorderLayout());
        randomButton = addButton(controls, "Random wall");
        finishButton = addButton(controls, "Finish");
        resetButton = addButton(controls, "New maze");
        add(controls, BorderLayout.NORTH);
        canvas = new MazeCanvas(rows, cols);
        canvas.init();
        add(canvas, BorderLayout.CENTER);
    }

    private Button addButton(Panel controls, String label)
    {
        Button button = new Button(label);

        button.addActionListener(this);
        controls.add(button);
        return (button);
    }

    /*
     * Public method: actionPerformed
     * ------------------------------
     * Called by the system when one of the buttons is clicked.
     */

    public void actionPerformed(ActionEvent e)
    {
        if (e.getSource() == randomButton) {
            canvas.stepRandomWall();
        } else if (e.getSource() == finishButton) {
            canvas.finish();
        } else if (e.getSource() == resetButton) {
            canvas.reset();
        }
    }

    /*
     * Method: getCanvas
     * -----------------
     * Gives the test program access to the canvas.
     */

    MazeCanvas getCanvas()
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
        Frame frame = new Frame("Maze Applet");
        MazeApplet applet;

        if (args.length == 2) {
            applet = new MazeApplet(Integer.parseInt(args[0]),
                                    Integer.parseInt(args[1]));
        } else {
            applet = new MazeApplet();
        }
        frame.addWindowListener(new WindowAdapter() {
            public void windowClosing(WindowEvent e)
            {
                System.exit(0);
            }
        });
        applet.init();
        frame.add(applet);
        frame.setSize(420, 500);
        frame.setVisible(true);
    }
}
