/*
 * File: DrawAppletTest.java
 * -------------------------
 * Chapter 17, exercise 11.  Test for the drawing program that
 * opens no window.
 *
 * Parts 1 to 3 are the tests of exercise 10, which this version
 * must still pass: the Shape classes; creation, selection,
 * filling and deletion of shapes on a DrawCanvas; and, when a
 * graphical environment is available, the complete DrawApplet
 * driven through events.
 *
 * Part 4 tests what exercise 11 adds, the outline that follows
 * the mouse during a drag.  A real canvas draws the outline on
 * the screen; here a subclass of DrawCanvas redirects that
 * drawing to an off-screen image, which stands for the screen.
 * The test checks that after each mouseDrag the image is the
 * picture plus exactly one outline, the latest; that the
 * outline does not damage the shapes it crosses; and that
 * mouseUp removes it, leaving the picture as it was.
 */

import java.awt.Button;
import java.awt.Choice;
import java.awt.Color;
import java.awt.Component;
import java.awt.Container;
import java.awt.Graphics;
import java.awt.GraphicsEnvironment;
import java.awt.Rectangle;
import java.awt.event.ActionEvent;
import java.awt.event.ItemEvent;
import java.awt.event.MouseEvent;
import java.awt.image.BufferedImage;

public class DrawAppletTest
{
    private static final int White = 0xFFFFFF;
    private static final int Size = 320;
    private static int failures = 0;

    public static void main(String[] args)
    {
        testConstructors();
        testInside();
        testLine();
        testCanvas();
        testMouseEvents();
        testRubberBand();
        if (GraphicsEnvironment.isHeadless()) {
            System.out.println("Headless mode: applet construction test "
                               + "skipped.");
        } else {
            testApplet();
        }
        if (failures == 0) {
            System.out.println("All drawing tests passed.");
            System.exit(0);
        } else {
            System.out.println(failures + " drawing test(s) FAILED.");
            System.exit(1);
        }
    }

    /* The enclosing box of each kind of shape, for all drag directions. */

    private static void testConstructors()
    {
        System.out.println("Constructors");
        checkBox("Rect, down-right", new Rect(10, 20, 50, 40), 10, 20, 40, 20);
        checkBox("Rect, up-left", new Rect(50, 40, 10, 20), 10, 20, 40, 20);
        checkBox("Oval, up-right", new Oval(10, 40, 50, 20), 10, 20, 40, 20);
        checkBox("Square, down-right", new Square(10, 10, 50, 30),
                 10, 10, 20, 20);
        checkBox("Square, up-left", new Square(50, 50, 10, 40),
                 40, 40, 10, 10);
        checkBox("Square, up-right", new Square(50, 50, 80, 10),
                 50, 20, 30, 30);
        checkBox("Circle, down-left", new Circle(50, 50, 10, 90),
                 10, 50, 40, 40);
        checkBox("Line, up-right", new Line(10, 40, 50, 20), 10, 20, 40, 20);
        check("new shapes are black outlines",
              new Rect(0, 0, 5, 5).getColor().equals(Color.black)
              && !new Rect(0, 0, 5, 5).isFilled());
    }

    private static void checkBox(String what, Shape s,
                                 int x, int y, int width, int height)
    {
        Rectangle box = s.getBounds();

        check(what + ": box (" + box.x + ", " + box.y + ") " + box.width
              + "x" + box.height, box.x == x && box.y == y
              && box.width == width && box.height == height);
    }

    /*
     * For the shapes with an interior, fills the shape on an
     * image and compares every pixel with the answer of inside.
     * The two must agree everywhere except, possibly, on pixels
     * right at the edge (those with a neighbor on the other
     * side), where the rounding used by the graphics library is
     * its own business.
     */

    private static void testInside()
    {
        System.out.println("inside compared with the painted pixels");
        compareWithPixels("Rect", new Rect(40, 60, 200, 150), true);
        compareWithPixels("Square", new Square(40, 60, 200, 150), true);
        compareWithPixels("Oval", new Oval(40, 60, 250, 150), false);
        compareWithPixels("tall Oval", new Oval(100, 20, 160, 300), false);
        compareWithPixels("Circle", new Circle(40, 60, 250, 150), false);

        Rect r = new Rect(10, 20, 50, 40);
        check("Rect: corners are inside", r.inside(10, 20) && r.inside(50, 40));
        check("Rect: just outside each side",
              !r.inside(9, 30) && !r.inside(51, 30)
              && !r.inside(30, 19) && !r.inside(30, 41));
        Oval o = new Oval(0, 0, 100, 50);
        check("Oval: center and ends of the axes are inside",
              o.inside(50, 25) && o.inside(0, 25) && o.inside(100, 25)
              && o.inside(50, 0) && o.inside(50, 50));
        check("Oval: corners of the box are outside",
              !o.inside(0, 0) && !o.inside(100, 0) && !o.inside(0, 50)
              && !o.inside(100, 50) && !o.inside(8, 8));
        Oval flat = new Oval(10, 10, 60, 10);
        check("Oval of no height behaves as a segment",
              flat.inside(30, 10) && !flat.inside(30, 11)
              && !flat.inside(61, 10));
        Oval narrow = new Oval(40, 60, 41, 150);
        check("Oval 1 pixel wide can be hit on either column",
              narrow.inside(40, 105) && narrow.inside(41, 105)
              && narrow.inside(40, 80) && !narrow.inside(39, 105)
              && !narrow.inside(42, 105) && !narrow.inside(40, 152));
        Oval thin = new Oval(10, 10, 10, 60);
        check("Oval of no width behaves as a segment",
              thin.inside(10, 30) && !thin.inside(11, 30)
              && !thin.inside(10, 61));
    }

    private static void compareWithPixels(String what, Shape shape,
                                          boolean exact)
    {
        BufferedImage image = newImage();
        Graphics g = image.getGraphics();
        int insideCount = 0, different = 0, bad = 0;

        shape.fill(Color.black);
        shape.draw(g);
        g.dispose();
        for (int y = 0; y < Size; y++) {
            for (int x = 0; x < Size; x++) {
                boolean painted = (image.getRGB(x, y) & White) != White;
                boolean in = shape.inside(x, y);
                if (in) insideCount++;
                if (in != painted) {
                    different++;
                    if (!onEdge(shape, x, y)) bad++;
                }
            }
        }
        System.out.println("  " + what + ": " + insideCount
                           + " points inside, " + different
                           + " edge pixels differ from the painted figure");
        check(what + ": inside agrees with the painted figure",
              insideCount > 0 && bad == 0 && (!exact || different == 0));
    }

    /* True if a point adjacent to (x, y) gets a different answer. */

    private static boolean onEdge(Shape shape, int x, int y)
    {
        boolean in = shape.inside(x, y);

        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (shape.inside(x + dx, y + dy) != in) return (true);
            }
        }
        return (false);
    }

    /* The inside method of Line. */

    private static void testLine()
    {
        int t = Line.Tolerance;

        System.out.println("Line.inside (tolerance " + t + ")");
        linePixels("gentle slope", new Line(20, 30, 300, 110));
        linePixels("steep slope", new Line(100, 10, 130, 300));
        linePixels("downhill to the left", new Line(280, 20, 30, 250));
        linePixels("horizontal", new Line(20, 100, 300, 100));
        linePixels("vertical", new Line(150, 20, 150, 300));
        linePixels("diagonal", new Line(10, 10, 310, 310));

        Line l = new Line(0, 0, 100, 50);
        check("point on the line", l.inside(50, 25));
        check("within the tolerance, above and below",
              l.inside(50, 25 - t) && l.inside(50, 25 + t));
        check("beyond the tolerance",
              !l.inside(50, 25 - t - 1) && !l.inside(50, 25 + t + 1));
        check("endpoints", l.inside(0, 0) && l.inside(100, 50));
        check("on the same straight line but past the ends",
              !l.inside(120, 60) && !l.inside(-20, -10));
        check("opposite corners of the box are outside",
              !l.inside(100, 0) && !l.inside(0, 50));
        Line v = new Line(40, 10, 40, 90);
        check("vertical line", v.inside(40, 50) && v.inside(40 + t, 50)
              && !v.inside(40 + t + 1, 50) && !v.inside(40, 90 + t + 1));
        Line steep = new Line(40, 0, 50, 300);
        check("steep line: every row has a point inside",
              steep.inside(45, 150) && steep.inside(43, 90)
              && !steep.inside(60, 150));
        Line same = new Line(0, 0, 100, 50);
        Line reversed = new Line(100, 50, 0, 0);
        boolean agree = true;
        for (int y = -5; y < 60; y++) {
            for (int x = -5; x < 110; x++) {
                if (same.inside(x, y) != reversed.inside(x, y)) agree = false;
            }
        }
        check("the direction of the line does not matter", agree);
        Line dot = new Line(30, 30, 30, 30);
        check("line reduced to a point",
              dot.inside(30, 30) && !dot.inside(30 + t + 1, 30));
        Line colored = new Line(0, 0, 10, 10);
        colored.fill(Color.red);
        check("filling a line changes its color",
              colored.getColor().equals(Color.red));
    }

    /* Every pixel painted for a line must be inside it; far ones not. */

    private static void linePixels(String what, Line line)
    {
        BufferedImage image = newImage();
        Graphics g = image.getGraphics();
        int painted = 0, missed = 0, insideCount = 0;

        line.draw(g);
        g.dispose();
        for (int y = 0; y < Size; y++) {
            for (int x = 0; x < Size; x++) {
                if (line.inside(x, y)) insideCount++;
                if ((image.getRGB(x, y) & White) != White) {
                    painted++;
                    if (!line.inside(x, y)) missed++;
                }
            }
        }
        System.out.println("  " + what + ": " + painted + " pixels painted, "
                           + insideCount + " points inside");
        check(what + ": all painted pixels are inside, in a narrow band",
              painted > 0 && missed == 0
              && insideCount <= painted * (2 * Line.Tolerance + 1) + 50);
    }

    /* A session at the canvas: draw, select, fill, delete, reset. */

    private static void testCanvas()
    {
        DrawCanvas canvas = new DrawCanvas();
        BufferedImage image;

        System.out.println("Canvas");
        canvas.init();
        canvas.setSize(Size, Size);
        check("a new canvas has no shapes", canvas.getShapeCount() == 0);
        canvas.fillCurrentShape();
        canvas.deleteCurrentShape();
        check("Fill and Delete with no shapes do nothing",
              canvas.getShapeCount() == 0);

        Shape rect = drag(canvas, "Rect", Color.red, 10, 10, 110, 110);
        Shape oval = drag(canvas, "Oval", Color.blue, 50, 50, 200, 150);
        Shape line = drag(canvas, "Line", Color.green, 0, 200, 300, 250);
        check("three shapes in the order drawn", order(canvas, rect, oval, line));
        check("classes follow the tool", rect instanceof Rect
              && oval instanceof Oval && line instanceof Line);
        check("colors follow the menu", rect.getColor().equals(Color.red)
              && oval.getColor().equals(Color.blue)
              && line.getColor().equals(Color.green) && !rect.isFilled());
        image = paint(canvas);
        check("outlines are painted in their colors",
              pixel(image, 10, 60) == rgb(Color.red)
              && pixel(image, 50, 100) == rgb(Color.blue)
              && pixel(image, 150, 225) == rgb(Color.green)
              && pixel(image, 30, 30) == White);

        click(canvas, 60, 100);         /* in the rectangle and the oval */
        check("click where two shapes overlap selects the top one (oval)",
              order(canvas, rect, line, oval));
        click(canvas, 15, 15);          /* in the rectangle only */
        check("click in the rectangle selects it",
              order(canvas, line, oval, rect));
        canvas.setColor(Color.yellow);
        canvas.fillCurrentShape();
        image = paint(canvas);
        check("Fill fills the current shape with the menu color",
              rect.isFilled() && rect.getColor().equals(Color.yellow)
              && !oval.isFilled()
              && pixel(image, 30, 30) == rgb(Color.yellow)
              && pixel(image, 100, 100) == rgb(Color.yellow)
              && pixel(image, 10, 10) == rgb(Color.yellow));
        check("the filled rectangle, being on top, hides the oval's edge",
              pixel(image, 50, 100) == rgb(Color.yellow));
        click(canvas, 100, 100);        /* overlap again: rect is on top */
        check("click in the overlap now selects the rectangle",
              order(canvas, line, oval, rect));
        click(canvas, 180, 100);        /* in the oval only */
        check("click in the oval selects it", order(canvas, line, rect, oval));
        image = paint(canvas);
        check("the oval's outline is now drawn over the rectangle",
              pixel(image, 50, 100) == rgb(Color.blue)
              && pixel(image, 100, 100) == rgb(Color.yellow));
        canvas.setColor(Color.blue);
        canvas.fillCurrentShape();
        image = paint(canvas);
        check("the filled oval covers the rectangle where they overlap",
              pixel(image, 100, 100) == rgb(Color.blue)
              && pixel(image, 30, 30) == rgb(Color.yellow));

        click(canvas, 150, 226);        /* one pixel off the line */
        check("click next to the line selects it",
              order(canvas, rect, oval, line));
        canvas.setColor(Color.magenta);
        canvas.fillCurrentShape();
        image = paint(canvas);
        check("filling a line only changes its color",
              pixel(image, 150, 225) == rgb(Color.magenta)
              && pixel(image, 150, 235) == White);

        click(canvas, 310, 10);         /* empty background */
        check("click on the background changes nothing",
              order(canvas, rect, oval, line));
        canvas.deleteCurrentShape();
        check("Delete removes the current shape (the line)",
              order(canvas, rect, oval));
        image = paint(canvas);
        check("the line is no longer painted",
              pixel(image, 150, 225) == White);
        click(canvas, 15, 15);
        canvas.deleteCurrentShape();
        check("select the rectangle and delete it", order(canvas, oval));

        Shape square = drag(canvas, "Square", Color.black, 200, 200, 260, 300);
        Shape circle = drag(canvas, "Circle", Color.black, 300, 300, 250, 220);
        check("Square and Circle tools", square instanceof Square
              && circle instanceof Circle
              && square.getBounds().width == 60
              && square.getBounds().height == 60
              && circle.getBounds().width == 50
              && circle.getBounds().x == 250
              && circle.getBounds().y == 250);
        canvas.reset();
        check("Reset removes everything", canvas.getShapeCount() == 0);
        image = paint(canvas);
        check("and the canvas is painted empty", inkCount(image) == 0);
    }

    /* The same gestures arriving as mouse events from the system. */

    private static void testMouseEvents()
    {
        DrawCanvas canvas = new DrawCanvas();

        System.out.println("Mouse events");
        canvas.init();
        canvas.setSize(Size, Size);
        canvas.setTool("Oval");
        mouseEvent(canvas, MouseEvent.MOUSE_PRESSED, 20, 30);
        mouseEvent(canvas, MouseEvent.MOUSE_RELEASED, 120, 90);
        check("press and release at different points create a shape",
              canvas.getShapeCount() == 1
              && canvas.getShape(0) instanceof Oval
              && canvas.getShape(0).getBounds().x == 20
              && canvas.getShape(0).getBounds().y == 30
              && canvas.getShape(0).getBounds().width == 100
              && canvas.getShape(0).getBounds().height == 60);
        canvas.setTool("Rect");
        mouseEvent(canvas, MouseEvent.MOUSE_PRESSED, 200, 200);
        mouseEvent(canvas, MouseEvent.MOUSE_DRAGGED, 220, 230);
        mouseEvent(canvas, MouseEvent.MOUSE_DRAGGED, 240, 245);
        mouseEvent(canvas, MouseEvent.MOUSE_RELEASED, 250, 250);
        mouseEvent(canvas, MouseEvent.MOUSE_PRESSED, 70, 60);
        mouseEvent(canvas, MouseEvent.MOUSE_RELEASED, 70, 60);
        check("press and release at the same point select a shape",
              canvas.getShapeCount() == 2
              && canvas.getShape(1) instanceof Oval);
    }

    /*
     * A canvas whose "screen" is an image.  Painting the image
     * anew from the vector of shapes plays the part of the
     * repainting that the system does after repaint is called.
     */

    private static class ScreenCanvas extends DrawCanvas
    {
        private static final long serialVersionUID = 1L;

        transient BufferedImage screen = newImage();

        protected Graphics getDrawingGraphics()
        {
            return (screen.getGraphics());
        }

        void refresh()
        {
            Graphics g = screen.getGraphics();

            g.setColor(Color.white);
            g.fillRect(0, 0, Size, Size);
            paint(g);
            g.dispose();
        }
    }

    /* The outline displayed while the mouse is dragged. */

    private static void testRubberBand()
    {
        ScreenCanvas canvas = new ScreenCanvas();
        BufferedImage before, expected;

        System.out.println("Outline during a drag");
        canvas.init();
        canvas.setSize(Size, Size);
        drag(canvas, "Rect", Color.red, 100, 100, 200, 200);
        canvas.setColor(Color.yellow);
        canvas.fillCurrentShape();
        drag(canvas, "Line", Color.black, 20, 300, 300, 20);
        canvas.refresh();
        before = copy(canvas.screen);
        check("the test picture is not empty", inkCount(before) > 0);

        /* Drag out a blue oval that crosses both existing shapes. */
        canvas.setTool("Oval");
        canvas.setColor(Color.blue);
        canvas.mouseDown(50, 60);
        check("pressing the button draws nothing",
              same(canvas.screen, before));
        canvas.mouseDrag(50, 60);
        check("a drag that has not left the starting point draws nothing",
              same(canvas.screen, before));
        canvas.mouseDrag(90, 80);
        check("first drag: an outline appears",
              !same(canvas.screen, before));
        check("it is the oval from the press point to the mouse",
              same(canvas.screen,
                   withOutline(before, new Oval(50, 60, 90, 80), Color.blue)));
        canvas.mouseDrag(180, 150);
        check("the outline shows on the filled rectangle, in another color",
              pixel(before, 180, 105) == rgb(Color.yellow)
              && pixel(canvas.screen, 180, 105) != rgb(Color.yellow)
              && pixel(canvas.screen, 150, 150) == rgb(Color.yellow));
        canvas.mouseDrag(260, 240);
        expected = withOutline(before, new Oval(50, 60, 260, 240), Color.blue);
        check("after more drags only the latest outline is displayed",
              same(canvas.screen, expected));
        check("on empty canvas the outline has the current color",
              pixel(canvas.screen, 155, 60) == rgb(Color.blue));
        check("no shape has been added yet", canvas.getShapeCount() == 2);
        canvas.mouseDrag(120, 30);
        check("dragging back above the press point",
              same(canvas.screen,
                   withOutline(before, new Oval(50, 60, 120, 30), Color.blue)));
        canvas.mouseDrag(50, 60);
        check("dragging back to the press point removes the outline",
              same(canvas.screen, before));
        canvas.mouseDrag(260, 240);
        canvas.mouseUp(260, 240);
        check("releasing the button erases the outline: picture restored",
              same(canvas.screen, before));
        check("and the shape is installed",
              canvas.getShapeCount() == 3
              && canvas.getShape(2) instanceof Oval
              && canvas.getShape(2).getColor().equals(Color.blue)
              && canvas.getShape(2).getBounds().width == 210);
        canvas.refresh();
        check("after repainting, the new shape is part of the picture",
              pixel(canvas.screen, 155, 60) == rgb(Color.blue)
              && !same(canvas.screen, before));

        /* The other tools, and a click, which must show nothing. */
        before = copy(canvas.screen);
        canvas.setTool("Line");
        canvas.setColor(Color.green);
        canvas.mouseDown(10, 10);
        canvas.mouseDrag(300, 150);
        check("Line tool: the outline is the line itself",
              same(canvas.screen,
                   withOutline(before, new Line(10, 10, 300, 150),
                               Color.green)));
        canvas.mouseDrag(310, 40);
        canvas.mouseUp(310, 40);
        check("released: picture restored", same(canvas.screen, before));
        canvas.setTool("Square");
        canvas.mouseDown(200, 200);
        canvas.mouseDrag(120, 150);
        check("Square tool: the outline is the constrained square",
              same(canvas.screen,
                   withOutline(before, new Square(200, 200, 120, 150),
                               Color.green)));
        canvas.mouseUp(120, 150);
        check("released: picture restored", same(canvas.screen, before));
        canvas.refresh();
        before = copy(canvas.screen);
        canvas.mouseDown(150, 150);
        canvas.mouseUp(150, 150);
        check("a click draws no outline", same(canvas.screen, before));

        /* A canvas that is not displayed has no graphics context. */
        DrawCanvas offScreen = new DrawCanvas();
        offScreen.init();
        offScreen.mouseDown(10, 10);
        offScreen.mouseDrag(50, 50);
        offScreen.mouseUp(60, 60);
        check("dragging on a canvas that is not displayed still works",
              offScreen.getShapeCount() == 1);
    }

    /* Returns a copy of image with the shape drawn on it in XOR mode. */

    private static BufferedImage withOutline(BufferedImage image, Shape shape,
                                             Color color)
    {
        BufferedImage result = copy(image);
        Graphics g = result.getGraphics();

        shape.setColor(color);
        g.setXORMode(Color.white);
        shape.draw(g);
        g.dispose();
        return (result);
    }

    private static BufferedImage copy(BufferedImage image)
    {
        BufferedImage result = newImage();
        Graphics g = result.getGraphics();

        g.drawImage(image, 0, 0, null);
        g.dispose();
        return (result);
    }

    private static boolean same(BufferedImage a, BufferedImage b)
    {
        return (!differsSomewhere(a, b, 0, 0, Size - 1, Size - 1));
    }

    private static boolean differsSomewhere(BufferedImage a, BufferedImage b,
                                            int x0, int y0, int x1, int y1)
    {
        for (int y = y0; y <= y1; y++) {
            for (int x = x0; x <= x1; x++) {
                if (pixel(a, x, y) != pixel(b, x, y)) return (true);
            }
        }
        return (false);
    }

    /* The complete user interface (not shown), driven through events. */

    private static void testApplet()
    {
        DrawApplet applet = new DrawApplet();
        DrawCanvas canvas;

        System.out.println("Applet");
        applet.init();
        canvas = applet.getCanvas();
        canvas.setSize(Size, Size);
        check("interactors: 3 buttons and 2 menus",
              count(applet, Button.class) == 3
              && count(applet, Choice.class) == 2);
        check("buttons Reset, Fill, Delete",
              findButton(applet, "Reset") != null
              && findButton(applet, "Fill") != null
              && findButton(applet, "Delete") != null);

        canvas.mouseDown(10, 10);
        canvas.mouseUp(100, 60);
        check("initial selections: black Rect",
              canvas.getShape(0) instanceof Rect
              && canvas.getShape(0).getColor().equals(Color.black));
        choose(applet, "Line");
        choose(applet, "Red");
        canvas.mouseDown(10, 200);
        canvas.mouseUp(200, 220);
        check("tool and color menus reach the canvas",
              canvas.getShape(1) instanceof Line
              && canvas.getShape(1).getColor().equals(Color.red));
        choose(applet, "Cyan");
        canvas.mouseDown(50, 30);
        canvas.mouseUp(50, 30);
        press(applet, "Fill");
        check("Fill button", canvas.getShape(1) instanceof Rect
              && canvas.getShape(1).isFilled()
              && canvas.getShape(1).getColor().equals(Color.cyan));
        press(applet, "Delete");
        check("Delete button", canvas.getShapeCount() == 1
              && canvas.getShape(0) instanceof Line);
        press(applet, "Reset");
        check("Reset button", canvas.getShapeCount() == 0);
    }

    /* ----- Helpers ----- */

    private static Shape drag(DrawCanvas canvas, String tool, Color color,
                              int x0, int y0, int x1, int y1)
    {
        canvas.setTool(tool);
        canvas.setColor(color);
        canvas.mouseDown(x0, y0);
        canvas.mouseUp(x1, y1);
        return (canvas.getShape(canvas.getShapeCount() - 1));
    }

    private static void click(DrawCanvas canvas, int x, int y)
    {
        canvas.mouseDown(x, y);
        canvas.mouseUp(x, y);
    }

    private static boolean order(DrawCanvas canvas, Shape... expected)
    {
        if (canvas.getShapeCount() != expected.length) return (false);
        for (int i = 0; i < expected.length; i++) {
            if (canvas.getShape(i) != expected[i]) return (false);
        }
        return (true);
    }

    private static void mouseEvent(DrawCanvas canvas, int id, int x, int y)
    {
        canvas.dispatchEvent(new MouseEvent(canvas, id,
                                            System.currentTimeMillis(), 0,
                                            x, y, 1, false,
                                            MouseEvent.BUTTON1));
    }

    private static BufferedImage newImage()
    {
        BufferedImage image =
            new BufferedImage(Size, Size, BufferedImage.TYPE_INT_RGB);
        Graphics g = image.getGraphics();

        g.setColor(Color.white);
        g.fillRect(0, 0, Size, Size);
        g.dispose();
        return (image);
    }

    private static BufferedImage paint(DrawCanvas canvas)
    {
        BufferedImage image = newImage();
        Graphics g = image.getGraphics();

        canvas.paint(g);
        g.dispose();
        return (image);
    }

    private static int pixel(BufferedImage image, int x, int y)
    {
        return (image.getRGB(x, y) & White);
    }

    private static int rgb(Color color)
    {
        return (color.getRGB() & White);
    }

    private static int inkCount(BufferedImage image)
    {
        int n = 0;

        for (int y = 0; y < Size; y++) {
            for (int x = 0; x < Size; x++) {
                if (pixel(image, x, y) != White) n++;
            }
        }
        return (n);
    }

    /* Counts the components of a given class anywhere inside c. */

    private static int count(Container c, Class<?> type)
    {
        int n = 0;

        for (Component child : c.getComponents()) {
            if (type.isInstance(child)) n++;
            if (child instanceof Container) n += count((Container) child, type);
        }
        return (n);
    }

    private static Button findButton(Container c, String label)
    {
        for (Component child : c.getComponents()) {
            if (child instanceof Button
                && ((Button) child).getLabel().equals(label)) {
                return ((Button) child);
            }
            if (child instanceof Container) {
                Button b = findButton((Container) child, label);
                if (b != null) return (b);
            }
        }
        return (null);
    }

    /* Sends to the button the event that a click would produce. */

    private static void press(Container c, String label)
    {
        Button b = findButton(c, label);

        b.dispatchEvent(new ActionEvent(b, ActionEvent.ACTION_PERFORMED,
                                        label));
    }

    /* Selects an item in whichever menu has it, as the user would. */

    private static void choose(Container c, String item)
    {
        for (Component child : c.getComponents()) {
            if (child instanceof Choice) {
                Choice choice = (Choice) child;
                for (int i = 0; i < choice.getItemCount(); i++) {
                    if (choice.getItem(i).equals(item)) {
                        choice.select(i);
                        choice.dispatchEvent(
                            new ItemEvent(choice,
                                          ItemEvent.ITEM_STATE_CHANGED,
                                          item, ItemEvent.SELECTED));
                        return;
                    }
                }
            } else if (child instanceof Container) {
                choose((Container) child, item);
            }
        }
    }

    private static void check(String what, boolean ok)
    {
        System.out.println("  " + (ok ? "ok " : "FAILED ") + what);
        if (!ok) failures++;
    }
}
