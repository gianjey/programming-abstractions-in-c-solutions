/*
 * File: DrawCanvas.java
 * ---------------------
 * Chapter 17, exercise 11.  A DrawCanvas is the drawing surface
 * of the drawing program.  This version starts from the one of
 * exercise 10 (lines, selection, filling and deletion; see the
 * comments there and in DrawApplet.java) and adds visual
 * feedback: while the mouse is dragged, the outline of the
 * shape being created follows it.  The shape is installed for
 * good only when the button comes up.
 *
 * The outline is ephemeral -- it is not one of the shapes of
 * the picture -- so it is not drawn by paint but directly by
 * mouseDrag, on a graphics context obtained from getGraphics.
 * It is drawn in exclusive-or mode, in which drawing a figure
 * a second time undoes the first drawing and brings back
 * exactly what was on the screen before.  Moving the outline
 * is therefore a matter of drawing the old one again, which
 * erases it, and then drawing the new one; nothing of the
 * existing picture has to be repainted.
 *
 * The book suggests the call g.setXORMode(g.getColor()).  In
 * current Java that call has no visible effect: setXORMode(c)
 * makes drawing exchange the current color with the color c,
 * so the two must differ.  Here the alternate color is the
 * background of the canvas, which makes the outline appear in
 * the current color wherever the canvas is empty.
 *
 * In the Java of the book a component was told about the mouse
 * by calling its mouseDown, mouseDrag and mouseUp methods, which
 * took an Event argument.  That mechanism has since been
 * replaced by listeners: here the canvas is its own
 * MouseListener and MouseMotionListener, and mousePressed,
 * mouseDragged and mouseReleased pass the coordinates on to
 * mouseDown, mouseDrag and mouseUp, which do what the old
 * methods did.
 */

import java.awt.Canvas;
import java.awt.Color;
import java.awt.Graphics;
import java.awt.Point;
import java.awt.event.MouseEvent;
import java.awt.event.MouseListener;
import java.awt.event.MouseMotionListener;
import java.util.Hashtable;
import java.util.Vector;

public class DrawCanvas extends Canvas
    implements MouseListener, MouseMotionListener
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
    private transient Shape outline;  /* Outline shown during a drag    */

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
        addMouseMotionListener(this);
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
     * Public methods: mouseDown, mouseDrag, mouseUp
     * Usage: canvas.mouseDown(x, y);
     *        canvas.mouseDrag(x, y);
     *        canvas.mouseUp(x, y);
     * ---------------------------------------------
     * The mouseDown method records where the button was pressed.
     *
     * The mouseDrag method is called each time the mouse moves
     * with the button down.  It replaces the outline on the
     * screen, if there is one, with the outline of the shape
     * that would be created if the button came up now.
     *
     * The mouseUp method first removes the outline and then
     * distinguishes two cases.  If the button comes up where it
     * went down, the gesture is a click, which selects the shape
     * under the mouse.  If the mouse has moved, the two points
     * are opposite corners of a new shape, which is added at the
     * end of the vector and so becomes the current shape.
     */

    public void mouseDown(int x, int y)
    {
        pressedAt.setLocation(x, y);
        outline = null;
    }

    public void mouseDrag(int x, int y)
    {
        replaceOutline(isPressPoint(x, y) ? null : shapeStretchedTo(x, y));
    }

    public void mouseUp(int x, int y)
    {
        replaceOutline(null);
        if (isPressPoint(x, y)) {
            selectShape(x, y);
        } else {
            shapes.addElement(shapeStretchedTo(x, y));
        }
        repaint();
    }

    /*
     * Private method: replaceOutline
     * Usage: replaceOutline(shape);
     * -----------------------------
     * Takes the current outline off the screen and puts the
     * given one in its place; either may be null, meaning no
     * outline.  Both operations consist of drawing the shape in
     * exclusive-or mode: drawing the old outline a second time
     * restores what it covered.  If the canvas is not on the
     * screen there is no graphics context and nothing to draw.
     */

    private void replaceOutline(Shape newOutline)
    {
        Graphics g = getDrawingGraphics();

        if (g != null) {
            g.setXORMode(getBackground());
            if (outline != null) outline.draw(g);
            if (newOutline != null) newOutline.draw(g);
            g.setPaintMode();
            g.dispose();
        }
        outline = newOutline;
    }

    /*
     * Protected method: getDrawingGraphics
     * ------------------------------------
     * Returns a new graphics context for drawing on the canvas
     * outside of paint, or null if the canvas is not displayed.
     * It is a separate method so that the test program can make
     * the canvas draw on an off-screen image instead.
     */

    protected Graphics getDrawingGraphics()
    {
        return (getGraphics());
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
     * MouseListener and MouseMotionListener methods
     * ---------------------------------------------
     * Only presses, drags and releases matter here.
     */

    public void mousePressed(MouseEvent e)
    {
        mouseDown(e.getX(), e.getY());
    }

    public void mouseReleased(MouseEvent e)
    {
        mouseUp(e.getX(), e.getY());
    }

    public void mouseDragged(MouseEvent e)
    {
        mouseDrag(e.getX(), e.getY());
    }

    public void mouseMoved(MouseEvent e) {}
    public void mouseClicked(MouseEvent e) {}
    public void mouseEntered(MouseEvent e) {}
    public void mouseExited(MouseEvent e) {}
}
