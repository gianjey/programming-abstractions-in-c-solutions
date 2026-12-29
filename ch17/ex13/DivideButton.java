/*
 * File: DivideButton.java
 * Chapter 17, exercise 13.  The / button, which divides
 * (see OperatorButton.java).
 */

public class DivideButton extends OperatorButton
{
    private static final long serialVersionUID = 1L;

    public DivideButton(CalculatorApplet calculator)
    {
        super(calculator, "/");
    }

    public double apply(double lhs, double rhs)
    {
        return (lhs / rhs);
    }
}
