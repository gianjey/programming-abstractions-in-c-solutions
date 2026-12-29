include ../common.mk

PROGRAMS = ex01/maze ex02 ex03 ex04 ex05 ex06 ex07 ex08 ex09 ex10 ex11 ex12 ex13

# Exercise 1 is the maze module; exercises 2 to 5 are its clients.
MAZELIB = ex01/mazelib.c ex01/mazelib.h
MAZEFLAGS = -Iex01

all: $(PROGRAMS)

# The test program of exercise 1 is built inside its folder (ex01/maze)
# and, like the others, is meant to be run from this directory.
ex01/maze: ex01/maze.c $(MAZELIB) ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(MAZEFLAGS) $(CFLAGS) -o $@ ex01/maze.c ex01/mazelib.c $(LDLIBS)

ex02: ex02.c $(MAZELIB) ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(MAZEFLAGS) $(CFLAGS) -o $@ ex02.c ex01/mazelib.c $(LDLIBS)

ex03: ex03.c $(MAZELIB) ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(MAZEFLAGS) $(CFLAGS) -o $@ ex03.c ex01/mazelib.c $(LDLIBS)

ex04: ex04.c $(MAZELIB) ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(MAZEFLAGS) $(CFLAGS) -o $@ ex04.c ex01/mazelib.c $(LDLIBS)

ex05: ex05.c $(MAZELIB) ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(MAZEFLAGS) $(CFLAGS) -o $@ ex05.c ex01/mazelib.c $(LDLIBS)

clean:
	rm -f $(PROGRAMS) $(addsuffix .exe,$(PROGRAMS)) *.o graphics.ps

.PHONY: all clean
