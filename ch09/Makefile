include ../common.mk

# Chapter 9 - Efficiency and ADTs
#
# Every exercise is a multi-file program: an editor (editor.c) linked
# with one implementation of the buffer.h interface found in the same
# folder.  The exercises that ask for the three representations of the
# chapter produce three editors: editor-array, editor-stack, editor-list.

LIB = ../cslib/libcs.a

THREE = ex05 ex06 ex07 ex08 ex09 ex10

PROGRAMS = ex01/editor ex02/editor ex03/editor ex04/editor \
           $(foreach e,$(THREE),$(e)/editor-array $(e)/editor-stack $(e)/editor-list) \
           ex11/editor ex12/editor ex13/editor ex13/editor-block4

# Compiles the .c files among the prerequisites; headers are looked up
# in the folder of the target.
BUILD = $(CC) $(CPPFLAGS) -I$(@D) $(CFLAGS) -o $@ $(filter %.c,$^) $(LDLIBS)

all: $(PROGRAMS)

ex01/editor: ex01/editor.c ex01/arraybuf.c ex01/buffer.h $(LIB)
	$(BUILD)

ex02/editor: ex02/editor.c ex02/stackbuf.c ex02/buffer.h $(LIB)
	$(BUILD)

ex03/editor: ex03/editor.c ex03/arraybuf.c ex03/buffer.h $(LIB)
	$(BUILD)

ex04/editor: ex04/editor.c ex04/arraybuf.c ex04/buffer.h $(LIB)
	$(BUILD)

# Exercises 5 to 10: one editor for each of the three representations.
define THREE_RULES
$(1)/editor-array: $(1)/editor.c $(1)/arraybuf.c $(1)/buffer.h $$(LIB)
	$$(BUILD)

$(1)/editor-stack: $(1)/editor.c $(1)/stackbuf.c $(1)/stack.c $(1)/stack.h $(1)/buffer.h $$(LIB)
	$$(BUILD)

$(1)/editor-list: $(1)/editor.c $(1)/listbuf.c $(1)/buffer.h $$(LIB)
	$$(BUILD)
endef

$(foreach e,$(THREE),$(eval $(call THREE_RULES,$(e))))

ex11/editor: ex11/editor.c ex11/listbuf.c ex11/buffer.h $(LIB)
	$(BUILD)

ex12/editor: ex12/editor.c ex12/dlistbuf.c ex12/buffer.h $(LIB)
	$(BUILD)

ex13/editor: ex13/editor.c ex13/blockbuf.c ex13/buffer.h $(LIB)
	$(BUILD)

# Same program with the four-character blocks used in the book's figures.
ex13/editor-block4: ex13/editor.c ex13/blockbuf.c ex13/buffer.h $(LIB)
	$(BUILD) -DMaxCharsPerBlock=4

clean:
	rm -f $(PROGRAMS) $(addsuffix .exe,$(PROGRAMS))

.PHONY: all clean
