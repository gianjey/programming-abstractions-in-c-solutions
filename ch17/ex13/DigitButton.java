/*
 * File: DigitButton.java
 * ----------------------
 * Chapter 17, exercise 13.  The class of the ten digit buttons,
 * which all do the same thing with a different digit: add it to
 * the number being entered (see CalcButton.java).
 */

public class DigitButton extends CalcButton
{
    private static final long serialVersionUID = 1L;

    private int digit;

    /*
     * Constructor: DigitButton
     * Usage: button = new DigitButton(calculator, digit);
     * ---------------------------------------------------
     * Creates the button for a digit from 0 to 9; the digit is
     * also its label.
     */

    public DigitButton(CalculatorApplet calculator, int digit)
    {
        super(calculator, Integer.toString(digit));
        this.digit = digit;
    }

    public void action()
    {
        calculator.enterDigit(digit);
    }
}
