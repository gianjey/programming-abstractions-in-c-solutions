/*
 * File: Rational.java
 * -------------------
 * Chapter 17, exercise 4.  The Rational class implements
 * rational numbers (fractions) and the basic operations on
 * them.  A value is stored as a pair of long integers, the
 * numerator and the denominator, which are private.
 *
 * Rational objects are immutable: the arithmetic methods return
 * new objects and never change their operands.  Every value is
 * kept in lowest terms with a positive denominator, so that
 * each number has exactly one representation; 2/4, 1/2 and
 * -1/-2 are all stored, and printed, as 1/2.
 */

public class Rational
{
    private long num;
    private long den;

    /*
     * Constructors: Rational
     * Usage: r = new Rational();
     *        r = new Rational(n);
     *        r = new Rational(n, d);
     * ------------------------------
     * The two-argument form creates the rational n/d.  If the
     * denominator is left out it is 1; if the numerator is left
     * out as well the value is 0.  A zero denominator is an
     * error and raises an ArithmeticException.
     */

    public Rational()
    {
        this(0, 1);
    }

    public Rational(long n)
    {
        this(n, 1);
    }

    public Rational(long n, long d)
    {
        long g;

        if (d == 0) {
            throw new ArithmeticException("Rational: zero denominator");
        }
        g = gcd(Math.abs(n), Math.abs(d));
        if (d < 0) g = -g;
        num = n / g;
        den = d / g;
    }

    /*
     * Public methods: add, sub, mul, div
     * Usage: r3 = r1.add(r2);
     * --------------------------------
     * Each method returns a new rational number that is the
     * result of the operation on this number and r2, computed
     * with the usual rules for fractions.  Dividing by zero
     * raises an ArithmeticException.
     */

    public Rational add(Rational r2)
    {
        return (new Rational(num * r2.den + r2.num * den, den * r2.den));
    }

    public Rational sub(Rational r2)
    {
        return (new Rational(num * r2.den - r2.num * den, den * r2.den));
    }

    public Rational mul(Rational r2)
    {
        return (new Rational(num * r2.num, den * r2.den));
    }

    public Rational div(Rational r2)
    {
        if (r2.num == 0) {
            throw new ArithmeticException("Rational: division by zero");
        }
        return (new Rational(num * r2.den, den * r2.num));
    }

    /*
     * Public method: equals
     * Usage: if (r1.equals(r2)) . . .
     * -------------------------------
     * Returns true if the argument is a Rational with the same
     * value.  Because values are stored in lowest terms, two
     * equal numbers have identical fields.  As in the Point
     * class of the chapter, the parameter is an Object, and an
     * object of any other class is simply not equal.
     */

    public boolean equals(Object obj)
    {
        if (obj instanceof Rational) {
            Rational r2 = (Rational) obj;
            return (num == r2.num && den == r2.den);
        } else {
            return (false);
        }
    }

    /*
     * Public method: hashCode
     * -----------------------
     * Redefined together with equals, so that equal numbers have
     * equal hash codes and a Rational can be a Hashtable key.
     */

    public int hashCode()
    {
        return (Long.hashCode(num) * 31 + Long.hashCode(den));
    }

    /*
     * Public method: compareTo
     * Usage: if (r1.compareTo(r2) < 0) . . .
     * --------------------------------------
     * Returns a negative integer, zero or a positive integer
     * according to whether this number is less than, equal to
     * or greater than r2.  With positive denominators,
     * n1/d1 < n2/d2 exactly when n1*d2 < n2*d1.
     */

    public int compareTo(Rational r2)
    {
        long left = num * r2.den;
        long right = r2.num * den;

        if (left < right) return (-1);
        if (left > right) return (1);
        return (0);
    }

    /*
     * Public method: toString
     * Usage: str = r.toString();
     * --------------------------
     * Returns the number in the form num/den.
     */

    public String toString()
    {
        return (num + "/" + den);
    }

    /*
     * Private method: gcd
     * -------------------
     * Returns the greatest common divisor of two nonnegative
     * numbers that are not both zero, by Euclid's algorithm.
     */

    private static long gcd(long x, long y)
    {
        while (y != 0) {
            long r = x % y;
            x = y;
            y = r;
        }
        return (x);
    }
}
