include ../common.mk

.DEFAULT_GOAL := all

# Shared modules of the chapter (see README.md)
LISTLIB = list.c scanadt.c strlist.c
LISTHDR = list.h scanadt.h strlist.h
LIBCS = ../cslib/libcs.a

PROGRAMS = ex01 ex02 ex03 ex04 ex05 ex06 ex07/ex07 ex08/ex08 \
           ex09 ex10 ex11/ex11 ex12/ex12 ex13/ex13 ex14/ex14

all: $(PROGRAMS)

# Exercises 1-6: clients of list.h; GetList (exercise 2) is in strlist.c
ex01 ex02 ex03 ex04 ex05 ex06: %: %.c $(LISTLIB) $(LISTHDR) $(LIBCS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $< $(LISTLIB) $(LDLIBS)

# Exercise 7: strings as lists of characters (its own list.h, with char elements)
ex07/ex07: ex07/ex07.c ex07/clstring.c ex07/list.c ex07/clstring.h ex07/list.h $(LIBCS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex07/ex07.c ex07/clstring.c ex07/list.c $(LDLIBS)

# Exercise 8: client of the clstring module of exercise 7
ex08/ex08: ex08/ex08.c ex07/clstring.c ex07/list.c ex07/clstring.h ex07/list.h $(LIBCS)
	$(CC) $(CPPFLAGS) -Iex07 $(CFLAGS) -o $@ ex08/ex08.c ex07/clstring.c ex07/list.c $(LDLIBS)

# Exercises 9-10: clients of the bigint package of the chapter
ex09 ex10: %: %.c bigint.c bigint.h $(LIBCS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $< bigint.c $(LDLIBS)

# Exercises 11-14: each folder has its own version of bigint.h and bigint.c
ex11/ex11 ex12/ex12 ex13/ex13 ex14/ex14: %: %.c $(LIBCS)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $< $(@D)/bigint.c $(LDLIBS)

ex11/ex11: ex11/bigint.c ex11/bigint.h
ex12/ex12: ex12/bigint.c ex12/bigint.h
ex13/ex13: ex13/bigint.c ex13/bigint.h
ex14/ex14: ex14/bigint.c ex14/bigint.h

clean:
	rm -f $(PROGRAMS) $(addsuffix .exe,$(PROGRAMS)) *.o

.PHONY: all clean
