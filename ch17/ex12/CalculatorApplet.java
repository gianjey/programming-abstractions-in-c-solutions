/*
 * File: CalculatorApplet.java
 * ---------------------------
 * Chapter 17, exercise 12.  This program is a calculator worked
 * with the mouse: a numeric display above a 4x4 keypad with the
 * ten digits, the four arithmetic operators, ENT and C.
 *
 * The calculator uses reverse Polish notation, like the one of
 * Chapter 8: operands are pushed on a stack and an operator
 * applies to the two values on top of it.  To compute 3 + 4,
 * click 3 ENT 4 +.
 *
 *  - Digits build a number, which the display shows as it grows.
 *  - ENT pushes the number being entered on the stack.
 *  - An operator first pushes the number being entered, if there
 *    is one (so the ENT before an operator may be left out),
 *    then replaces the top two values of the stack with the
 *    result and displays it.  After that, a digit starts a new
 *    number; the result stays on the stack as an operand for
 *    what follows.
 *  - C clears the stack and the display.
 *  - An operator without two operands, a division by zero or a
 *    result too large to represent display "Error" and clear
 *    the stack.
 *
 * This is deliberately the "procedural" version described at
 * the beginning of exercise 13: one method, buttonPressed,
 * looks at which button was clicked and handles every case.
 * Exercise 13 reorganizes the same calculator around a
 * hierarchy of button classes.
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
 *    about its buttons, has been replaced in the Java library
 *    by listeners.  This class registers itself as the
 *    ActionListener of every button; actionPerformed receives
 *    the label of the button clicked, as action did, and hands
 *    it to buttonPressed.
 *
 *  - The keypad panel gets its layout with
 *    setLayout(new GridLayout(4, 4)); the statement printed in
 *    the book lacks the keyword new.
 */

import java.awt.BorderLayout;
import java.awt.Button;
import java.awt.Frame;
import java.awt.GridLayout;
import java.awt.Panel;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;
import java.math.BigDecimal;
import java.math.MathContext;
import java.util.Locale;
import java.util.Stack;

public class CalculatorApplet extends Panel implements ActionListener
{
    private static final long serialVersionUID = 1L;

    /*
     * Constants
     * ---------
     * KeyLabels lists the buttons in the order in which they are
     * added to the keypad: left to right, top to bottom.
     */

    private static final String[] KeyLabels = {
        "7", "8", "9", "+",
        "4", "5", "6", "-",
        "1", "2", "3", "x",
        "0", "C", "ENT", "/"
    };

    private static final int MaxDigits = 12;    /* Longest number typed */
    private static final int Gap = 6;           /* Space between keys   */

    /*
     * Instance variables
     * ------------------
     * The state of the calculator is the stack of operands plus
     * the number being typed.  The variable entry holds its
     * digits; it is null when no number is being entered, which
     * is the case at the start, after ENT and after an operator.
     */

    private CalcDisplay display;        /* Numeric display              */
    private Stack<Double> stack;        /* Operand stack                */
    private String entry;               /* Digits typed so far, or null */

    /*
     * Constructor: CalculatorApplet
     * -----------------------------
     * Creates a calculator with an empty stack and a display
     * showing 0.  The buttons are created later, by init.
     */

    public CalculatorApplet()
    {
        display = new CalcDisplay();
        stack = new Stack<Double>();
        entry = null;
    }

    /*
     * Public method: init
     * -------------------
     * Builds the user interface: the display along the top and,
     * below it, a panel that arranges the sixteen buttons in a
     * grid of four rows and four columns.
     */

    public void init()
    {
        Panel keypad = new Panel();

        setLayout(new BorderLayout(Gap, Gap));
        add(display, BorderLayout.NORTH);
        keypad.setLayout(new GridLayout(4, 4, Gap, Gap));
        for (int i = 0; i < KeyLabels.length; i++) {
            Button button = new Button(KeyLabels[i]);
            button.addActionListener(this);
            keypad.add(button);
        }
        add(keypad, BorderLayout.CENTER);
    }

    /*
     * Public method: actionPerformed
     * ------------------------------
     * Called by the system when a button is clicked.  The action
     * command of a button is its label.
     */

    public void actionPerformed(ActionEvent e)
    {
        buttonPressed(e.getActionCommand());
    }

    /*
     * Public method: buttonPressed
     * Usage: calculator.buttonPressed(label);
     * ---------------------------------------
     * Carries out the function of the button with the given
     * label, checking for each kind of button in turn.
     */

    public void buttonPressed(String label)
    {
        if (label.length() == 1 && Character.isDigit(label.charAt(0))) {
            if (entry == null || entry.equals("0")) {
                entry = label;
            } else if (entry.length() < MaxDigits) {
                entry += label;
            }
            display.setText(entry);
        } else if (label.equals("ENT")) {
            pushEntry();
        } else if (label.equals("C")) {
            stack.removeAllElements();
            entry = null;
            display.setText("0");
        } else if (label.equals("+") || label.equals("-")
                   || label.equals("x") || label.equals("/")) {
            double lhs, rhs, result;

            pushEntry();
            if (stack.size() < 2) {
                showError();
                return;
            }
            rhs = stack.pop();
            lhs = stack.pop();
            if (label.equals("+")) {
                result = lhs + rhs;
            } else if (label.equals("-")) {
                result = lhs - rhs;
            } else if (label.equals("x")) {
                result = lhs * rhs;
            } else {
                result = lhs / rhs;     /* Infinite or NaN if rhs is 0 */
            }
            if (Double.isInfinite(result) || Double.isNaN(result)) {
                showError();
                return;
            }
            stack.push(result);
            display.setText(formatNumber(result));
        }
    }

    /*
     * Public method: getDisplayText
     * Usage: str = calculator.getDisplayText();
     * -----------------------------------------
     * Returns what the display currently shows.
     */

    public String getDisplayText()
    {
        return (display.getText());
    }

    /*
     * Methods: getDisplay, getStackDepth
     * ----------------------------------
     * Give the test program access to the display component and
     * to the number of values on the stack.
     */

    CalcDisplay getDisplay()
    {
        return (display);
    }

    int getStackDepth()
    {
        return (stack.size());
    }

    /*
     * Private method: pushEntry
     * -------------------------
     * If a number is being entered, pushes it on the stack and
     * ends the entry; the display keeps showing the number.
     */

    private void pushEntry()
    {
        if (entry != null) {
            stack.push(Double.valueOf(entry));
            entry = null;
        }
    }

    /*
     * Private method: showError
     * -------------------------
     * Reports an operation that cannot be carried out and puts
     * the calculator back in its initial state.
     */

    private void showError()
    {
        stack.removeAllElements();
        entry = null;
        display.setText("Error");
    }

    /*
     * Method: formatNumber
     * Usage: str = formatNumber(value);
     * ---------------------------------
     * Converts a result to the text shown in the display.  The
     * value is rounded to twelve significant digits, which hides
     * the tiny errors of binary arithmetic (so that 1 / 10 shows
     * as 0.1), and written without an exponent and without
     * useless zeros; whole numbers appear without a decimal
     * point.  Values too long to show that way are written in
     * scientific notation.
     */

    static String formatNumber(double value)
    {
        BigDecimal rounded =
            new BigDecimal(value).round(new MathContext(MaxDigits));
        String str;

        if (rounded.signum() == 0) return ("0");
        str = rounded.stripTrailingZeros().toPlainString();
        if (str.length() > MaxDigits + 3) {     /* sign, 0 and point */
            str = String.format(Locale.ROOT, "%.6e", value);
        }
        return (str);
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
        Frame frame = new Frame("Calculator");
        CalculatorApplet applet = new CalculatorApplet();

        frame.addWindowListener(new WindowAdapter() {
            public void windowClosing(WindowEvent e)
            {
                System.exit(0);
            }
        });
        applet.init();
        frame.add(applet);
        frame.setSize(240, 300);
        frame.setVisible(true);
    }
}
