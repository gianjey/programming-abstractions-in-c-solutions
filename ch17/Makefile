# Chapter 17 - Looking Ahead to Java.
#
# The programming exercises of this chapter are in Java, so this
# Makefile does not include ../common.mk.  Each exercise is a
# folder exNN/ of Java sources (all in the default package),
# compiled into its own folder under $(OUT).
#
#   make              compile every exercise
#   make ex05         compile one exercise
#   make test         compile and run the test program of every exercise
#   make test-ex05    compile and run the test program of one exercise
#   make run-ex05     compile and start one exercise (opens a window
#                     for the graphical ones)
#   make clean        remove the compiled classes
#
# javac and java are taken from the PATH; to use a specific JDK:
#   make JAVAC=/path/to/jdk/bin/javac JAVA=/path/to/jdk/bin/java

JAVAC = javac
JAVA = java
JFLAGS = -Xlint:all
OUT = build

EXERCISES = ex01 ex02 ex03 ex04 ex05 ex06 ex07 \
            ex08 ex09 ex10 ex11 ex12 ex13 ex14

# Test program of each exercise (none of them opens a window).
TEST_ex01 = PayrollTest
TEST_ex02 = AnimalTest
TEST_ex03 = HelloAppletTest
TEST_ex04 = RationalTest
TEST_ex05 = HouseAppletTest
TEST_ex06 = RainbowAppletTest
TEST_ex07 = QueueTest
TEST_ex08 = SetTest
TEST_ex09 = FractalAppletTest
TEST_ex10 = DrawAppletTest
TEST_ex11 = DrawAppletTest
TEST_ex12 = CalculatorAppletTest
TEST_ex13 = CalculatorAppletTest
TEST_ex14 = MazeAppletTest

# Main program of each exercise.  The exercises that define only
# classes (1, 2, 4, 7, 8) have no program other than their test.
RUN_ex01 = PayrollTest
RUN_ex02 = AnimalTest
RUN_ex03 = HelloApplet
RUN_ex04 = RationalTest
RUN_ex05 = HouseApplet
RUN_ex06 = RainbowApplet
RUN_ex07 = QueueTest
RUN_ex08 = SetTest
RUN_ex09 = FractalApplet
RUN_ex10 = DrawApplet
RUN_ex11 = DrawApplet
RUN_ex12 = CalculatorApplet
RUN_ex13 = CalculatorApplet
RUN_ex14 = MazeApplet

all: $(EXERCISES)

$(EXERCISES):
	$(JAVAC) $(JFLAGS) -d $(OUT)/$@ $(wildcard $@/*.java)

test: $(addprefix test-,$(EXERCISES))

test-%: %
	$(JAVA) -cp $(OUT)/$* $(TEST_$*)

run-%: %
	$(JAVA) -cp $(OUT)/$* $(RUN_$*)

clean:
	rm -rf $(OUT)

.PHONY: all test clean $(EXERCISES)
