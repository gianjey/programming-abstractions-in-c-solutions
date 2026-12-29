/*
 * File: HourlyEmployee.java
 * -------------------------
 * Chapter 17, exercise 1.  An hourly employee is paid a wage
 * for each regular hour and one and a half times that wage for
 * each hour beyond OvertimeLimit.
 */

public class HourlyEmployee extends Employee
{
    /*
     * Constant: OvertimeLimit
     * -----------------------
     * Number of hours in a pay period that are paid at the
     * regular rate.  The name is the one used in the exercise.
     */

    public static final double OvertimeLimit = 40.0;

    private static final double OvertimeFactor = 1.5;

    private double hourlyWage;

    /*
     * Constructor: HourlyEmployee
     * Usage: e = new HourlyEmployee(name, hourlyWage);
     * ------------------------------------------------
     * Creates an hourly employee with the given wage per hour.
     */

    public HourlyEmployee(String name, double hourlyWage)
    {
        super(name);
        this.hourlyWage = hourlyWage;
    }

    /*
     * Public method: computePay
     * -------------------------
     * Pays the hours up to OvertimeLimit at the regular wage and
     * the remaining ones at time-and-a-half.
     */

    public double computePay(Timecard timecard)
    {
        double hours, regular, overtime;

        hours = timecard.hoursWorked;
        regular = Math.min(hours, OvertimeLimit);
        overtime = Math.max(hours - OvertimeLimit, 0);
        return (hourlyWage * regular
                + OvertimeFactor * hourlyWage * overtime);
    }
}
