/*
 * File: AnimalTest.java
 * ---------------------
 * Chapter 17, exercise 2.  Test program for the Animal
 * hierarchy.  It creates one animal of each kind, prints its
 * description and checks features and travel mode against the
 * table in the exercise.
 */

public class AnimalTest
{
    private static int failures = 0;

    public static void main(String[] args)
    {
        /*           animal           feath. scales hair   thumb  tail   travel */
        check(new Alligator(), false, true,  false, false, false, "swims");
        check(new Snake(),     false, true,  false, false, false, "slithers");
        check(new Ostrich(),   true,  false, false, false, false, "walks");
        check(new Eagle(),     true,  false, false, false, false, "flies");
        check(new Cow(),       false, false, true,  false, false, "walks");
        check(new Monkey(),    false, false, true,  true,  true,  "climbs");
        check(new Ape(),       false, false, true,  true,  false, "climbs");
        check(new Human(),     false, false, true,  true,  false, "drives");

        Animal a = new Human();
        if (!(a instanceof Primate) || !(a instanceof Mammal)) {
            failures++;
            System.out.println("FAILED: a Human must be a Primate and a Mammal");
        }
        if (failures == 0) {
            System.out.println("All animal tests passed.");
        } else {
            System.out.println(failures + " animal test(s) FAILED.");
            System.exit(1);
        }
    }

    private static void check(Animal a, boolean feathers, boolean scales,
                              boolean hair, boolean thumb, boolean tail,
                              String travel)
    {
        System.out.println(a);
        if (a.hasFeathers != feathers || a.hasScales != scales
            || a.hasHair != hair || a.hasThumb != thumb
            || a.hasTail != tail || !a.getTravelMode().equals(travel)) {
            failures++;
            System.out.println("FAILED: " + a.getName());
        }
    }
}
