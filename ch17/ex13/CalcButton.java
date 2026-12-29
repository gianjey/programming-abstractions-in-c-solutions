/*
 * File: CalcButton.java
 * ---------------------
 * Chapter 17, exercise 13.  CalcButton is the abstract class of
 * all the buttons of the calculator.  It is a Button that knows
 * which calculator it belongs to and that has an action method
 * saying what a click on it does.  The hierarchy is
 *
 *    Button
 *       CalcButton
 *          DigitButton               0 to 9
 *          EnterButton               ENT
 *          ClearButton               C
 *          OperatorButton
 *             AddButton              +
 *             SubtractButton         -
 *             MultiplyButton         x
 *             DivideButton           /
 *
 * With this design the calculator does not need to know one
 * button from another: when any of them is clicked it simply
 * asks the button to perform its action.
 */

import java.awt.Button;

public abstract class CalcButton extends Button
{
    private static final long serialVersionUID = 1L;

    /* The calculator whose state the button acts on. */

    protected CalculatorApplet calculator;

    /*
     * Protected constructor: CalcButton
     * ---------------------------------
     * Creates a button with the given label that belongs to the
     * given calculator.
     */

    protected CalcButton(CalculatorApplet calculator, String label)
    {
        super(label);
        this.calculator = calculator;
    }

    /*
     * Abstract method: action
     * Usage: button.action();
     * -----------------------
     * Performs the function of the button on its calculator.
     * Each subclass supplies its own version.
     */

    public abstract void action();
}
