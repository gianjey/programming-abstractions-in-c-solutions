include ../common.mk

# Chapter 11 - Symbol Tables
#
# One-file programs (ex09 to ex12) are built by the pattern rule in
# common.mk.  The other exercises live in a folder each; exercises 14
# to 16 also use the symbol table, iterator and scanner packages in lib/.

PROGRAMS = ex01/ex01 ex02/ex02 ex03/ex03 ex04/ex04 ex05/ex05 ex06/ex06 \
           ex07/ex07 ex08/ex08 ex09 ex10 ex11 ex12 ex13/ex13 \
           ex14/ex14a ex14/ex14b ex15/ex15 ex16/ex16

LIBCS = ../cslib/libcs.a

# Compiles and links all the .c files among the prerequisites.
BUILD = $(CC) $(CPPFLAGS) -Ilib $(CFLAGS) -o $@ $(filter %.c,$^) $(LDLIBS)

all: $(PROGRAMS)

# Exercises with their own version of the symbol table package

ex01/ex01: ex01/ex01.c ex01/symtab.c ex01/symtab.h $(LIBCS)
	$(BUILD)

ex02/ex02: ex02/ex02.c ex02/symtab.c ex02/symtab.h $(LIBCS)
	$(BUILD)

ex03/ex03: ex03/ex03.c ex03/symtab.c ex03/symtab.h $(LIBCS)
	$(BUILD)

ex04/ex04: ex04/ex04.c ex04/symtab.c ex04/symtab.h $(LIBCS)
	$(BUILD)

ex05/ex05: ex05/ex05.c ex05/symtab.c ex05/symtab.h $(LIBCS)
	$(BUILD)

ex06/ex06: ex06/ex06.c ex06/symtab.c ex06/symtab.h $(LIBCS)
	$(BUILD)

ex07/ex07: ex07/ex07.c ex07/symtab.c ex07/symtab.h $(LIBCS)
	$(BUILD)

ex08/ex08: ex08/ex08.c ex08/symtab.c ex08/symtab.h $(LIBCS)
	$(BUILD)

ex13/ex13: ex13/ex13.c ex13/symtab.c ex13/symtab.h $(LIBCS)
	$(BUILD)

# Exercises that use the packages in lib/

ex14/ex14a: ex14/ex14a.c lib/symtab.c lib/symtab.h $(LIBCS)
	$(BUILD)

ex14/ex14b: ex14/ex14b.c lib/symtab.c lib/iterator.c lib/symtab.h \
            lib/iterator.h $(LIBCS)
	$(BUILD)

ex15/ex15: ex15/ex15.c lib/symtab.c lib/iterator.c lib/scanadt.c \
           lib/symtab.h lib/iterator.h lib/scanadt.h $(LIBCS)
	$(BUILD)

ex16/ex16: ex16/ex16.c ex16/cmdscan.c ex16/cmdscan.h lib/symtab.c \
           lib/iterator.c lib/scanadt.c lib/symtab.h lib/iterator.h \
           lib/scanadt.h $(LIBCS)
	$(BUILD)

clean:
	rm -f $(PROGRAMS) $(addsuffix .exe,$(PROGRAMS)) *.o */*.o graphics.ps

.PHONY: all clean
