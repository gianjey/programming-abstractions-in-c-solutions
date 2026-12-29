include ../common.mk

# Chapter 8 -- Abstract Data Types
#
# ex02 is a one-file program built by the rule in common.mk.  Every other
# exercise has its own folder; its program is built inside that folder and
# is meant to be run from this directory (for example ./ex13/mnemonic),
# because the data files (words.txt, student*.dat) are here.

PROGRAMS = ex01/reverse \
           ex02 \
           ex03/hanoi \
           ex04/brackets \
           ex05/rpncalc \
           ex06/reftest \
           ex06/rpncalc \
           ex07/labeltest \
           ex08/compare \
           ex09/scantest \
           ex10/scantest \
           ex11/rpncalc \
           ex12/lextest \
           ex13/mnemonic \
           ex14/lextest \
           ex15/ghost \
           ex16/boggle

all: $(PROGRAMS)

ex01/reverse: ex01/reverse.c ex01/stack.c ex01/stack.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex01/reverse.c ex01/stack.c $(LDLIBS)

ex03/hanoi: ex03/hanoi.c ex03/stack.c ex03/stack.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex03/hanoi.c ex03/stack.c $(LDLIBS)

ex04/brackets: ex04/brackets.c ex04/stack.c ex04/stack.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex04/brackets.c ex04/stack.c $(LDLIBS)

ex05/rpncalc: ex05/rpncalc.c ex05/stack.c ex05/stack.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex05/rpncalc.c ex05/stack.c $(LDLIBS)

ex06/rpncalc: ex06/rpncalc.c ex06/stack.c ex06/ref.c ex06/stack.h ex06/ref.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex06/rpncalc.c ex06/stack.c ex06/ref.c $(LDLIBS)

ex06/reftest: ex06/reftest.c ex06/ref.c ex06/ref.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex06/reftest.c ex06/ref.c $(LDLIBS)

ex07/labeltest: ex07/labeltest.c ex07/labelgen.c ex07/labelgen.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex07/labeltest.c ex07/labelgen.c $(LDLIBS)

ex08/compare: ex08/compare.c ex08/scanadt.c ex08/scanadt.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex08/compare.c ex08/scanadt.c $(LDLIBS)

ex09/scantest: ex09/scantest.c ex09/scanadt.c ex09/scanadt.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex09/scantest.c ex09/scanadt.c $(LDLIBS)

ex10/scantest: ex10/scantest.c ex10/scanadt.c ex10/scanadt.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex10/scantest.c ex10/scanadt.c $(LDLIBS)

ex11/rpncalc: ex11/rpncalc.c ex11/stack.c ex11/scanadt.c ex11/stack.h ex11/scanadt.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex11/rpncalc.c ex11/stack.c ex11/scanadt.c $(LDLIBS)

ex12/lextest: ex12/lextest.c ex12/lexicon.c ex12/lexicon.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex12/lextest.c ex12/lexicon.c $(LDLIBS)

ex13/mnemonic: ex13/mnemonic.c ex13/lexicon.c ex13/lexicon.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex13/mnemonic.c ex13/lexicon.c $(LDLIBS)

ex14/lextest: ex14/lextest.c ex14/lexicon.c ex14/lexicon.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex14/lextest.c ex14/lexicon.c $(LDLIBS)

ex15/ghost: ex15/ghost.c ex15/lexicon.c ex15/lexicon.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex15/ghost.c ex15/lexicon.c $(LDLIBS)

ex16/boggle: ex16/boggle.c ex16/lexicon.c ex16/lexicon.h ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ ex16/boggle.c ex16/lexicon.c $(LDLIBS)

clean:
	rm -f $(PROGRAMS) $(addsuffix .exe,$(PROGRAMS)) *.o */*.o

.PHONY: all clean
