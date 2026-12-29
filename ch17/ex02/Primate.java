/*
 * File: Primate.java
 * ------------------
 * Chapter 17, exercise 2.  Intermediate class for the mammals
 * with an opposable thumb.  A primate climbs unless its class
 * says otherwise.
 */

public abstract class Primate extends Mammal
{
    protected Primate()
    {
        hasThumb = true;
    }

    public String getTravelMode()
    {
        return ("climbs");
    }
}
