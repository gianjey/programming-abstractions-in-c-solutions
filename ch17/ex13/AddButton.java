/*
 * File: AddButton.java
 * Chapter 17, exercise 13.  The + button, which adds
 * (see OperatorButton.java).
 */

public class AddButton extends OperatorButton
{
    private static final long serialVersionUID = 1L;

    public AddButton(CalculatorApplet calculator)
    {
        super(calculator, "+");
    }

    public double apply(double lhs, double rhs)
    {
        return (lhs + rhs);
    }
}
