/*
 * File: Reptile.java
 * ------------------
 * Chapter 17, exercise 2.  Intermediate class for the animals
 * with scales.  Reptiles have no common way of travelling, so
 * getTravelMode stays abstract here.
 */

public abstract class Reptile extends Animal
{
    protected Reptile()
    {
        hasScales = true;
    }
}
