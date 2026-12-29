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
 * The design follows the DrawCanvas class presented in the book
 * (a vector of shapes, the methods paint, mouseDown, mouseUp,
 * reset, setColor and setTool); the code is written from
 * scratch.  Exercise 10 adds the following:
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
import java.awt.event.MouseEvent;
import java.awt.event.MouseListener;
import java.util.Vector;

public class DrawCanvas extends Canvas implements MouseListener
{
    private static final long serialVersionUID = 1L;

    private int xDown, yDown;       /* Point where the mouse went down  */
    private Color currentColor;     /* Currently selected color         */
    private String currentTool;     /* Name of currently selected tool  */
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
        shapes = new Vector<Shape>();
        currentColor = Color.black;
        currentTool = "Rect";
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
        for (int i = 0; i < shapes.size(); i++) {
            shapes.elementAt(i).draw(g);
        }
    }

    /*
     * Public methods: mouseDown, mouseUp
     * Usage: canvas.mouseDown(x, y);
     *        canvas.mouseUp(x, y);
     * ----------------------------------
     * The mouseDown method records where the button was pressed.
     * The mouseUp method then distinguishes two cases.  If the
     * mouse has moved, the two points are opposite corners of a
     * new shape, which is added at the end of the vector and so
     * becomes the current shape.  If the button comes up where
     * it went down, the gesture is a click, which selects the
     * shape under the mouse.
     */

    public void mouseDown(int x, int y)
    {
        xDown = x;
        yDown = y;
    }

    public void mouseUp(int xUp, int yUp)
    {
        if (xDown != xUp || yDown != yUp) {
            shapes.addElement(createShape(xDown, yDown, xUp, yUp));
        } else {
            selectShape(xUp, yUp);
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
        shapes.removeAllElements();
        repaint();
    }

    public void setColor(Color color)
    {
        currentColor = color;
    }

    public void setTool(String tool)
    {
        currentTool = tool;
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
            shapes.lastElement().fill(currentColor);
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
        for (int i = shapes.size() - 1; i >= 0; i--) {
            Shape shape = shapes.elementAt(i);
            if (shape.inside(x, y)) {
                shapes.removeElementAt(i);
                shapes.addElement(shape);
                return;
            }
        }
    }

    /*
     * Private method: createShape
     * Usage: shape = createShape(x0, y0, x1, y1);
     * -------------------------------------------
     * Creates a shape of the kind named by the current tool, in
     * the current color, from the two points of a mouse gesture.
     */

    private Shape createShape(int x0, int y0, int x1, int y1)
    {
        Shape shape;

        if (currentTool.equals("Rect")) {
            shape = new Rect(x0, y0, x1, y1);
        } else if (currentTool.equals("Square")) {
            shape = new Square(x0, y0, x1, y1);
        } else if (currentTool.equals("Oval")) {
            shape = new Oval(x0, y0, x1, y1);
        } else if (currentTool.equals("Circle")) {
            shape = new Circle(x0, y0, x1, y1);
        } else if (currentTool.equals("Line")) {
            shape = new Line(x0, y0, x1, y1);
        } else {
            throw new IllegalStateException("Unknown tool " + currentTool);
        }
        shape.setColor(currentColor);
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
