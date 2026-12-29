/*
 * File: Employee.java
 * -------------------
 * Chapter 17, exercise 1.  Employee is the abstract superclass
 * of the payroll hierarchy.  It stores what every employee has
 * (a name) and declares the computePay method, which each
 * subclass implements in its own way.
 */

public abstract class Employee
{
    private String name;

    /*
     * Protected constructor: Employee
     * -------------------------------
     * Records the name of the employee.  It is protected because
     * only the concrete subclasses are ever constructed.
     */

    protected Employee(String name)
    {
        this.name = name;
    }

    /*
     * Public method: getName
     * Usage: name = employee.getName();
     * ---------------------------------
     * Returns the name of the employee.  All subclasses inherit
     * this method unchanged.
     */

    public String getName()
    {
        return (name);
    }

    /*
     * Abstract method: computePay
     * Usage: pay = employee.computePay(timecard);
     * -------------------------------------------
     * Returns the pay earned in the period described by the
     * timecard.  The rule depends on the kind of employee.
     */

    public abstract double computePay(Timecard timecard);
}
