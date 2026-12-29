include ../common.mk

PROGRAMS = ex01 ex02 ex03 ex04 ex05 ex06 ex07 ex08 ex09 ex10 \
           ex11/cardtest ex12 ex13/hangman ex13/hangman2

all: $(PROGRAMS)

# Exercise 11: the card package and its test program
ex11/cardtest: ex11/cardtest.c ex11/card.c ex11/card.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) -Iex11 $(CFLAGS) -o $@ ex11/cardtest.c ex11/card.c $(LDLIBS)

# Exercise 12: uses the card package of exercise 11
ex12: ex12.c ex11/card.c ex11/card.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) -Iex11 $(CFLAGS) -o $@ ex12.c ex11/card.c $(LDLIBS)

# Exercise 13: hangman, strlib.h version and string.h version
ex13/hangman: ex13/hangman.c ex13/randword.c ex13/randword.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) -Iex13 $(CFLAGS) -o $@ ex13/hangman.c ex13/randword.c $(LDLIBS)

ex13/hangman2: ex13/hangman2.c ex13/randword.c ex13/randword.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) -Iex13 $(CFLAGS) -o $@ ex13/hangman2.c ex13/randword.c $(LDLIBS)

clean:
	rm -f $(PROGRAMS) $(addsuffix .exe,$(PROGRAMS)) *.o madlibs.tmp

.PHONY: all clean
