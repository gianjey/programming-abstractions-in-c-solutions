/*
 * File: Animal.java
 * -----------------
 * Chapter 17, exercise 2.  Animal is the abstract root of a
 * small Linnaeus-style classification.  It records, as public
 * fields, which characteristic features an animal has, and it
 * declares the method that reports how the animal travels.
 *
 * The hierarchy built on it is
 *
 *    Animal
 *       Reptile      (scales)       Alligator, Snake
 *       Bird         (feathers)     Eagle, Ostrich
 *       Mammal       (hair)         Cow
 *          Primate   (thumb)        Ape, Human
 *             Monkey (tail)
 *
 * The intermediate classes set the features their members share
 * and, where most members travel the same way, supply a default
 * travel mode that the exceptions override.
 */

public abstract class Animal
{
    /* Features; all false until a subclass constructor sets them. */

    public boolean hasFeathers;
    public boolean hasScales;
    public boolean hasHair;
    public boolean hasThumb;
    public boolean hasTail;

    /*
     * Protected constructor: Animal
     * -----------------------------
     * Starts with no features at all.  Each level of the
     * hierarchy turns on the ones it is responsible for.
     */

    protected Animal()
    {
        hasFeathers = hasScales = hasHair = false;
        hasThumb = hasTail = false;
    }

    /*
     * Abstract method: getTravelMode
     * Usage: mode = animal.getTravelMode();
     * -------------------------------------
     * Returns a verb such as "walks" or "flies" that says how
     * the animal gets around.
     */

    public abstract String getTravelMode();

    /*
     * Public method: getName
     * Usage: name = animal.getName();
     * -------------------------------
     * Returns the name of the kind of animal, which is simply
     * the name of its class.
     */

    public String getName()
    {
        return (getClass().getName());
    }

    /*
     * Public method: toString
     * -----------------------
     * Describes the animal: its name, its features and its
     * travel mode.
     */

    public String toString()
    {
        String features = "";

        if (hasFeathers) features += " feathers";
        if (hasScales) features += " scales";
        if (hasHair) features += " hair";
        if (hasThumb) features += " thumb";
        if (hasTail) features += " tail";
        if (features.length() == 0) features = " (none)";
        return (getName() + ": features =" + features
                + "; it " + getTravelMode());
    }
}
