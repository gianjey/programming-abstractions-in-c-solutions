# Chapter 17 — Looking Ahead to Java: review questions

1. **The object-oriented paradigm.** A program is seen as a collection of data objects that exhibit particular behavior, rather than as a collection of procedures that operate on data. An object bundles data values with the operations on them into one conceptual entity; objects are instances of classes, which define their common representation and methods; and classes are arranged in a hierarchy in which a subclass inherits the behavior of its superclass and can extend or override it.

2. **First object-oriented language.** SIMULA, designed in 1967 by Ole-Johan Dahl, Bjørn Myhrhaug and Kristen Nygaard.

3. **Announcement of Java.** May 1995.

4. **Innovation that forced the redesign.** The World Wide Web (the explosive growth of the Internet in the early 1990s). Java had been started in 1991 as a language for microprocessors embedded in consumer electronics and was redesigned in 1993 as a tool for interactive, Web-based applications.

5. **Definitions.**
   - *object*: a set of data values and operations that acts as a single conceptual entity.
   - *class*: the set of all objects that share a common representation and set of operations; the template from which objects (its instances) are created.
   - *method*: an operation associated with a class, defined as part of the class; the counterpart of a function exported by an interface.
   - *overloading*: giving the same name to different methods, either in different classes or in one class with different argument structures, the right one being chosen from the object and the number and types of the arguments.
   - *event*: an action generated not by the program but by the user or some external process, such as a mouse click or a key press, to which the program responds.
   - *subclass*: a class derived from another class, whose behavior it inherits and specializes.
   - *superclass*: the class from which a subclass is derived.

6. **Single vs. multiple inheritance.** With single inheritance each class has exactly one superclass; with multiple inheritance a class may inherit behavior from more than one class. Java uses single inheritance (C++ allows multiple inheritance).

7. **Structure of the hierarchy.** A tree. (Multiple inheritance gives a directed acyclic graph instead.) In Java the root of the tree is the class `Object`.

8. **Hashtable and Dictionary.** Every `Hashtable` is a `Dictionary`, and inherits its behavior. The converse does not hold: a `Dictionary` need not be a `Hashtable`.

9. **Hypertext.** Documents that contain interactive links, which let the reader move through the material in a nonlinear way. The word was introduced in 1965 by Ted Nelson.

10. **Where the Web was invented.** At CERN, the European Particle Physics Laboratory in Geneva, where Tim Berners-Lee proposed it in 1989.

11. **Applet.** A small Java program referred to by a Web page, which the browser downloads and runs as it displays that page; it is what allows a page to contain animation or an interactive user interface.

12. **`import java.awt.*`.** It makes all the classes of the package `java.awt` (Java's abstract windowing toolkit) available to the program under their simple names. `HelloApplet` needs it for the class `Graphics`, the type of the argument of `paint`.

13. **Coordinate systems.** In Java distances are measured in pixels and coordinates are integers, the origin is the upper-left corner of the window and y increases downward. In `graphics.h` distances are in inches and are real numbers, the origin is the lower-left corner and y increases upward. In addition, `graphics.h` draws relative to a current pen position (`MovePen`, `DrawLine(dx, dy)`), whereas the methods of `Graphics` take absolute coordinates on every call.

14. **Producing and viewing an applet.**
    The author (1) writes the Java code of the applet; (2) compiles it with a Java compiler into a `.class` file of byte codes for the Java virtual machine; (3) publishes on a Web server an HTML page containing an `applet` tag that refers to the compiled class.
    The user (4) gives the browser the URL of the page; (5) the browser reads the HTML and begins to display the page; (6) on reaching the `applet` tag it downloads the compiled applet over the network; (7) a verifier in the browser checks that the byte codes do not violate the security of the user's system; (8) the Java interpreter in the browser runs the applet, which produces its display in the page.

15. **`public`, `private`, `protected`.** They control the visibility of a variable or method of a class. `public`: available to anyone who imports the class. `private`: accessible only within the defining class. `protected`: an intermediate level, accessible to subclasses and to the other classes of the same package.

16. **Atomic types: four differences from C.**
    1. Java defines the range of every atomic type precisely (an `int` is always 32 bits, floating point follows IEEE 754), while in C sizes vary from machine to machine.
    2. Characters have been expanded: `char` is 16 bits wide and holds Unicode; a separate type `byte` represents an 8-bit value.
    3. There is a built-in type `boolean` with the constants `true` and `false`; integers cannot be used in its place.
    4. Java has no facility for defining enumeration types (integer constants, or subclasses, are used instead).

17. **Declaring and initializing `d`.**

    ```java
    Dimension d = new Dimension();
    d.width = 200;
    d.height = 100;
    ```

18. **Constructor for `Dimension`.**

    ```java
    public class Dimension {
        public int width, height;

        public Dimension(int width, int height)
        {
            this.width = width;
            this.height = height;
        }
    }
    ```

    (Once this constructor exists, `new Dimension()` is no longer available unless a constructor without arguments is declared too.)

19. **`this`.** It refers to the current object, the one on which the method was invoked or which the constructor is initializing. It is mainly used to reach a field that is hidden by a parameter or local variable of the same name, as in `this.width = width`.

20. **Value of `pt`.** `null`. The declaration allocates only room for a reference to a `Point`; no `Point` object exists until one is created with `new`.

21. **Comparing two points.** `if (p1.equals(p2)) . . .` — the method is applied to one object and takes the other as its argument (`equals(p1, p2)` is not Java, and `p1 == p2` would only test whether the two variables refer to the very same object).

22. **Abstract class.** A class that is never constructed in its own right: every object that belongs to it is an instance of one of its subclasses (`Shape`, `Component`). Yes, it can have public methods, both ordinary ones that all its subclasses inherit (`setColor` and `getColor` in `Shape`) and abstract ones that the subclasses must supply (`draw`).

23. **`"4" + 2`.** The string `"42"`: when one operand of `+` is a `String`, the other is converted to a string and the two are concatenated.

24. **`strlib.h` or `string.h`.** `strlib.h`. Like the `String` class it treats a string as an abstract value: operations such as concatenation and substring return new strings and allocate the memory themselves, instead of working on character arrays supplied by the client.

25. **Polymorphic keys.** Keys are declared as `Object`, and the class `Object` itself defines the two methods a hash table needs, `equals` (to compare keys) and `hashCode` (to compute the hash code). Each class overrides them with versions appropriate to its values, so any object can serve as a key.

26. **Object wrappers.** The atomic types (`int`, `float`, `boolean`, ...) are not objects, so their values cannot be stored where an `Object` is required, for example in a `Hashtable` or a `Vector`. A wrapper object such as an `Integer` or a `Float` holds one atomic value and can be stored there; `intValue`, `floatValue` and the like get the value back.

27. **Five methods of `Vector`.** For example `size`, `isEmpty`, `elementAt`, `addElement`, `removeElementAt` (others: `firstElement`, `lastElement`, `insertElementAt`, `removeAllElements`, `indexOf`, `elements`).

28. **GUI.** Pronounced like the word "gooey"; it stands for *graphical user interface*.

29. **Components and containers.** A component is any object that can appear as part of a graphical display (a button, a choice menu, a canvas); components are instances of subclasses of the abstract class `Component`. A container is a component that can contain other components, which are added to it with `add`; `Container` is an abstract subclass of `Component`. Since a container is itself a component, containers can be nested inside containers. An applet is both, being a `Panel`, which is a `Container`.

30. **Result of `action`.** It says whether the method processed the event. `true` means that event processing is complete; `false` makes the Java system pass the event on to the `action` method of the enclosing container (the parent). An applet's `action` normally returns `true`, because nothing above it is under the programmer's control.

31. **Why a separate `DrawCanvas`.** Because the order in which components are drawn is not defined, a `paint` method in the applet itself can interfere with the display of the interactors the applet contains, so an applet with both interactors and its own `paint` behaves unpredictably (it may work in one browser and fail in another). Putting the drawing surface in a separate `Canvas` component divides the work cleanly: the applet holds the interactors and handles `init` and `action`; the canvas does all the painting and handles the mouse, in its own coordinate system.
