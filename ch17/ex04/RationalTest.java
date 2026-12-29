/*
 * File: RationalTest.java
 * -----------------------
 * Chapter 17, exercise 4.  Test program for the Rational class.
 */

public class RationalTest
{
    private static int failures = 0;

    public static void main(String[] args)
    {
        Rational half = new Rational(1, 2);
        Rational third = new Rational(1, 3);
        Rational sixth = new Rational(1, 6);

        /* Constructors */
        check("Rational()", new Rational(), "0/1");
        check("Rational(5)", new Rational(5), "5/1");
        check("Rational(1, 2)", half, "1/2");
        check("Rational(2, 4)", new Rational(2, 4), "1/2");
        check("Rational(-1, -2)", new Rational(-1, -2), "1/2");
        check("Rational(3, -6)", new Rational(3, -6), "-1/2");
        check("Rational(0, -7)", new Rational(0, -7), "0/1");

        /* Arithmetic */
        check("1/2 + 1/3", half.add(third), "5/6");
        check("1/2 - 1/3", half.sub(third), "1/6");
        check("1/3 - 1/2", third.sub(half), "-1/6");
        check("1/2 * 1/3", half.mul(third), "1/6");
        check("1/2 / 1/3", half.div(third), "3/2");
        check("1/2 + 1/3 + 1/6", half.add(third).add(sixth), "1/1");
        check("1/2 / -1/3", half.div(new Rational(-1, 3)), "-3/2");
        check("0 * 1/2", new Rational().mul(half), "0/1");
        check("operands unchanged", half, "1/2");

        /* equals and compareTo */
        checkTrue("2/4 equals 1/2", new Rational(2, 4).equals(half));
        checkTrue("1/2 not equals 1/3", !half.equals(third));
        checkTrue("1/2 not equals a string", !half.equals("1/2"));
        checkTrue("1/2 not equals null", !half.equals(null));
        checkTrue("equal values, equal hash codes",
                  new Rational(2, 4).hashCode() == half.hashCode());
        checkTrue("1/3 < 1/2", third.compareTo(half) < 0);
        checkTrue("1/2 > 1/3", half.compareTo(third) > 0);
        checkTrue("1/2 == 3/6", half.compareTo(new Rational(3, 6)) == 0);
        checkTrue("-1/2 < 1/3",
                  new Rational(-1, 2).compareTo(third) < 0);
        checkTrue("-1/2 < -1/3",
                  new Rational(-1, 2).compareTo(new Rational(-1, 3)) < 0);

        /* Errors */
        try {
            new Rational(1, 0);
            checkTrue("zero denominator rejected", false);
        } catch (ArithmeticException ex) {
            System.out.println("Rational(1, 0) -> " + ex.getMessage());
        }
        try {
            half.div(new Rational());
            checkTrue("division by zero rejected", false);
        } catch (ArithmeticException ex) {
            System.out.println("1/2 / 0 -> " + ex.getMessage());
        }

        if (failures == 0) {
            System.out.println("All rational tests passed.");
        } else {
            System.out.println(failures + " rational test(s) FAILED.");
            System.exit(1);
        }
    }

    private static void check(String what, Rational r, String expected)
    {
        System.out.println(what + " = " + r);
        if (!r.toString().equals(expected)) {
            failures++;
            System.out.println("FAILED: expected " + expected);
        }
    }

    private static void checkTrue(String what, boolean ok)
    {
        System.out.println(what + ": " + (ok ? "ok" : "FAILED"));
        if (!ok) failures++;
    }
}
