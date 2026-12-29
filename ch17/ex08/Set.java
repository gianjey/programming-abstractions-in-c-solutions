/*
 * File: Set.java
 * --------------
 * Chapter 17, exercise 8.  This class implements a set of
 * objects with the operations listed in Table 17-7 of the book.
 *
 * A Set is not a subclass of Hashtable -- operations such as
 * put and get have no meaning for a set -- but it contains a
 * Hashtable, which does the real work.  Each element of the set
 * is a key of the table; the value stored with it is irrelevant
 * (the element itself is used).  As a consequence the elements
 * can be objects of any class that defines equals and hashCode,
 * which is true of String and of the wrapper classes, and null
 * cannot be an element.
 *
 * Elements are of class Object, as in the Java of the book.
 * The binary operations (union, intersect, difference) return a
 * new set and leave both operands unchanged.
 */

import java.util.Enumeration;
import java.util.Hashtable;

public class Set
{
    private Hashtable<Object, Object> table;

    /*
     * Constructor: Set
     * Usage: s = new Set();
     * ---------------------
     * Creates an empty set.
     */

    public Set()
    {
        table = new Hashtable<Object, Object>();
    }

    /*
     * Public methods: size, isEmpty
     * Usage: n = s.size();
     *        if (s.isEmpty()) . . .
     * -----------------------------
     * Return the number of elements in the set and whether that
     * number is zero.
     */

    public int size()
    {
        return (table.size());
    }

    public boolean isEmpty()
    {
        return (table.isEmpty());
    }

    /*
     * Public methods: addElement, removeElement
     * Usage: s.addElement(e);
     *        s.removeElement(e);
     * -----------------------------------------
     * Add the element e to the set or remove it.  Adding an
     * element that is already present and removing one that is
     * absent leave the set unchanged.
     */

    public void addElement(Object e)
    {
        table.put(e, e);
    }

    public void removeElement(Object e)
    {
        table.remove(e);
    }

    /*
     * Public method: contains
     * Usage: if (s.contains(e)) . . .
     * -------------------------------
     * Returns true if e is an element of the set.
     */

    public boolean contains(Object e)
    {
        return (table.containsKey(e));
    }

    /*
     * Public method: subsetOf
     * Usage: if (s1.subsetOf(s2)) . . .
     * ---------------------------------
     * Returns true if every element of this set is also an
     * element of s2.  A set is a subset of itself, and the empty
     * set is a subset of every set.
     */

    public boolean subsetOf(Set s2)
    {
        Enumeration<Object> e = elements();

        while (e.hasMoreElements()) {
            if (!s2.contains(e.nextElement())) return (false);
        }
        return (true);
    }

    /*
     * Public methods: union, intersect, difference
     * Usage: s3 = s1.union(s2);
     *        s3 = s1.intersect(s2);
     *        s3 = s1.difference(s2);
     * --------------------------------------------
     * Return a new set containing, respectively, the elements
     * that are in either set, the elements that are in both
     * sets, and the elements of this set that are not in s2.
     */

    public Set union(Set s2)
    {
        Set result = new Set();

        result.addAll(this);
        result.addAll(s2);
        return (result);
    }

    public Set intersect(Set s2)
    {
        Set result = new Set();
        Enumeration<Object> e = elements();

        while (e.hasMoreElements()) {
            Object obj = e.nextElement();
            if (s2.contains(obj)) result.addElement(obj);
        }
        return (result);
    }

    public Set difference(Set s2)
    {
        Set result = new Set();
        Enumeration<Object> e = elements();

        while (e.hasMoreElements()) {
            Object obj = e.nextElement();
            if (!s2.contains(obj)) result.addElement(obj);
        }
        return (result);
    }

    /*
     * Public method: elements
     * Usage: for (Enumeration<Object> e = s.elements();
     *             e.hasMoreElements(); ) {
     *            Object obj = e.nextElement();
     *            . . .
     *        }
     * -------------------------------------------------
     * Returns an Enumeration that delivers every element of the
     * set once, in no particular order.  The set must not be
     * changed while the enumeration is in use.
     */

    public Enumeration<Object> elements()
    {
        return (table.keys());
    }

    /*
     * Public methods: equals, hashCode
     * --------------------------------
     * Two sets are equal if they have the same elements, that
     * is, if they have the same size and one is a subset of the
     * other.  The hash code is the sum of those of the elements,
     * which does not depend on the order of enumeration.  These
     * two methods go beyond the table in the book; they make it
     * possible to compare sets and to build sets of sets.
     */

    public boolean equals(Object obj)
    {
        if (obj instanceof Set) {
            Set s2 = (Set) obj;
            return (size() == s2.size() && subsetOf(s2));
        } else {
            return (false);
        }
    }

    public int hashCode()
    {
        int sum = 0;
        Enumeration<Object> e = elements();

        while (e.hasMoreElements()) {
            sum += e.nextElement().hashCode();
        }
        return (sum);
    }

    /*
     * Private method: addAll
     * ----------------------
     * Adds every element of the set s to this set.
     */

    private void addAll(Set s)
    {
        Enumeration<Object> e = s.elements();

        while (e.hasMoreElements()) {
            addElement(e.nextElement());
        }
    }
}
