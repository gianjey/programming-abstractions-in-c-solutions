include ../common.mk

# Chapter 14 - Expression Trees
#
# common/ holds the modules of the chapter's interpreter (scanner,
# symbol table, expression type, parser, evaluator).  Every exercise
# is linked with the modules it does not change; an exercise that
# changes a module has its own version of that file in its folder.
# A source file always finds first the headers of its own folder, so
# an exercise that redefines exp.h (ex02, ex04) includes its own
# exp.h before any header of common/.
#
# The program of an exercise kept in a folder is built inside that
# folder (ex01/ex01, ex07/compile, ...); the one-file exercises and
# interp are built here.

PROGRAMS = interp ex01/ex01 ex02/ex02 ex03 ex04/ex04 ex05 ex06/ex06 \
           ex07/compile ex07/stackvm ex08 ex09/ex09 ex10/ex10 ex11/ex11 \
           ex12/ex12 ex13/ex13 ex14 ex15/ex15 ex16/ex16

HEADERS = $(wildcard common/*.h ex*/*.h)
LIB = ../cslib/libcs.a
BUILD = $(CC) $(CPPFLAGS) $(CFLAGS)
LINK = $(filter %.c,$^) $(LDLIBS)

SCANNER = common/scanadt.c
SYMTAB = common/symtab.c
EXP = common/exp.c
PARSER = common/parser.c
EVAL = common/eval.c
UNPARSE = ex06/unparse.c
SEXP = ex11/sexp.c
READSEXP = ex12/readsexp.c
PRINTSEXP = ex13/printsexp.c

all: $(PROGRAMS)

# The interpreter of the chapter, starting point of several exercises
interp: common/interp.c $(SCANNER) $(SYMTAB) $(EXP) $(PARSER) $(EVAL) $(HEADERS) $(LIB)
	$(BUILD) -Icommon -o $@ $(LINK)

ex01/ex01: ex01/interp.c ex01/parser.c ex01/eval.c $(SCANNER) $(SYMTAB) $(EXP) $(HEADERS) $(LIB)
	$(BUILD) -Icommon -o $@ $(LINK)

ex02/ex02: ex02/interp.c ex02/bigint.c ex02/exp.c ex02/parser.c ex02/eval.c $(SCANNER) $(SYMTAB) $(HEADERS) $(LIB)
	$(BUILD) -Iex02 -Icommon -o $@ $(LINK)

ex03: ex03.c $(UNPARSE) $(SCANNER) $(EXP) $(PARSER) $(HEADERS) $(LIB)
	$(BUILD) -Icommon -Iex06 -o $@ $(LINK)

ex04/ex04: ex04/interp.c ex04/exp.c ex04/parser.c ex04/eval.c $(SCANNER) $(SYMTAB) $(HEADERS) $(LIB)
	$(BUILD) -Iex04 -Icommon -o $@ $(LINK)

ex05: ex05.c $(SCANNER) $(EXP) $(PARSER) $(HEADERS) $(LIB)
	$(BUILD) -Icommon -o $@ $(LINK)

ex06/ex06: ex06/ex06.c $(UNPARSE) $(SCANNER) $(EXP) $(PARSER) $(HEADERS) $(LIB)
	$(BUILD) -Icommon -Iex06 -o $@ $(LINK)

ex07/compile: ex07/compile.c $(SCANNER) $(EXP) $(PARSER) $(HEADERS) $(LIB)
	$(BUILD) -Icommon -o $@ $(LINK)

ex07/stackvm: ex07/stackvm.c $(SCANNER) $(SYMTAB) $(HEADERS) $(LIB)
	$(BUILD) -Icommon -o $@ $(LINK)

ex08: ex08.c $(UNPARSE) $(SCANNER) $(EXP) $(PARSER) $(HEADERS) $(LIB)
	$(BUILD) -Icommon -Iex06 -o $@ $(LINK)

ex09/ex09: ex09/ex09.c ex09/diff.c ex09/parser.c ex09/eval.c $(UNPARSE) $(SCANNER) $(SYMTAB) $(EXP) $(HEADERS) $(LIB)
	$(BUILD) -Iex09 -Icommon -Iex06 -o $@ $(LINK)

ex10/ex10: ex10/ex10.c ex10/simplify.c ex09/diff.c ex09/parser.c $(UNPARSE) $(SCANNER) $(EXP) $(HEADERS) $(LIB)
	$(BUILD) -Iex10 -Iex09 -Icommon -Iex06 -o $@ $(LINK)

ex11/ex11: ex11/ex11.c $(SEXP) $(HEADERS) $(LIB)
	$(BUILD) -Iex11 -o $@ $(LINK)

ex12/ex12: ex12/ex12.c $(READSEXP) $(SEXP) $(SCANNER) $(HEADERS) $(LIB)
	$(BUILD) -Iex12 -Iex11 -Icommon -o $@ $(LINK)

ex13/ex13: ex13/ex13.c $(PRINTSEXP) $(READSEXP) $(SEXP) $(SCANNER) $(HEADERS) $(LIB)
	$(BUILD) -Iex13 -Iex12 -Iex11 -Icommon -o $@ $(LINK)

ex14: ex14.c $(PRINTSEXP) $(READSEXP) $(SEXP) $(SCANNER) $(HEADERS) $(LIB)
	$(BUILD) -Iex13 -Iex12 -Iex11 -Icommon -o $@ $(LINK)

ex15/ex15: ex15/interp.c ex15/parser.c ex15/eval.c $(PRINTSEXP) $(SEXP) $(SCANNER) $(SYMTAB) $(HEADERS) $(LIB)
	$(BUILD) -Iex15 -Iex13 -Iex11 -Icommon -o $@ $(LINK)

ex16/ex16: ex16/basic.c ex16/statement.c ex16/program.c ex16/parser.c $(SCANNER) $(SYMTAB) $(EXP) $(EVAL) $(HEADERS) $(LIB)
	$(BUILD) -Iex16 -Icommon -o $@ $(LINK)

clean:
	rm -f $(PROGRAMS) $(addsuffix .exe,$(PROGRAMS)) *.o

.PHONY: all clean
