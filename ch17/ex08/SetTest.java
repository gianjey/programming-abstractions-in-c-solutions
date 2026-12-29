/*
 * File: SetTest.java
 * ------------------
 * Chapter 17, exercise 8.  Test program for the Set class.
 * Because a set has no order, each set is printed with its
 * elements sorted.
 */

import java.util.Arrays;
import java.util.Enumeration;

public class SetTest
{
    private static int failures = 0;

    public static void main(String[] args)
    {
        Set empty = new Set();
        Set a = makeSet("1 2 3 4");
        Set b = makeSet("3 4 5");

        check("new set is empty", empty.isEmpty() && empty.size() == 0);
        check("A = {1 2 3 4}", show(a).equals("{1 2 3 4}"));
        check("B = {3 4 5}", show(b).equals("{3 4 5}"));
        check("A has 4 elements", a.size() == 4 && !a.isEmpty());

        /* contains, addElement, removeElement */
        check("A contains 3", a.contains("3"));
        check("A does not contain 5", !a.contains("5"));
        Set c = makeSet("x y");
        c.addElement("x");
        check("adding a duplicate changes nothing", c.size() == 2);
        c.addElement("z");
        check("adding z", show(c).equals("{x y z}"));
        c.removeElement("y");
        check("removing y", show(c).equals("{x z}") && !c.contains("y"));
        c.removeElement("not there");
        check("removing an absent element changes nothing", c.size() == 2);
        c.removeElement("x");
        c.removeElement("z");
        check("removing everything leaves an empty set", c.isEmpty());

        /* union, intersect, difference */
        check("A union B = {1 2 3 4 5}", show(a.union(b)).equals("{1 2 3 4 5}"));
        check("A intersect B = {3 4}", show(a.intersect(b)).equals("{3 4}"));
        check("A difference B = {1 2}", show(a.difference(b)).equals("{1 2}"));
        check("B difference A = {5}", show(b.difference(a)).equals("{5}"));
        check("A union {} = A", a.union(empty).equals(a));
        check("A intersect {} = {}", a.intersect(empty).isEmpty());
        check("A difference A = {}", a.difference(a).isEmpty());
        check("operands are unchanged",
              show(a).equals("{1 2 3 4}") && show(b).equals("{3 4 5}"));
        Set u = a.union(b);
        u.addElement("9");
        check("the result is a separate set", !a.contains("9"));

        /* subsetOf */
        check("{3 4} subset of A", makeSet("3 4").subsetOf(a));
        check("A subset of A", a.subsetOf(a));
        check("{} subset of A", empty.subsetOf(a));
        check("B not subset of A", !b.subsetOf(a));
        check("A not subset of {3 4}", !a.subsetOf(makeSet("3 4")));
        check("{} subset of {}", empty.subsetOf(new Set()));

        /* elements */
        int count = 0;
        Set seen = new Set();
        for (Enumeration<Object> e = a.elements(); e.hasMoreElements(); ) {
            seen.addElement(e.nextElement());
            count++;
        }
        check("elements() visits each element once",
              count == 4 && seen.equals(a));
        check("elements() of the empty set", !empty.elements().hasMoreElements());

        /* Elements of other classes, and sets of sets. */
        Set numbers = new Set();
        for (int i = 0; i < 100; i++) {
            numbers.addElement(Integer.valueOf(i % 10));
        }
        check("100 additions of 10 distinct integers",
              numbers.size() == 10 && numbers.contains(Integer.valueOf(7))
              && !numbers.contains("7"));
        Set sets = new Set();
        sets.addElement(makeSet("1 2"));
        sets.addElement(makeSet("2 1"));
        check("a set of sets recognizes equal sets",
              sets.size() == 1 && sets.contains(makeSet("1 2")));

        if (failures == 0) {
            System.out.println("All set tests passed.");
        } else {
            System.out.println(failures + " set test(s) FAILED.");
            System.exit(1);
        }
    }

    /* Creates a set of strings from a list of words separated by spaces. */

    private static Set makeSet(String words)
    {
        Set s = new Set();

        for (String word : words.split(" ")) {
            s.addElement(word);
        }
        return (s);
    }

    /* Returns the elements of s in sorted order, enclosed in braces. */

    private static String show(Set s)
    {
        String[] names = new String[s.size()];
        int n = 0;

        for (Enumeration<Object> e = s.elements(); e.hasMoreElements(); ) {
            names[n++] = e.nextElement().toString();
        }
        Arrays.sort(names);
        return ("{" + String.join(" ", names) + "}");
    }

    private static void check(String what, boolean ok)
    {
        System.out.println((ok ? "ok " : "FAILED ") + what);
        if (!ok) failures++;
    }
}
