/*
 * File: CalcDisplay.java
 * ----------------------
 * Chapter 17, exercises 12 and 13.  A CalcDisplay is the
 * numeric display at the top of the calculator: a Canvas that
 * shows one line of text, right-justified inside a frame, the
 * way a pocket calculator shows numbers.  As with the drawing
 * canvas of the book, the display is a component of its own so
 * that its paint method cannot interfere with the buttons.
 */

import java.awt.Canvas;
import java.awt.Color;
import java.awt.Dimension;
import java.awt.FontMetrics;
import java.awt.Graphics;

public class CalcDisplay extends Canvas
{
    private static final long serialVersionUID = 1L;

    private static final int Margin = 8;    /* Frame to text, in pixels */

    private String text = "0";              /* What the display shows   */

    /*
     * Public methods: setText, getText
     * Usage: display.setText(str);
     *        str = display.getText();
     * --------------------------------
     * Change and return the text shown.  Changing it only
     * records the new text and asks for the display to be
     * repainted; the drawing happens in paint.
     */

    public void setText(String text)
    {
        this.text = text;
        repaint();
    }

    public String getText()
    {
        return (text);
    }

    /*
     * Public method: paint
     * --------------------
     * Draws a white box with a black frame and, inside it, the
     * text: its right end is Margin pixels from the frame and
     * it is centered vertically.
     */

    public void paint(Graphics g)
    {
        int width = getSize().width;
        int height = getSize().height;
        FontMetrics fm = g.getFontMetrics(g.getFont());

        g.setColor(Color.white);
        g.fillRect(0, 0, width - 1, height - 1);
        g.setColor(Color.black);
        g.drawRect(0, 0, width - 1, height - 1);
        g.drawString(text, width - 1 - Margin - fm.stringWidth(text),
                     height / 2 + fm.getAscent() / 2);
    }

    /*
     * Public method: getPreferredSize
     * -------------------------------
     * Tells the layout manager how much room the display would
     * like to have.
     */

    public Dimension getPreferredSize()
    {
        return (new Dimension(200, 32));
    }
}
