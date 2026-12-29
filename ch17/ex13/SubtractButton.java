/*
 * File: SubtractButton.java
 * Chapter 17, exercise 13.  The - button, which subtracts
 * (see OperatorButton.java).
 */

public class SubtractButton extends OperatorButton
{
    private static final long serialVersionUID = 1L;

    public SubtractButton(CalculatorApplet calculator)
    {
        super(calculator, "-");
    }

    public double apply(double lhs, double rhs)
    {
        return (lhs - rhs);
    }
}
