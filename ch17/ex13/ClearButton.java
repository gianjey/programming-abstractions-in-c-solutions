/*
 * File: ClearButton.java
 * ----------------------
 * Chapter 17, exercise 13.  The C button, which puts the
 * calculator back in its initial state (see CalcButton.java).
 */

public class ClearButton extends CalcButton
{
    private static final long serialVersionUID = 1L;

    public ClearButton(CalculatorApplet calculator)
    {
        super(calculator, "C");
    }

    public void action()
    {
        calculator.clear();
    }
}
