/*
 * File: EnterButton.java
 * ----------------------
 * Chapter 17, exercise 13.  The ENT button, which pushes the
 * number being entered on the stack (see CalcButton.java).
 */

public class EnterButton extends CalcButton
{
    private static final long serialVersionUID = 1L;

    public EnterButton(CalculatorApplet calculator)
    {
        super(calculator, "ENT");
    }

    public void action()
    {
        calculator.enter();
    }
}
