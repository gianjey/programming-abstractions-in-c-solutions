# Chapter 16 – Graphs

Answers to the review questions are in [review-questions.md](review-questions.md).

## Support code in `lib/`

The chapter builds its graph package on modules from earlier chapters (sets and iterators
from Chapter 15, symbol tables from Chapter 11, stacks and queues from Chapters 8 and 10).
So that this folder does not depend on any other chapter folder, `lib/` contains a version
of each. The implementations (`.c` files) were written for these solutions and do not follow
the book's listings; the interfaces keep the type and function names of the book's, so the
exercise code reads like the code in the chapter.

| Files | What it is |
|-------|------------|
| `lib/graph.h`, `lib/graph.c` | The complete graph interface of the chapter (nodes, arcs, sets of both, visited flags, client data), layered on the set package: nodes and arcs are numbered and chained in order of creation, and every question about one node is answered by walking all the arcs of the graph. |
| `lib/set.h`, `lib/set.c` | Sets of integers or pointers (elements packed in sorted order in one block, with binary search, instead of the book's binary search tree). |
| `lib/iterator.h`, `lib/itertype.h`, `lib/iterator.c`, `lib/foreach.h` | Polymorphic iterator, the tools for defining collection types, and the `foreach (x in collection)` statement. |
| `lib/symtab.h`, `lib/symtab.c` | Symbol table (array of entries sorted by key, with binary search, instead of the book's hash table). |
| `lib/stack.h`, `lib/stack.c` | Stack of pointers (linked list). |
| `lib/queue.h`, `lib/queue.c` | Queue of pointers with the priority queue extension `PriorityEnqueue` (doubly linked list kept in order of priority). |
| `lib/cmpfn.h`, `lib/cmpfn.c` | Comparison functions. |

Two things to know:

- **Order of iteration.** In every graph implementation here, the sets returned by `Nodes`,
  `ConnectedNodes`, `Arcs`, `ArcsFrom` and `ArcsTo` are ordered by creation (nodes and arcs
  carry a serial number) rather than by memory address. The output of the programs is
  therefore the same on every run. The data files `airline.txt` and `airline-miles.txt`
  start with the ten city names in alphabetical order, so nodes and neighbors come out
  alphabetically.
- **`foreach`** frees its iterator when the loop runs to the end; leaving the loop with
  `return` or `break` leaks a few bytes. Sets created by `ConnectedNodes`, `ArcsFrom` and
  `ArcsTo` are not freed by the client programs, as in the book.

## Data files

| File | Contents |
|------|----------|
| `airline.txt` | The airline graph of the chapter (10 cities, 12 routes), format of exercise 1. |
| `airline-miles.txt` | The same graph with the mileage of each route, format of exercise 9. Atlanta–Chicago is 588, the distance used by the book's trace of Dijkstra's algorithm; the route map in the book prints 599 for that arc. |
| `oneway.txt` | A small directed graph with a cycle, one-way arcs, two separate components and an isolated node. |
| `bayarea.txt` | The cable-network graph of exercise 11 with its costs. |
| `project.txt` | The software project of exercise 12. |
| `arpanet.txt` | The ten-node ARPANET of exercise 15. |

## Programming exercises

| # | Task | Files | Notes |
|---|------|-------|-------|
| 1 | Design and implement `graphio.h`, with `ReadGraph` (builds a graph from lines of the form `x`, `x -> y`, `x <-> y`; node data = name, graph data = symbol table from names to nodes) and `WriteGraph` (writes a graph back in a form `ReadGraph` accepts). | `ex01/graphio.h`, `ex01/graphio.c`, `ex01/testgraphio.c` → program `ex01graphio` | Type a file name (`airline.txt`). The test lists the graph, prints the `WriteGraph` output, then reads that output back from a temporary file and compares the two graphs. `WriteGraph` merges opposite arcs into `<->` and writes isolated nodes on their own lines. Also tested with parallel arcs, a self-loop, names with inner spaces, an empty file and a description ended by a blank line. |
| 2 | Implement the preliminary graph interface (`NewGraph`, `NewNode`, `Connect`, `IsConnected`) with dynamic arrays: the graph has an array of nodes and each node an array of the nodes it is connected to. | `ex02/graph.h`, `ex02/graph.c`, `ex02/testgraph.c` → `ex02graph` | Arrays double when full. No input. Prints the adjacency matrix of the airline graph and checks every pair of a 200-node graph: 0 wrong answers. |
| 3 | Rewrite the adjacency-matrix implementation of the preliminary interface so that the matrix grows when a node no longer fits, using a dynamic array of dynamic arrays. | `ex03/graph.h`, `ex03/graph.c`, `ex03/testgraph.c` → `ex03graph` | Initial capacity 4, doubled as needed; nodes are allocated separately so that a `nodeADT` stays valid after expansion. Same test program as exercise 2 (200 nodes, arcs added while the matrix grows): 0 wrong answers. |
| 4 | Write `DepthFirstSearch` without recursion, keeping the unexplored nodes on an explicit stack and making sure no node is visited twice. | `ex04.c` | Duplicates are discarded when popped (test of the visited flag). Input: graph file, then starting nodes (blank line ends). Prints the stack-based order and, for comparison, the recursive order; both are depth-first, the stack version takes the neighbors last-to-first. |
| 5 | Replace the stack of exercise 4 with a queue, changing nothing else, and describe the resulting traversal order. | `ex05.c`, [ex05.md](ex05.md) | The order becomes breadth-first; explanation and example in `ex05.md`. Same input as `ex04`. |
| 6 | Turn the two traversals into mapping functions `MapDFS(fn, start, clientData)` and `MapBFS(fn, start, clientData)` that keep track of visited nodes themselves, so that mapping operations can be nested. | `ex06.c` | Each call owns a set of visited nodes; the visited flags in the nodes are not used. The test prints both orders and then runs a `MapBFS` inside every callback of a `MapDFS` (counts the nodes reachable from each node). |
| 7 | Write `PathExists(n1, n2)`, which uses depth-first search from `n1` to decide whether a path leads to `n2`. | `ex07.c` | Input: graph file, then pairs of node names. `PathExists(n, n)` is TRUE. Tested on `oneway.txt` (A→D yes, D→A no, E→A no, A→H no, H→H yes). |
| 8 | Write `HopCount(n1, n2)`: number of arcs on the shortest path, 0 for the same node, −1 if there is no path (breadth-first search). | `ex08.c` | Input as in `ex07`. Tested on `oneway.txt` (A→D 3, D→A −1, B→A 2) and on the airline graph (San Francisco→Boston 3). |
| 9 | Complete Dijkstra's algorithm as a program: read a graph with distances on the arcs, ask for two cities, find and show the minimum path, optionally with a full trace; built from an extended `graphio.h`, the priority queue and a separate `path.h`. | `ex09/graphio.h`, `ex09/graphio.c` (arcs may end with `(distance)`), `ex09/path.h`, `ex09/path.c`, `ex09/dijkstra.c`, `lib/queue.c` → `ex09dijkstra` | Input: graph file (`airline-miles.txt`), trace level (0 none, 1 steps, 2 steps plus queue contents), then pairs of cities. San Francisco→Boston gives 3140 miles through Dallas, Atlanta and New York, and the level-1 trace goes through the same steps, with the same distances, as the book's trace (the wording differs slightly: each ignored node gets its own line, and the arcs out of a node are always listed alphabetically). Distances are non-negative integers; an arc without a distance counts as 1. |
| 10 | Reimplement the priority queue with a heap, so that insertion and removal take O(log N). | `ex10/queue.c` (implements `lib/queue.h`), `ex10/testpq.c` → `ex10pq`; `ex10dijkstra` | A sequence number in each entry keeps equal priorities in FIFO order. `ex10pq` compares 20,000 random operations with a simple model, checks FIFO behavior of `Enqueue` and `GetQueueElement`: 0 errors (the same test passes with the list version). `ex10dijkstra` is the program of exercise 9 linked with the heap; its output is identical. |
| 11 | Write `MinimumSpanningTree(graph)`, which applies Kruskal's algorithm and returns a new graph with the same nodes and only the arcs of the minimum spanning tree. | `ex11.c` (uses `ex09/graphio`) | Input: graph file (`bayarea.txt`). Prints the edges in order of cost, marking those not needed, exactly as in the book's sample run, then the tree and its total cost (148). Each undirected edge (two opposite arcs) is considered once; connectivity is tested with `PathExists` from exercise 7. On an unconnected graph the result is a spanning forest. |
| 12 | Represent a project (tasks with staff and duration, arcs for dependencies) as a graph read from a file, and print a schedule: when each task starts and ends and the staffing level at each of those moments. | `ex12.c`, `project.txt` | File format (described in the header of `ex12.c`): `name: people, months` for a task, `a -> b` for "a before b"; a name with no task line (Start, Finish) is a milestone and is not printed. Tasks start as early as possible. Output for `project.txt` is identical to the book's sample. A circular dependency is reported as an error. |
| 13 | Implement the complete `graph.h` interface with adjacency lists: each node keeps a list of the arcs that leave it and a list of the arcs that enter it; the functions that return sets build them from the lists. | `ex13/graph.c`, `ex13/list.h`, `ex13/list.c`, `ex13/testgraph.c` → `ex13graph`; `ex13dijkstra` | `ex13graph` checks every function of the interface (parallel arcs, self-loop, isolated node, a 150-node graph): 23035 checks, 0 failures; the same test passes on `lib/graph.c`. `ex13dijkstra` is the program of exercise 9 linked with this implementation; its output is identical. |
| 14 | Make graphs and nodes collection types for the polymorphic iterator, so that `foreach (node in graph)` visits all nodes and `foreach (node in startingNode)` visits the nodes one arc away. | `ex14/graph.c` (the implementation of exercise 13 plus iterator headers and the two iterator constructors), `ex14/testiter.c` → `ex14iter`; `ex14graph` | Input: graph file, then starting nodes for a depth-first traversal written with `foreach (node in start)`. The test also compares the iterators with the sets `Nodes` and `ConnectedNodes` (0 differences). A node reached by parallel arcs is delivered once. `ex14graph` runs the full test of exercise 13 on this implementation: 0 failures. |
| 15 | Simulate the ARPANET routing algorithm: every node keeps an array of hop counts to all nodes, starts knowing only itself, and updates the array from the arrays its neighbors send. | `ex15.c`, `arpanet.txt` | Input: graph file, then (optionally) names of nodes to restart. Runs in synchronous rounds and prints all routing arrays after each round until nothing changes (4 rounds for `arpanet.txt`); the final STAN row is 4 3 3 4 3 2 1 0 1 2, as in the book. |

## How to build and run

From this folder (the book library must have been built in `../cslib`; the Makefile builds
it if necessary):

```
make            # builds every program
make ex11       # builds one program
make clean
```

The programs are created in this folder and are meant to be run from it, because they ask
for the name of a data file:

```
./ex01graphio          (then type: airline.txt)
./ex09dijkstra         (then type: airline-miles.txt, 1, San Francisco, Boston)
./ex11                 (then type: bayarea.txt)
./ex12                 (then type: project.txt)
./ex15                 (then type: arpanet.txt)
```

`ex02graph`, `ex03graph`, `ex10pq`, `ex13graph` and `ex14graph` are self-checking tests that
need no input.
