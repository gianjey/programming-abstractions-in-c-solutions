/*
 * File: MultiplyButton.java
 * Chapter 17, exercise 13.  The x button, which multiplies
 * (see OperatorButton.java).
 */

public class MultiplyButton extends OperatorButton
{
    private static final long serialVersionUID = 1L;

    public MultiplyButton(CalculatorApplet calculator)
    {
        super(calculator, "x");
    }

    public double apply(double lhs, double rhs)
    {
        return (lhs * rhs);
    }
}
