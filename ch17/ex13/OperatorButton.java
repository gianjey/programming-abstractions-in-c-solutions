/*
 * File: OperatorButton.java
 * -------------------------
 * Chapter 17, exercise 13.  OperatorButton is the abstract
 * class of the four arithmetic buttons (see CalcButton.java).
 * What they have in common is the action: ask the calculator to
 * replace the two values on top of its stack with the result of
 * this button's operation.  What differs is the operation
 * itself, which each subclass defines in its apply method; the
 * calculator calls it back with the two operands.
 */

public abstract class OperatorButton extends CalcButton
{
    private static final long serialVersionUID = 1L;

    protected OperatorButton(CalculatorApplet calculator, String label)
    {
        super(calculator, label);
    }

    public void action()
    {
        calculator.applyOperator(this);
    }

    /*
     * Abstract method: apply
     * Usage: result = button.apply(lhs, rhs);
     * ---------------------------------------
     * Returns the result of the operation on the left operand
     * lhs (the value entered first) and the right operand rhs.
     */

    public abstract double apply(double lhs, double rhs);
}
