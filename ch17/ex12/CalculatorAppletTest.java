/*
 * File: CalculatorAppletTest.java
 * -------------------------------
 * Chapter 17, exercise 12.  Test for the calculator that opens
 * no window.
 *
 * Part 1 works on a calculator whose buttons have not been
 * created: it calls buttonPressed with sequences of labels and
 * compares what the display shows after each sequence.  It
 * also paints the display on an off-screen image.
 *
 * Part 2 needs a graphical environment (buttons cannot be
 * created without one) and is skipped in headless mode.  It
 * builds the whole user interface with init, without showing
 * it, checks the arrangement of the keypad and clicks the
 * buttons by sending them action events.
 */

import java.awt.Button;
import java.awt.Color;
import java.awt.Component;
import java.awt.Container;
import java.awt.Graphics;
import java.awt.GraphicsEnvironment;
import java.awt.GridLayout;
import java.awt.event.ActionEvent;
import java.awt.image.BufferedImage;

public class CalculatorAppletTest
{
    private static int failures = 0;

    public static void main(String[] args)
    {
        testLogic();
        testFormat();
        testDisplay();
        if (GraphicsEnvironment.isHeadless()) {
            System.out.println("Headless mode: applet construction test "
                               + "skipped.");
        } else {
            testApplet();
        }
        if (failures == 0) {
            System.out.println("All calculator tests passed.");
            System.exit(0);
        } else {
            System.out.println(failures + " calculator test(s) FAILED.");
            System.exit(1);
        }
    }

    private static void testLogic()
    {
        System.out.println("Key sequences (new calculator each time)");
        run("", "0");
        run("7", "7");
        run("1 2 3", "123");
        run("0 0 7", "7");
        run("0", "0");
        run("3 ENT 4 +", "7");
        run("3 ENT 4", "4");
        run("3 ENT", "3");
        run("1 0 ENT 4 -", "6");
        run("4 ENT 1 0 -", "-6");
        run("6 ENT 7 x", "42");
        run("8 ENT 2 /", "4");
        run("1 ENT 4 /", "0.25");
        run("1 ENT 3 /", "0.333333333333");
        run("1 ENT 1 0 / 3 x", "0.3");
        run("2 ENT 3 /  3 x", "2");
        /* (1 + 2) x (3 + 4) = 21: the stack holds pending operands. */
        run("1 ENT 2 + 3 ENT 4 + x", "21");
        /* 50 - (2 x (3 + 4)) with three operands stacked up. */
        run("5 0 ENT 2 ENT 3 ENT 4 + x -", "36");
        /* After an operator a digit begins a new number. */
        run("3 ENT 4 + 5", "5");
        run("3 ENT 4 + 5 x", "35");
        run("3 ENT 4 + 5 ENT 2 - x", "21");
        /* ENT is optional before an operator, harmless when repeated. */
        run("9 ENT ENT 3 /", "3");
        run("3 ENT 4 + ENT 1 +", "8");
        /* Errors. */
        run("+", "Error");
        run("5 +", "Error");
        run("5 ENT +", "Error");
        run("5 ENT 0 /", "Error");
        run("0 ENT 0 /", "Error");
        run("1 ENT 2 + +", "Error");
        run("5 ENT 0 / 2 ENT 3 +", "5");
        run("5 ENT 0 / 7", "7");
        /* Clear. */
        run("3 ENT 4 C", "0");
        run("3 ENT 4 C 2 ENT 5 +", "7");
        run("3 ENT 4 C +", "Error");
        /* Long numbers: at most 12 digits are accepted. */
        run("1 2 3 4 5 6 7 8 9 0 1 2 3 4", "123456789012");
        run("9 9 9 9 9 9 ENT 9 9 9 9 9 9 x", "999998000001");
        run("9 9 9 9 9 9 9 9 9 ENT 9 9 9 9 9 9 9 9 9 x", "1.000000e+18");

        CalculatorApplet calc = new CalculatorApplet();
        press(calc, "1 ENT 2 ENT 3 ENT");
        check("three numbers entered: stack depth 3", calc.getStackDepth() == 3);
        press(calc, "+");
        check("after an operator: depth 2", calc.getStackDepth() == 2);
        press(calc, "C");
        check("after C: depth 0", calc.getStackDepth() == 0);
    }

    private static void testFormat()
    {
        System.out.println("Number format");
        format(0.0, "0");
        format(-0.0, "0");
        format(42.0, "42");
        format(-17.0, "-17");
        format(0.1 + 0.2, "0.3");
        format(2.5, "2.5");
        format(1.0 / 3.0, "0.333333333333");
        format(-2.0 / 3.0, "-0.666666666667");
        format(1e11, "100000000000");
        format(1.5e20, "1.500000e+20");
        format(1e-7, "0.0000001");
        format(1.0 / 3e9, "3.333333e-10");
    }

    private static void format(double value, String expected)
    {
        String actual = CalculatorApplet.formatNumber(value);

        check(value + " is shown as " + actual, actual.equals(expected));
    }

    /* Paints the display and checks frame, justification and background. */

    private static void testDisplay()
    {
        CalcDisplay display = new CalcDisplay();
        BufferedImage image =
            new BufferedImage(200, 32, BufferedImage.TYPE_INT_RGB);
        Graphics g = image.getGraphics();
        int minX = 200, maxX = -1;

        System.out.println("Display");
        check("a new display shows 0", display.getText().equals("0"));
        display.setSize(200, 32);
        display.setText("12345");
        g.setColor(Color.gray);
        g.fillRect(0, 0, 200, 32);
        display.paint(g);
        g.dispose();
        for (int y = 2; y < 30; y++) {
            for (int x = 2; x < 198; x++) {
                if ((image.getRGB(x, y) & 0xFFFFFF) != 0xFFFFFF) {
                    minX = Math.min(minX, x);
                    maxX = Math.max(maxX, x);
                }
            }
        }
        System.out.println("  text occupies x " + minX + ".." + maxX
                           + " of 0..199");
        check("frame is black", (image.getRGB(0, 16) & 0xFFFFFF) == 0
              && (image.getRGB(199, 16) & 0xFFFFFF) == 0
              && (image.getRGB(100, 0) & 0xFFFFFF) == 0
              && (image.getRGB(100, 31) & 0xFFFFFF) == 0);
        check("inside is white", (image.getRGB(20, 16) & 0xFFFFFF) == 0xFFFFFF);
        check("text is right-justified", maxX >= 186 && maxX <= 192
              && minX > 120);
    }

    /* The complete user interface (not shown), driven through events. */

    private static void testApplet()
    {
        CalculatorApplet calc = new CalculatorApplet();
        Container keypad;
        String labels = "";

        System.out.println("Applet");
        calc.init();
        check("the display is the first component",
              calc.getComponent(0) == calc.getDisplay());
        keypad = (Container) calc.getComponent(1);
        check("the keypad is a 4x4 grid",
              keypad.getLayout() instanceof GridLayout
              && ((GridLayout) keypad.getLayout()).getRows() == 4
              && ((GridLayout) keypad.getLayout()).getColumns() == 4);
        for (Component c : keypad.getComponents()) {
            labels += ((Button) c).getLabel() + " ";
        }
        System.out.println("  buttons: " + labels);
        check("16 buttons in the order of the figure",
              labels.equals("7 8 9 + 4 5 6 - 1 2 3 x 0 C ENT / "));
        click(keypad, "1 2 ENT 3 0 +");
        check("clicking 1 2 ENT 3 0 + shows 42",
              calc.getDisplayText().equals("42"));
        click(keypad, "4");
        check("then 4 shows 4", calc.getDisplayText().equals("4"));
        click(keypad, "/");
        check("then / shows 10.5", calc.getDisplayText().equals("10.5"));
        click(keypad, "C");
        check("then C shows 0", calc.getDisplayText().equals("0")
              && calc.getStackDepth() == 0);
        click(keypad, "0 1 2 3 4 5 6 7 8 9");
        check("every digit button works",
              calc.getDisplayText().equals("123456789"));
        click(keypad, "ENT 9 - 1 0 x");
        check("- and x buttons",
              calc.getDisplayText().equals("1234567800"));
    }

    /* ----- Helpers ----- */

    private static void run(String keys, String expected)
    {
        CalculatorApplet calc = new CalculatorApplet();

        press(calc, keys);
        System.out.println("  " + keys + "  ->  " + calc.getDisplayText());
        if (!calc.getDisplayText().equals(expected)) {
            failures++;
            System.out.println("  FAILED: expected " + expected);
        }
    }

    private static void press(CalculatorApplet calc, String keys)
    {
        for (String key : keys.trim().split(" +")) {
            if (key.length() > 0) calc.buttonPressed(key);
        }
    }

    /* Sends to each named button the event that a click would produce. */

    private static void click(Container keypad, String keys)
    {
        for (String key : keys.split(" ")) {
            for (Component c : keypad.getComponents()) {
                Button b = (Button) c;
                if (b.getLabel().equals(key)) {
                    b.dispatchEvent(
                        new ActionEvent(b, ActionEvent.ACTION_PERFORMED,
                                        b.getActionCommand()));
                }
            }
        }
    }

    private static void check(String what, boolean ok)
    {
        System.out.println("  " + (ok ? "ok " : "FAILED ") + what);
        if (!ok) failures++;
    }
}
