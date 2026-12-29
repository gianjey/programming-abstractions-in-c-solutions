# Builds libcs.a, the library used by the book (genlib, simpio, strlib,
# random, exception, graphics).

CC = gcc
CFLAGS = -std=gnu99 -g -I.
OBJECTS = genlib.o exception.o strlib.o simpio.o random.o graphics.o

libcs.a: $(OBJECTS)
	ar cr $@ $(OBJECTS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o *.a
