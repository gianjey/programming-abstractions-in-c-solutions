include ../common.mk

# Chapter 15 -- Sets
#
# The packages shared by the exercises (set, iterator, binary
# search tree, comparison functions, scanner, and the test suite
# for set.h) are in setlib/.  Every program is linked with the
# sources it needs, so the rules are written out one by one.

CPPFLAGS += -Isetlib

PROGRAMS = ex01 ex02 ex03 ex04prog ex05prog ex06 ex07 ex08prog \
           ex09prog ex10 ex11prog ex12prog ex13prog ex14prog testset

LIB = ../cslib/libcs.a

# The tree-based set package (the set.h of the book) and what it is built on
ITER = setlib/cmpfn.c setlib/iterator.c
SET = $(ITER) setlib/bst.c setlib/set.c
SCAN = setlib/scanadt.c
SETHDRS = setlib/set.h setlib/iterator.h setlib/itertype.h \
          setlib/cmpfn.h setlib/bst.h setlib/scanadt.h

BUILD = $(CC) $(CPPFLAGS) $(CFLAGS) -o $@

all: $(PROGRAMS)

ex01: ex01.c $(SET) $(SCAN) $(SETHDRS) $(LIB)
	$(BUILD) ex01.c $(SET) $(SCAN) $(LDLIBS)

ex02: ex02.c $(SET) $(SCAN) $(SETHDRS) $(LIB)
	$(BUILD) ex02.c $(SET) $(SCAN) $(LDLIBS)

ex03: ex03.c $(SET) $(SETHDRS) $(LIB)
	$(BUILD) ex03.c $(SET) $(LDLIBS)

# Exercise 4: set.h implemented with sorted linked lists
ex04prog: ex04/ex04.c ex04/set.c setlib/settest.c $(ITER) $(SETHDRS) $(LIB)
	$(BUILD) ex04/ex04.c ex04/set.c setlib/settest.c $(ITER) $(LDLIBS)

ex05prog: ex05/ex05.c ex05/setcmp.c ex05/setcmp.h $(SET) $(SETHDRS) $(LIB)
	$(BUILD) -Iex05 ex05/ex05.c ex05/setcmp.c $(SET) $(LDLIBS)

ex06: ex06.c ex05/setcmp.c ex05/setcmp.h $(SET) $(SETHDRS) $(LIB)
	$(BUILD) -Iex05 ex06.c ex05/setcmp.c $(SET) $(LDLIBS)

ex07: ex07.c $(SET) $(SETHDRS) $(LIB)
	$(BUILD) ex07.c $(SET) $(LDLIBS)

ex08prog: ex08/ex08.c ex08/symtab.c ex08/symtab.h $(SET) $(SETHDRS) $(LIB)
	$(BUILD) -Iex08 ex08/ex08.c ex08/symtab.c $(SET) $(LDLIBS)

ex09prog: ex09/ex09.c ex09/ref.c ex09/ref.h $(LIB)
	$(BUILD) ex09/ex09.c ex09/ref.c $(LDLIBS)

ex10: ex10.c $(LIB)
	$(BUILD) ex10.c $(LDLIBS)

# Exercise 11: the local "ctype.h" is found because it is in the
# same folder as the files that include it.
ex11prog: ex11/ex11.c ex11/ctype.c ex11/ctype.h $(LIB)
	$(BUILD) ex11/ex11.c ex11/ctype.c $(LDLIBS)

ex12prog: ex12/ex12.c ex12/cvector.c ex12/cvector.h $(LIB)
	$(BUILD) ex12/ex12.c ex12/cvector.c $(LDLIBS)

# Exercise 13: hybrid set.h (characteristic vector or tree)
ex13prog: ex13/ex13.c ex13/set.c ex13/setpriv.h ex12/cvector.c \
          ex12/cvector.h setlib/settest.c setlib/bst.c $(ITER) $(SETHDRS) $(LIB)
	$(BUILD) -Iex12 ex13/ex13.c ex13/set.c ex12/cvector.c \
	    setlib/settest.c setlib/bst.c $(ITER) $(LDLIBS)

# Exercise 14: the expression interpreter with sets
EX14 = ex14/interp.c ex14/exp.c ex14/parser.c ex14/eval.c
ex14prog: $(EX14) ex14/exp.h ex14/parser.h ex14/eval.h ex08/symtab.c \
          ex08/symtab.h $(SET) $(SCAN) $(SETHDRS) $(LIB)
	$(BUILD) -Iex08 $(EX14) ex08/symtab.c $(SET) $(SCAN) $(LDLIBS)

# Test of the tree-based set package used by most exercises
testset: setlib/testset.c setlib/settest.c setlib/settest.h $(SET) $(SETHDRS) $(LIB)
	$(BUILD) setlib/testset.c setlib/settest.c $(SET) $(LDLIBS)

clean:
	rm -f $(PROGRAMS) *.exe *.o graphics.ps
