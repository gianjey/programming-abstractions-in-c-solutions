/*
 * File: SalariedEmployee.java
 * ---------------------------
 * Chapter 17, exercise 1.  A salaried employee is paid a fixed
 * amount per pay period, whatever the timecard says.
 */

public class SalariedEmployee extends Employee
{
    private double salary;

    /*
     * Constructor: SalariedEmployee
     * Usage: e = new SalariedEmployee(name, salary);
     * ----------------------------------------------
     * Creates a salaried employee with the given pay per period.
     */

    public SalariedEmployee(String name, double salary)
    {
        super(name);
        this.salary = salary;
    }

    /*
     * Public method: computePay
     * -------------------------
     * Returns the fixed salary stored in the object.
     */

    public double computePay(Timecard timecard)
    {
        return (salary);
    }
}
