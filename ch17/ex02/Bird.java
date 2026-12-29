/*
 * File: Bird.java
 * ---------------
 * Chapter 17, exercise 2.  Intermediate class for the animals
 * with feathers.  A bird flies unless its class says otherwise.
 */

public abstract class Bird extends Animal
{
    protected Bird()
    {
        hasFeathers = true;
    }

    public String getTravelMode()
    {
        return ("flies");
    }
}
