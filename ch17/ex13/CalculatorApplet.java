/*
 * File: CalculatorApplet.java
 * ---------------------------
 * Chapter 17, exercise 13.  This program is the calculator of
 * exercise 12 -- a numeric display above a 4x4 keypad, working
 * in reverse Polish notation -- redesigned in an object-oriented
 * way.  It looks and behaves exactly as before; what changes is
 * how the work is divided.
 *
 * In exercise 12 one method examined the label of the button
 * clicked and handled every case.  Here the buttons form a
 * class hierarchy (see CalcButton.java) and each class has its
 * own action method.  When a button is clicked, the calculator
 * just calls the action method of that button, whatever it is.
 * The button in turn calls one of the public methods through
 * which this class lets buttons change the state of the
 * calculator: enterDigit, enter, clear and applyOperator.  For
 * that purpose every button receives the calculator as an
 * argument of its constructor.
 *
 * How the calculator works.  Operands are pushed on a stack and
 * an operator applies to the two values on top of it; to
 * compute 3 + 4, click 3 ENT 4 +.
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
 * Differences from the Java of the book, which no longer works
 * on current systems:
 *
 *  - Applets cannot be run any more.  The class extends Panel
 *    (the superclass of Applet), keeps the init method that an
 *    applet would have, and has a main method that shows the
 *    panel in a Frame.
 *
 *  - In 1997 a click on a button made the system call the
 *    action(Event, Object) method of the button, which a
 *    subclass of Button could redefine.  That mechanism has
 *    been replaced in the Java library by listeners.  Here the
 *    calculator registers itself as the ActionListener of every
 *    button, and all that actionPerformed does is call the
 *    action method of the CalcButton that was clicked, so the
 *    behavior still lives in the button classes.
 */

import java.awt.BorderLayout;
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
    private Panel keypad;               /* Panel holding the buttons    */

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
     * grid of four rows and four columns.  The buttons are added
     * left to right, top to bottom.
     */

    public void init()
    {
        keypad = new Panel();
        setLayout(new BorderLayout(Gap, Gap));
        add(display, BorderLayout.NORTH);
        keypad.setLayout(new GridLayout(4, 4, Gap, Gap));
        addButton(new DigitButton(this, 7));
        addButton(new DigitButton(this, 8));
        addButton(new DigitButton(this, 9));
        addButton(new AddButton(this));
        addButton(new DigitButton(this, 4));
        addButton(new DigitButton(this, 5));
        addButton(new DigitButton(this, 6));
        addButton(new SubtractButton(this));
        addButton(new DigitButton(this, 1));
        addButton(new DigitButton(this, 2));
        addButton(new DigitButton(this, 3));
        addButton(new MultiplyButton(this));
        addButton(new DigitButton(this, 0));
        addButton(new ClearButton(this));
        addButton(new EnterButton(this));
        addButton(new DivideButton(this));
        add(keypad, BorderLayout.CENTER);
    }

    /*
     * Private method: addButton
     * -------------------------
     * Adds a button to the keypad and arranges for the
     * calculator to be told when it is clicked.
     */

    private void addButton(CalcButton button)
    {
        button.addActionListener(this);
        keypad.add(button);
    }

    /*
     * Public method: actionPerformed
     * ------------------------------
     * Called by the system when a button is clicked.  Every
     * button of the calculator is a CalcButton, so there is
     * nothing to decide here: the button knows what to do.
     */

    public void actionPerformed(ActionEvent e)
    {
        ((CalcButton) e.getSource()).action();
    }

    /*
     * Public method: enterDigit
     * Usage: calculator.enterDigit(digit);
     * ------------------------------------
     * Adds a digit to the number being entered, starting a new
     * number if none is in progress, and displays the number.
     * Leading zeros are dropped and digits beyond MaxDigits are
     * ignored.
     */

    public void enterDigit(int digit)
    {
        if (entry == null || entry.equals("0")) {
            entry = Integer.toString(digit);
        } else if (entry.length() < MaxDigits) {
            entry += digit;
        }
        display.setText(entry);
    }

    /*
     * Public method: enter
     * Usage: calculator.enter();
     * --------------------------
     * If a number is being entered, pushes it on the stack and
     * ends the entry; the display keeps showing the number.
     */

    public void enter()
    {
        if (entry != null) {
            stack.push(Double.valueOf(entry));
            entry = null;
        }
    }

    /*
     * Public method: clear
     * Usage: calculator.clear();
     * --------------------------
     * Empties the stack, abandons the number being entered and
     * displays 0.
     */

    public void clear()
    {
        stack.removeAllElements();
        entry = null;
        display.setText("0");
    }

    /*
     * Public method: applyOperator
     * Usage: calculator.applyOperator(button);
     * ----------------------------------------
     * Carries out a binary operation: pushes the number being
     * entered, if any, pops the right and then the left operand,
     * asks the operator button to compute the result, pushes the
     * result and displays it.  The calculator does not know
     * which operation it is performing.
     */

    public void applyOperator(OperatorButton operator)
    {
        double lhs, rhs, result;

        enter();
        if (stack.size() < 2) {
            showError();
            return;
        }
        rhs = stack.pop();
        lhs = stack.pop();
        result = operator.apply(lhs, rhs);
        if (Double.isInfinite(result) || Double.isNaN(result)) {
            showError();        /* Division by zero, or overflow */
            return;
        }
        stack.push(result);
        display.setText(formatNumber(result));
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
     * Methods: getDisplay, getKeypad, getStackDepth
     * ---------------------------------------------
     * Give the test program access to the display component, to
     * the panel of buttons and to the number of values on the
     * stack.
     */

    Panel getKeypad()
    {
        return (keypad);
    }

    CalcDisplay getDisplay()
    {
        return (display);
    }

    int getStackDepth()
    {
        return (stack.size());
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
