/*
 * File: PayrollTest.java
 * ----------------------
 * Chapter 17, exercise 1.  Test program for the Employee
 * hierarchy.  It builds a small payroll containing the three
 * kinds of employee, prints the pay of each one through the
 * common Employee interface and checks the results.
 */

public class PayrollTest
{
    private static int failures = 0;

    public static void main(String[] args)
    {
        Employee[] staff = {
            new SalariedEmployee("Ada", 2500.00),
            new CommissionedEmployee("Blaise", 800.00, 0.05),
            new CommissionedEmployee("Charles", 500.00, 0.10),
            new HourlyEmployee("Dennis", 20.00)
        };
        Timecard card = new Timecard(45, 12000);
        double[] expected = { 2500.00, 1400.00, 1700.00, 950.00 };

        for (int i = 0; i < staff.length; i++) {
            double pay = staff[i].computePay(card);
            System.out.println(staff[i].getName() + ": " + pay);
            check(staff[i].getName(), pay, expected[i]);
        }

        Employee hourly = new HourlyEmployee("Edsger", 10.00);
        check("no hours", hourly.computePay(new Timecard(0, 0)), 0);
        check("under the limit",
              hourly.computePay(new Timecard(30, 0)), 300);
        check("exactly at the limit",
              hourly.computePay(new Timecard(40, 0)), 400);
        check("one hour over",
              hourly.computePay(new Timecard(41, 0)), 415);
        check("sales ignored for hourly",
              hourly.computePay(new Timecard(10, 99999)), 100);
        check("no sales",
              staff[1].computePay(new Timecard(40, 0)), 800);

        if (failures == 0) {
            System.out.println("All payroll tests passed.");
        } else {
            System.out.println(failures + " payroll test(s) FAILED.");
            System.exit(1);
        }
    }

    private static void check(String what, double actual, double expected)
    {
        if (Math.abs(actual - expected) > 1e-9) {
            failures++;
            System.out.println("FAILED " + what + ": got " + actual
                               + ", expected " + expected);
        }
    }
}
