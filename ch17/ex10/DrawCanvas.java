/*
 * File: DrawCanvas.java
 * ---------------------
 * Chapter 17, exercise 10.  A DrawCanvas is the drawing surface
 * of the drawing program.  It keeps the list of the shapes on
 * the screen, draws them in its paint method and turns mouse
 * gestures into new shapes: pressing the button at one corner
 * of a figure and releasing it at the opposite corner creates
 * a shape made with the current tool in the current color.
 *
 * The class has the role and the public methods of the
 * DrawCanvas of the book (paint, mouseDown, mouseUp, reset,
 * setColor and setTool) and, like it, keeps the shapes in a
 * vector called shapes, because the exercise is stated in
 * terms of that vector.  The implementation is this
 * repository's own.  In particular the tools are not told
 * apart by comparing names one after the other: a table maps
 * the name of each tool to the constructor of its class, so
 * that adding a kind of shape takes one more entry in the
 * table.  Exercise 10 adds the following:
 *
 *  - the Line tool;
 *  - selection: a click, that is, a release at the very point
 *    of the press, selects the topmost shape that contains the
 *    point and makes it the current shape;
 *  - fillCurrentShape and deleteCurrentShape, for the Fill and
 *    Delete buttons.
 *
 * The current shape is by definition the last element of the
 * shapes vector, which is also the one drawn last and therefore
 * on top of the others.
 *
 * In the Java of the book a component was told about the mouse
 * by calling its mouseDown and mouseUp methods, which took an
 * Event argument.  That mechanism has since been replaced by
 * listeners: here the canvas is its own MouseListener, and
 * mousePressed and mouseReleased pass the coordinates on to
 * mouseDown and mouseUp, which do what the old methods did.
 */

import java.awt.Canvas;
import java.awt.Color;
import java.awt.Graphics;
import java.awt.Point;
import java.awt.event.MouseEvent;
import java.awt.event.MouseListener;
import java.util.Hashtable;
import java.util.Vector;

public class DrawCanvas extends Canvas implements MouseListener
{
    private static final long serialVersionUID = 1L;

    /*
     * Interface: ShapeMaker
     * ---------------------
     * What a tool is to the canvas: something that makes a shape
     * out of the two points of a mouse gesture.  The constructor
     * of every concrete Shape class fits this description.
     */

    private interface ShapeMaker
    {
        Shape make(int x0, int y0, int x1, int y1);
    }

    /*
     * Constant table: Tools
     * ---------------------
     * Maps the name of each tool, as it appears in the menu of
     * the program, to the constructor of the class of that name.
     */

    private static final Hashtable<String, ShapeMaker> Tools =
        new Hashtable<String, ShapeMaker>();

    static {
        Tools.put("Rect", Rect::new);
        Tools.put("Square", Square::new);
        Tools.put("Oval", Oval::new);
        Tools.put("Circle", Circle::new);
        Tools.put("Line", Line::new);
    }

    private final Point pressedAt;  /* Where the button last went down  */
    private Color drawingColor;     /* Color given to new shapes        */
    private String toolName;        /* Key of the selected tool         */
    private Vector<Shape> shapes;   /* Shapes on the screen, bottom up  */

    /*
     * Public constructor: DrawCanvas
     * ------------------------------
     * Creates a canvas with no shapes.  The color and the tool
     * have defaults, which the enclosing program replaces with
     * the initial selections of its menus.
     */

    public DrawCanvas()
    {
        pressedAt = new Point(0, 0);
        drawingColor = Color.black;
        toolName = "Rect";
        shapes = new Vector<Shape>();
    }

    /*
     * Public method: init
     * -------------------
     * Completes the setup of a new canvas: white background, and
     * the canvas itself as the receiver of its mouse events.
     * It must be called once, after the constructor.
     */

    public void init()
    {
        setBackground(Color.white);
        addMouseListener(this);
    }

    /*
     * Public method: paint
     * --------------------
     * Draws all the shapes, from the first to the last, so that
     * the most recent ones (and the current one, which is last)
     * appear on top.
     */

    public void paint(Graphics g)
    {
        for (Shape shape : shapes) {
            shape.draw(g);
        }
    }

    /*
     * Public methods: mouseDown, mouseUp
     * Usage: canvas.mouseDown(x, y);
     *        canvas.mouseUp(x, y);
     * ----------------------------------
     * The mouseDown method records where the button was pressed.
     * The mouseUp method then distinguishes two cases.  If the
     * button comes up where it went down, the gesture is a
     * click, which selects the shape under the mouse.  If the
     * mouse has moved, the two points are opposite corners of a
     * new shape, which is added at the end of the vector and so
     * becomes the current shape.
     */

    public void mouseDown(int x, int y)
    {
        pressedAt.setLocation(x, y);
    }

    public void mouseUp(int x, int y)
    {
        if (isPressPoint(x, y)) {
            selectShape(x, y);
        } else {
            shapes.addElement(shapeStretchedTo(x, y));
        }
        repaint();
    }

    /*
     * Public methods: reset, setColor, setTool
     * Usage: canvas.reset();
     *        canvas.setColor(color);
     *        canvas.setTool(toolName);
     * ----------------------------------------
     * The reset method removes every shape and so clears the
     * display.  The other two set the color and the tool used
     * for the shapes drawn from now on; the color is also the
     * one used by fillCurrentShape.
     */

    public void reset()
    {
        shapes.clear();
        repaint();
    }

    public void setColor(Color color)
    {
        drawingColor = color;
    }

    public void setTool(String tool)
    {
        toolName = tool;
    }

    /*
     * Public methods: fillCurrentShape, deleteCurrentShape
     * Usage: canvas.fillCurrentShape();
     *        canvas.deleteCurrentShape();
     * ----------------------------------------------------
     * These methods implement the Fill and Delete buttons.  They
     * act on the current shape, the last one in the vector: the
     * first fills it with the current color and the second
     * removes it, after which the shape that was just below it
     * becomes the current one.  Neither does anything if there
     * are no shapes.
     */

    public void fillCurrentShape()
    {
        if (!shapes.isEmpty()) {
            shapes.lastElement().fill(drawingColor);
            repaint();
        }
    }

    public void deleteCurrentShape()
    {
        if (!shapes.isEmpty()) {
            shapes.removeElementAt(shapes.size() - 1);
            repaint();
        }
    }

    /*
     * Methods: getShapeCount, getShape
     * --------------------------------
     * Give the test program access to the vector of shapes.
     */

    int getShapeCount()
    {
        return (shapes.size());
    }

    Shape getShape(int index)
    {
        return (shapes.elementAt(index));
    }

    /*
     * Private method: isPressPoint
     * Usage: if (isPressPoint(x, y)) . . .
     * ------------------------------------
     * Tells whether (x, y) is the point where the button went
     * down, which means that the mouse has not moved since.
     */

    private boolean isPressPoint(int x, int y)
    {
        return (pressedAt.x == x && pressedAt.y == y);
    }

    /*
     * Private method: selectShape
     * Usage: selectShape(x, y);
     * -------------------------
     * Looks for a shape that contains the point (x, y), going
     * through the vector from the back, so that when shapes
     * overlap the one on top -- the one the user sees at that
     * point -- is found first.  The shape found is moved to the
     * end of the vector, which makes it the current shape and
     * brings it to the top.  A click on the empty background
     * changes nothing.
     */

    private void selectShape(int x, int y)
    {
        int index = shapes.size() - 1;

        while (index >= 0 && !shapes.elementAt(index).inside(x, y)) {
            index--;
        }
        if (index >= 0) {
            shapes.addElement(shapes.remove(index));
        }
    }

    /*
     * Private method: shapeStretchedTo
     * Usage: shape = shapeStretchedTo(x, y);
     * --------------------------------------
     * Creates the shape that the gesture in progress describes
     * when the mouse is at (x, y): it is of the kind named by
     * the current tool, in the current color, and goes from the
     * point where the button went down to (x, y).
     */

    private Shape shapeStretchedTo(int x, int y)
    {
        ShapeMaker tool = Tools.get(toolName);
        Shape shape;

        if (tool == null) {
            throw new IllegalStateException("Unknown tool " + toolName);
        }
        shape = tool.make(pressedAt.x, pressedAt.y, x, y);
        shape.setColor(drawingColor);
        return (shape);
    }

    /*
     * MouseListener methods
     * ---------------------
     * Only presses and releases matter here.
     */

    public void mousePressed(MouseEvent e)
    {
        mouseDown(e.getX(), e.getY());
    }

    public void mouseReleased(MouseEvent e)
    {
        mouseUp(e.getX(), e.getY());
    }

    public void mouseClicked(MouseEvent e) {}
    public void mouseEntered(MouseEvent e) {}
    public void mouseExited(MouseEvent e) {}
}
