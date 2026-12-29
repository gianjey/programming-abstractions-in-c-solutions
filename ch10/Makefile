include ../common.mk

PROGRAMS = ex01stack ex02queue ex03queue ex04array ex04list ex04client-array \
           ex04client-list ex05 ex06 ex07 ex08 ex09 ex10 \
           ex11array ex11list ex12

LIB = ../cslib/libcs.a
BUILD = $(CC) $(CPPFLAGS) $(CFLAGS)

all: $(PROGRAMS)

# Exercise 1: stack as a linked list of blocks
ex01stack: ex01/teststack.c ex01/stack.c ex01/stack.h $(LIB)
	$(BUILD) -Iex01 -o $@ ex01/teststack.c ex01/stack.c $(LDLIBS)

# Exercise 2: queue in a dynamic array
ex02queue: ex02/testqueue.c ex02/queue.c ex02/queue.h $(LIB)
	$(BUILD) -Iex02 -o $@ ex02/testqueue.c ex02/queue.c $(LDLIBS)

# Exercise 3: ring buffer with head index and count
ex03queue: ex03/testqueue.c ex03/queue.c ex03/queue.h $(LIB)
	$(BUILD) -Iex03 -o $@ ex03/testqueue.c ex03/queue.c $(LDLIBS)

# Exercise 4: ReverseQueue inside the array and list implementations,
# and the client-side version linked with each of them
ex04array: ex04/testrev.c ex04/qarray.c ex04/queue.h $(LIB)
	$(BUILD) -Iex04 -o $@ ex04/testrev.c ex04/qarray.c $(LDLIBS)

ex04list: ex04/testrev.c ex04/qlist.c ex04/queue.h $(LIB)
	$(BUILD) -Iex04 -o $@ ex04/testrev.c ex04/qlist.c $(LDLIBS)

ex04client-array: ex04/testrev.c ex04/clientrev.c ex04/qarray.c ex04/queue.h $(LIB)
	$(BUILD) -Iex04 -DClientSideReverse -o $@ ex04/testrev.c ex04/clientrev.c ex04/qarray.c $(LDLIBS)

ex04client-list: ex04/testrev.c ex04/clientrev.c ex04/qlist.c ex04/queue.h $(LIB)
	$(BUILD) -Iex04 -DClientSideReverse -o $@ ex04/testrev.c ex04/clientrev.c ex04/qlist.c $(LDLIBS)

# Exercises 5 to 10: programs that use the priority queue of exercise 5
ex05 ex06 ex07 ex08 ex09 ex10: %: %.c queue.c queue.h $(LIB)
	$(BUILD) -o $@ $< queue.c $(LDLIBS)

# Exercise 11: the two vector implementations with the same test program
ex11array: ex11/testvec.c ex11/vecarray.c ex11/vector.h $(LIB)
	$(BUILD) -Iex11 -o $@ ex11/testvec.c ex11/vecarray.c $(LDLIBS)

ex11list: ex11/testvec.c ex11/veclist.c ex11/vector.h $(LIB)
	$(BUILD) -Iex11 -o $@ ex11/testvec.c ex11/veclist.c $(LDLIBS)

# Exercise 12: uses the vector of exercise 11 (dynamic-array version;
# replace vecarray.c with veclist.c to use the linked list)
ex12: ex12.c ex11/vecarray.c ex11/vector.h $(LIB)
	$(BUILD) -Iex11 -o $@ ex12.c ex11/vecarray.c $(LDLIBS)

clean:
	rm -f $(PROGRAMS) $(addsuffix .exe,$(PROGRAMS)) *.o graphics.ps
