/*
 * File: Timecard.java
 * -------------------
 * Chapter 17, exercise 1.  A Timecard records what an employee
 * did during one pay period: the hours worked and the volume of
 * sales.  Its structure is the one the exercise prescribes.
 */

public class Timecard
{
    public double hoursWorked, salesVolume;

    public Timecard(double hours, double sales)
    {
        hoursWorked = hours;
        salesVolume = sales;
    }
}
