/*
 * File: Mammal.java
 * -----------------
 * Chapter 17, exercise 2.  Intermediate class for the animals
 * with hair.  A mammal walks unless its class says otherwise.
 */

public abstract class Mammal extends Animal
{
    protected Mammal()
    {
        hasHair = true;
    }

    public String getTravelMode()
    {
        return ("walks");
    }
}
