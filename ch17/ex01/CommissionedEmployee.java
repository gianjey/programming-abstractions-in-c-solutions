/*
 * File: CommissionedEmployee.java
 * -------------------------------
 * Chapter 17, exercise 1.  A commissioned employee is paid a
 * base pay plus a commission proportional to the sales volume.
 * Both figures are stored per employee, because they may differ
 * from one employee to the next.
 */

public class CommissionedEmployee extends Employee
{
    private double basePay;
    private double commissionRate;

    /*
     * Constructor: CommissionedEmployee
     * Usage: e = new CommissionedEmployee(name, basePay, rate);
     * ---------------------------------------------------------
     * Creates a commissioned employee.  The rate is a fraction,
     * so 0.05 means a commission of 5% of the sales volume.
     */

    public CommissionedEmployee(String name, double basePay,
                                double commissionRate)
    {
        super(name);
        this.basePay = basePay;
        this.commissionRate = commissionRate;
    }

    /*
     * Public method: computePay
     * -------------------------
     * Returns the base pay plus the commission on the sales
     * recorded in the timecard.
     */

    public double computePay(Timecard timecard)
    {
        return (basePay + commissionRate * timecard.salesVolume);
    }
}
