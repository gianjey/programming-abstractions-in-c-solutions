include ../common.mk

PROGRAMS = ex01graphio ex02graph ex03graph ex04 ex05 ex06 ex07 ex08 \
           ex09dijkstra ex10pq ex10dijkstra ex11 ex12 \
           ex13graph ex13dijkstra ex14iter ex14graph ex15

LIB = ../cslib/libcs.a
BUILD = $(CC) $(CPPFLAGS) -Ilib $(CFLAGS)

# Support modules shared by the exercises (see README.md): the set,
# iterator, symbol table, stack and queue packages, and the set-based
# implementation of the complete graph.h interface.
BASE = lib/cmpfn.c lib/iterator.c lib/set.c lib/symtab.c lib/stack.c
QUEUE = lib/queue.c
GRAPH = lib/graph.c
LIBH = $(wildcard lib/*.h)

# The two graph readers: exercise 1 (plain) and exercise 9 (distances)
GRAPHIO = ex01/graphio.c
GRAPHIO9 = ex09/graphio.c

all: $(PROGRAMS)

# Exercise 1: graphio.h, ReadGraph and WriteGraph
ex01graphio: ex01/testgraphio.c ex01/graphio.c ex01/graphio.h $(BASE) $(GRAPH) $(LIBH) $(LIB)
	$(BUILD) -Iex01 -o $@ ex01/testgraphio.c $(GRAPHIO) $(BASE) $(GRAPH) $(LDLIBS)

# Exercise 2: preliminary interface with dynamic arrays
ex02graph: ex02/testgraph.c ex02/graph.c ex02/graph.h $(LIB)
	$(BUILD) -Iex02 -o $@ ex02/testgraph.c ex02/graph.c $(LDLIBS)

# Exercise 3: preliminary interface with an expandable adjacency matrix
ex03graph: ex03/testgraph.c ex03/graph.c ex03/graph.h $(LIB)
	$(BUILD) -Iex03 -o $@ ex03/testgraph.c ex03/graph.c $(LDLIBS)

# Exercises 4 to 8 and 15: one-file programs that read a graph with
# the graphio of exercise 1
ex04 ex05 ex06 ex07 ex08 ex15: %: %.c $(GRAPHIO) ex01/graphio.h $(BASE) $(QUEUE) $(GRAPH) $(LIBH) $(LIB)
	$(BUILD) -Iex01 -o $@ $< $(GRAPHIO) $(BASE) $(QUEUE) $(GRAPH) $(LDLIBS)

# Exercise 9: Dijkstra's algorithm (list-based priority queue)
DIJKSTRA = ex09/dijkstra.c ex09/path.c $(GRAPHIO9)
DIJKSTRAH = ex09/graphio.h ex09/path.h

ex09dijkstra: $(DIJKSTRA) $(DIJKSTRAH) $(BASE) $(QUEUE) $(GRAPH) $(LIBH) $(LIB)
	$(BUILD) -Iex09 -o $@ $(DIJKSTRA) $(BASE) $(QUEUE) $(GRAPH) $(LDLIBS)

# Exercise 10: heap-based priority queue; its test program, and the
# program of exercise 9 linked with the heap instead of the list
ex10pq: ex10/testpq.c ex10/queue.c $(LIBH) $(LIB)
	$(BUILD) -o $@ ex10/testpq.c ex10/queue.c $(LDLIBS)

ex10dijkstra: $(DIJKSTRA) $(DIJKSTRAH) ex10/queue.c $(BASE) $(GRAPH) $(LIBH) $(LIB)
	$(BUILD) -Iex09 -o $@ $(DIJKSTRA) ex10/queue.c $(BASE) $(GRAPH) $(LDLIBS)

# Exercise 11: Kruskal's algorithm (uses the graphio of exercise 9)
ex11: ex11.c $(GRAPHIO9) ex09/graphio.h $(BASE) $(GRAPH) $(LIBH) $(LIB)
	$(BUILD) -Iex09 -o $@ ex11.c $(GRAPHIO9) $(BASE) $(GRAPH) $(LDLIBS)

# Exercise 12: project scheduling
ex12: ex12.c $(BASE) $(GRAPH) $(LIBH) $(LIB)
	$(BUILD) -o $@ ex12.c $(BASE) $(GRAPH) $(LDLIBS)

# Exercise 13: complete interface with adjacency lists; its test
# program, and the program of exercise 9 linked with it
GRAPH13 = ex13/graph.c ex13/list.c

ex13graph: ex13/testgraph.c $(GRAPH13) ex13/list.h $(BASE) $(LIBH) $(LIB)
	$(BUILD) -Iex13 -o $@ ex13/testgraph.c $(GRAPH13) $(BASE) $(LDLIBS)

ex13dijkstra: $(DIJKSTRA) $(DIJKSTRAH) $(GRAPH13) ex13/list.h $(BASE) $(QUEUE) $(LIBH) $(LIB)
	$(BUILD) -Iex09 -Iex13 -o $@ $(DIJKSTRA) $(GRAPH13) $(BASE) $(QUEUE) $(LDLIBS)

# Exercise 14: iterators for graphs and nodes; its test program, and
# the general test of exercise 13 run on this implementation
GRAPH14 = ex14/graph.c ex13/list.c

ex14iter: ex14/testiter.c $(GRAPH14) ex13/list.h $(GRAPHIO) ex01/graphio.h $(BASE) $(LIBH) $(LIB)
	$(BUILD) -Iex01 -Iex13 -o $@ ex14/testiter.c $(GRAPH14) $(GRAPHIO) $(BASE) $(LDLIBS)

ex14graph: ex13/testgraph.c $(GRAPH14) ex13/list.h $(BASE) $(LIBH) $(LIB)
	$(BUILD) -Iex13 -o $@ ex13/testgraph.c $(GRAPH14) $(BASE) $(LDLIBS)

clean:
	rm -f $(PROGRAMS) $(addsuffix .exe,$(PROGRAMS)) *.o graphics.ps
