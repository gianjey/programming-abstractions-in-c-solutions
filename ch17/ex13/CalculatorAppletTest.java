/*
 * File: CalculatorAppletTest.java
 * -------------------------------
 * Chapter 17, exercise 13.  Test for the object-oriented
 * calculator that opens no window.
 *
 * In this version the behavior lives in the buttons, and
 * buttons cannot be created without a graphical environment.
 * In headless mode, therefore, only the parts that need no
 * button are tested: digit entry, ENT, C, the number format
 * and the painting of the display.
 *
 * With a graphical environment the test builds the whole user
 * interface with init, without showing it, checks the class of
 * every button and then clicks buttons by sending them action
 * events -- the complete path from the click to the display.
 * The key sequences and the expected results are those of the
 * test of exercise 12, since the two calculators must behave
 * in the same way.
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
        testWithoutButtons();
        testFormat();
        testDisplay();
        if (GraphicsEnvironment.isHeadless()) {
            System.out.println("Headless mode: the tests that click buttons "
                               + "were skipped.");
        } else {
            testApplet();
            testLogic();
        }
        if (failures == 0) {
            System.out.println("All calculator tests passed.");
            System.exit(0);
        } else {
            System.out.println(failures + " calculator test(s) FAILED.");
            System.exit(1);
        }
    }

    /* What can be tested without creating any button. */

    private static void testWithoutButtons()
    {
        CalculatorApplet calc = new CalculatorApplet();

        System.out.println("State methods that need no button");
        check("a new calculator shows 0", calc.getDisplayText().equals("0"));
        calc.enterDigit(0);
        calc.enterDigit(4);
        calc.enterDigit(2);
        check("digits 0 4 2 show 42", calc.getDisplayText().equals("42"));
        calc.enter();
        check("ENT pushes the number", calc.getStackDepth() == 1
              && calc.getDisplayText().equals("42"));
        calc.enter();
        check("a second ENT pushes nothing", calc.getStackDepth() == 1);
        calc.enterDigit(7);
        check("the next digit starts a new number",
              calc.getDisplayText().equals("7"));
        for (int i = 0; i < 20; i++) {
            calc.enterDigit(1);
        }
        check("at most 12 digits are accepted",
              calc.getDisplayText().equals("711111111111"));
        calc.clear();
        check("C empties the stack and shows 0", calc.getStackDepth() == 0
              && calc.getDisplayText().equals("0"));
    }

    private static void testLogic()
    {
        System.out.println("Key sequences clicked on the buttons (new calculator each time)");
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
        calc.init();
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

    /* The complete user interface (not shown): structure and classes. */

    private static void testApplet()
    {
        CalculatorApplet calc = new CalculatorApplet();
        Container keypad;
        String labels = "", classes = "";
        boolean allCalcButtons = true;

        System.out.println("Applet");
        calc.init();
        check("the display is the first component",
              calc.getComponent(0) == calc.getDisplay());
        keypad = calc.getKeypad();
        check("the keypad is a 4x4 grid",
              keypad.getLayout() instanceof GridLayout
              && ((GridLayout) keypad.getLayout()).getRows() == 4
              && ((GridLayout) keypad.getLayout()).getColumns() == 4);
        for (Component c : keypad.getComponents()) {
            if (!(c instanceof CalcButton)) allCalcButtons = false;
            labels += ((Button) c).getLabel() + " ";
            classes += c.getClass().getName().charAt(0);
        }
        System.out.println("  buttons: " + labels);
        check("16 buttons in the order of the figure",
              labels.equals("7 8 9 + 4 5 6 - 1 2 3 x 0 C ENT / "));
        check("every button is a CalcButton", allCalcButtons);
        check("classes: Digit x3 Add, Digit x3 Subtract, Digit x3 Multiply, "
              + "Digit Clear Enter Divide",
              classes.equals("DDDADDDSDDDMDCED"));
        check("the operator buttons are OperatorButtons, the others are not",
              find(keypad, "+") instanceof OperatorButton
              && find(keypad, "/") instanceof OperatorButton
              && !(find(keypad, "7") instanceof OperatorButton)
              && !(find(keypad, "ENT") instanceof OperatorButton));
        check("apply: 7 + 2, 7 - 2, 7 x 2, 7 / 2",
              ((OperatorButton) find(keypad, "+")).apply(7, 2) == 9
              && ((OperatorButton) find(keypad, "-")).apply(7, 2) == 5
              && ((OperatorButton) find(keypad, "x")).apply(7, 2) == 14
              && ((OperatorButton) find(keypad, "/")).apply(7, 2) == 3.5);

        /* Calling the action methods directly, without events. */
        find(keypad, "6").action();
        find(keypad, "ENT").action();
        find(keypad, "7").action();
        find(keypad, "x").action();
        check("action methods called directly: 6 ENT 7 x shows 42",
              calc.getDisplayText().equals("42"));
        find(keypad, "C").action();
        check("action of the C button", calc.getDisplayText().equals("0")
              && calc.getStackDepth() == 0);

        /* A button acts on its own calculator, not on another one. */
        CalculatorApplet other = new CalculatorApplet();
        other.init();
        find(other.getKeypad(), "5").action();
        check("two calculators are independent",
              other.getDisplayText().equals("5")
              && calc.getDisplayText().equals("0"));
    }

    /* ----- Helpers ----- */

    private static void run(String keys, String expected)
    {
        CalculatorApplet calc = new CalculatorApplet();

        calc.init();
        press(calc, keys);
        System.out.println("  " + keys + "  ->  " + calc.getDisplayText());
        if (!calc.getDisplayText().equals(expected)) {
            failures++;
            System.out.println("  FAILED: expected " + expected);
        }
    }

    /* Sends to each named button the event that a click would produce. */

    private static void press(CalculatorApplet calc, String keys)
    {
        for (String key : keys.trim().split(" +")) {
            if (key.length() > 0) {
                CalcButton b = find(calc.getKeypad(), key);
                b.dispatchEvent(
                    new ActionEvent(b, ActionEvent.ACTION_PERFORMED,
                                    b.getActionCommand()));
            }
        }
    }

    /* Returns the button of the keypad that has the given label. */

    private static CalcButton find(Container keypad, String label)
    {
        for (Component c : keypad.getComponents()) {
            if (((Button) c).getLabel().equals(label)) {
                return ((CalcButton) c);
            }
        }
        throw new IllegalArgumentException("No button " + label);
    }

    private static void check(String what, boolean ok)
    {
        System.out.println("  " + (ok ? "ok " : "FAILED ") + what);
        if (!ok) failures++;
    }
}
