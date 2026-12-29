include ../common.mk

# Chapter 13 - Trees
#
# One-file programs (ex01 to ex04, ex07 to ex09) are built by the
# pattern rule in common.mk.  The other exercises live in a folder
# each.  Exercises 10 to 14 use the binary search tree interface in
# common/ (bst.h, cmpfn.h); exercises 11, 12 and 13 each supply their
# own bst.c and are tested by the same program, common/bsttest.c.

PROGRAMS = ex01 ex02 ex03 ex04 ex05/ex05 ex06/ex06 ex07 ex08 ex09 \
           ex10/ex10 ex11/ex11 ex12/ex12 ex13/ex13 ex14/ex14 ex15/ex15

LIBCS = ../cslib/libcs.a

# Compiles and links all the .c files among the prerequisites.
BUILD = $(CC) $(CPPFLAGS) -Icommon -Iex05 -Iex14 -Iex15 $(CFLAGS) \
        -o $@ $(filter %.c,$^) $(LDLIBS)

BSTHEADERS = common/bst.h common/cmpfn.h
BSTTEST = common/bsttest.c common/cmpfn.c common/bstcheck.h $(BSTHEADERS)

all: $(PROGRAMS)

# Family trees as an abstract type (exercise 6 uses the package of
# exercise 5)

ex05/ex05: ex05/ex05.c ex05/famtree.c ex05/famio.c ex05/famtree.h \
           ex05/famio.h $(LIBCS)
	$(BUILD)

ex06/ex06: ex06/ex06.c ex05/famtree.c ex05/famio.c ex05/famtree.h \
           ex05/famio.h $(LIBCS)
	$(BUILD)

# Clients and implementations of the bst.h interface

ex10/ex10: ex10/ex10.c common/bst.c common/cmpfn.c $(BSTHEADERS) $(LIBCS)
	$(BUILD)

ex11/ex11: ex11/bst.c $(BSTTEST) $(LIBCS)
	$(BUILD)

ex12/ex12: ex12/bst.c $(BSTTEST) $(LIBCS)
	$(BUILD)

ex13/ex13: ex13/bst.c $(BSTTEST) $(LIBCS)
	$(BUILD)

ex14/ex14: ex14/ex14.c ex14/bsttab.c ex14/symtab.h common/bst.c \
           common/cmpfn.c $(BSTHEADERS) $(LIBCS)
	$(BUILD)

# Lexicon implemented as a trie

ex15/ex15: ex15/ex15.c ex15/lexicon.c ex15/lexicon.h $(LIBCS)
	$(BUILD)

clean:
	rm -f $(PROGRAMS) $(addsuffix .exe,$(PROGRAMS)) *.o */*.o graphics.ps

.PHONY: all clean
