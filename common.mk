# Settings shared by the chapter Makefiles (include ../common.mk).

CC = gcc
CFLAGS = -std=gnu99 -Wall -g
CPPFLAGS = -I../cslib -I.
LDLIBS = ../cslib/libcs.a -lm

# A plain "make" in a chapter folder builds everything
.DEFAULT_GOAL := all

# One-file programs:  make ex03
%: %.c ../cslib/libcs.a
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $< $(LDLIBS)

../cslib/libcs.a:
	$(MAKE) -C ../cslib
