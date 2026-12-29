# Chapter 16 – Graphs: review questions

1. **Graph.** A set of nodes together with a set of arcs, each of which connects a pair of
   nodes.

2. **Trees and graphs.** True. A tree is a graph that obeys extra restrictions (no cycles,
   every node linked to the root by a unique path), so every tree is a graph but not every
   graph is a tree.

3. **Directed / undirected.** In a directed graph every arc has a direction: an arc from
   *n1* to *n2* says nothing about getting from *n2* to *n1*. In an undirected graph every
   connection runs both ways.

4. **Undirected graph in a directed package.** Create two arcs for every connection, one in
   each direction.

5. **Definitions.**
   - *Path*: a sequence of arcs that leads from one node to another (each arc starts where
     the previous one ends).
   - *Cycle*: a path that begins and ends at the same node.
   - *Simple path*: a path in which no node appears more than once.
   - *Simple cycle*: a cycle in which no node is repeated except the one that is both first
     and last.

6. **Strongly / weakly connected.** A directed graph is strongly connected if there is a
   path, following the direction of the arcs, from every node to every other node. It is
   weakly connected if it only becomes connected when the directions of the arcs are
   ignored.

7. **Mathematical terms.** *Vertex* for node and *edge* for arc.

8. **The prerequisite graph as a pair of sets.**

   V = { CS1, CS2, CS3, CS4, CS5, CS6, CS7, CS8 }

   E = { CS1→CS2, CS2→CS3, CS2→CS4, CS2→CS5, CS2→CS8, CS3→CS7, CS3→CS8, CS4→CS6,
   CS5→CS6, CS5→CS7, CS5→CS8 }

9. **Adjacency lists.**

   ```
   CS1 --> [CS2]
   CS2 --> [CS3] -> [CS4] -> [CS5] -> [CS8]
   CS3 --> [CS7] -> [CS8]
   CS4 --> [CS6]
   CS5 --> [CS6] -> [CS7] -> [CS8]
   CS6 --> (empty)
   CS7 --> (empty)
   CS8 --> (empty)
   ```

10. **Adjacency matrix** (row = start of the arc, column = end; `x` = TRUE, `.` = FALSE).

    ```
          CS1 CS2 CS3 CS4 CS5 CS6 CS7 CS8
    CS1    .   x   .   .   .   .   .   .
    CS2    .   .   x   x   x   .   .   x
    CS3    .   .   .   .   .   .   x   x
    CS4    .   .   .   .   .   x   .   .
    CS5    .   .   .   .   .   x   x   x
    CS6    .   .   .   .   .   .   .   .
    CS7    .   .   .   .   .   .   .   .
    CS8    .   .   .   .   .   .   .   .
    ```

11. **Cost of `IsConnected` and space.** Adjacency lists: O(*D*max) time (the list of the
    starting node must be searched) and O(*N* × *D*max) space. Adjacency matrix: O(1) time
    and O(*N*²) space.

12. **Sparse / dense.** A graph is sparse when the number of arcs per node (*D*max) is small
    compared with the number of nodes *N*, and dense when *D*max is comparable to *N*, i.e.
    most nodes are connected to most others.

13. **Choosing the representation.** Whether the graph is expected to be sparse or dense
    (lists save space on sparse graphs, the matrix costs O(*N*²) regardless); how much the
    speed of `IsConnected` matters (constant time with a matrix); how much memory is
    available; and which operations dominate (iterating over the neighbors of a node is
    proportional to its degree with lists, to *N* with a matrix).

14. **Deficiencies of the preliminary interface.**
    1. The client cannot associate data with a node or with the graph as a whole.
    2. Arcs are only connections between nodes, so no data can be associated with an arc.
    3. The client cannot iterate over the nodes of a graph or over the connections of a
       node.

15. **How the complete interface overcomes them.**
    1. Nodes and graphs have a `void *` data field reached through `SetNodeData` /
       `GetNodeData` and `SetGraphData` / `GetGraphData`.
    2. Arcs become an explicit type, `arcADT`, created by `NewArc`, with `StartOfArc`,
       `EndOfArc` and its own data field (`SetArcData` / `GetArcData`).
    3. The interface is layered on the set package: `Nodes`, `ConnectedNodes`, `Arcs`,
       `ArcsFrom` and `ArcsTo` return sets, and sets already support iteration (`foreach`).

16. **Data that belongs to the whole graph.** A symbol table that translates the name of a
    node (a city name, say) into the corresponding `nodeADT`.

17. **Purpose of `arcADT`.** To give clients a place to store data associated with an
    individual arc, such as the distance between two cities.

18. **No separate iterator.** The graph package hands out its components as sets, and the
    set package already provides iterators, so iterating over the result of `Nodes(graph)`,
    `ArcsFrom(node)` and so on needs no new code.

19. **The five functions that return a `setADT`.**
    - `Nodes(graph)`: all the nodes of the graph.
    - `ConnectedNodes(node)`: the nodes to which `node` is connected by an arc that leaves
      it.
    - `Arcs(graph)`: all the arcs of the graph.
    - `ArcsFrom(node)`: the arcs that begin at `node`.
    - `ArcsTo(node)`: the arcs that end at `node`.

20. **Why Figure 16-7 is unsuitable commercially.** It is far too inefficient. Every
    question about one node (`ArcsFrom`, `ArcsTo`, `ConnectedNodes`, `IsConnected`) cycles
    through all the arcs of the graph and usually builds a new set as well, where adjacency
    lists would look only at the arcs of that node.

21. **Traversal strategies.** Depth-first search and breadth-first search.

22. **The `visited` flag.** It records that a node has already been processed, so that a
    traversal visits each node only once and does not loop forever on a cycle.

23. **Client responsibilities.** The client's `Visit` function must call `SetVisitedFlag`
    for the node it processes, and the client must clear the flag of every node (with
    `ClearVisitedFlag`) before starting a traversal.

24. **Traversals of the airline graph from San Francisco** (alphabetical iteration).
    - Depth-first: San Francisco, Dallas, Atlanta, Chicago, Denver, New York, Boston,
      Seattle, Portland, Los Angeles.
    - Breadth-first: San Francisco; Dallas, Denver, Portland; Atlanta, Chicago, Los Angeles,
      Seattle; Boston, New York.

    (The depth-first order is the one printed by `ex04` as "Recursive depth-first search"
    and by `ex06` as `MapDFS`.)

25. **The `frontier` set.** It holds the nodes to be examined in the next cycle: the
    neighbors of the nodes processed in the current cycle, i.e. the nodes one hop farther
    from the start. Replacing the frontier wholesale at each cycle is what makes the nodes
    come out in order of distance; the search ends when the frontier is empty.

26. **Greedy algorithm.** An algorithm that reaches the overall answer through a series of
    decisions, each of which takes the option that looks best locally at that moment,
    without reconsidering earlier choices.

27. **Dijkstra's algorithm.** It explores the paths that leave the starting node in order
    of increasing total distance, keeping the candidates in a priority queue ordered by
    path length. It repeatedly dequeues the shortest path. If the node at its end already
    has a fixed distance, the path is discarded; otherwise that path is the shortest route
    to the node, so the distance to the node is fixed and the path, extended by each arc
    that leaves the node toward a node not yet fixed, is put back in the queue. The first
    path dequeued that ends at the destination is the minimum path; if the queue runs out,
    there is no path.

28. **Priority queue during the trace of Figure 16-10.** Abbreviations: SF, Por(tland),
    Sea(ttle), Bos(ton), Den(ver), Dal(las), Chi(cago), Atl(anta), LA, NY. The queue is
    shown, head first, after each step has finished (after the arcs of the node have been
    processed, or after an ignored path has been dropped).

    | Step | Queue afterwards |
    |------|------------------|
    | Fix SF (0) | SF→Por (550), SF→Den (954), SF→Dal (1468) |
    | Dequeue SF→Por, fix Portland (550) | SF→Por→Sea (680), SF→Den (954), SF→Dal (1468) |
    | Dequeue SF→Por→Sea, fix Seattle (680) | SF→Den (954), SF→Dal (1468), SF→Por→Sea→Bos (3169) |
    | Dequeue SF→Den, fix Denver (954) | SF→Dal (1468), SF→Den→Dal (1604), SF→Den→Chi (1861), SF→Por→Sea→Bos (3169) |
    | Dequeue SF→Dal, fix Dallas (1468) | SF→Den→Dal (1604), SF→Den→Chi (1861), SF→Dal→Atl (2193), SF→Dal→LA (2708), SF→Por→Sea→Bos (3169) |
    | Dequeue SF→Den→Dal, ignored | SF→Den→Chi (1861), SF→Dal→Atl (2193), SF→Dal→LA (2708), SF→Por→Sea→Bos (3169) |
    | Dequeue SF→Den→Chi, fix Chicago (1861) | SF→Dal→Atl (2193), SF→Den→Chi→Atl (2449), SF→Dal→LA (2708), SF→Por→Sea→Bos (3169) |
    | Dequeue SF→Dal→Atl, fix Atlanta (2193) | SF→Den→Chi→Atl (2449), SF→Dal→LA (2708), SF→Dal→Atl→NY (2949), SF→Por→Sea→Bos (3169) |
    | Dequeue SF→Den→Chi→Atl, ignored | SF→Dal→LA (2708), SF→Dal→Atl→NY (2949), SF→Por→Sea→Bos (3169) |
    | Dequeue SF→Dal→LA, fix Los Angeles (2708) | SF→Dal→Atl→NY (2949), SF→Por→Sea→Bos (3169) |
    | Dequeue SF→Dal→Atl→NY, fix New York (2949) | SF→Dal→Atl→NY→Bos (3140), SF→Por→Sea→Bos (3169) |
    | Dequeue SF→Dal→Atl→NY→Bos, fix Boston (3140) | SF→Por→Sea→Bos (3169) |

    (Produced by `ex09dijkstra` with trace level 2.)

29. **Shortest path from Portland to Atlanta** (output of `ex09dijkstra`, trace level 1):

    ```
    Fix the distance to Portland at 0
    Process the arcs out of Portland (San Francisco, Seattle)
      Enqueue the path: Portland -> San Francisco (550)
      Enqueue the path: Portland -> Seattle (130)
    Dequeue the shortest path: Portland -> Seattle (130)
    Fix the distance to Seattle at 130
    Process the arcs out of Seattle (Boston, Portland)
      Ignore Portland because its distance is known
      Enqueue the path: Portland -> Seattle -> Boston (2619)
    Dequeue the shortest path: Portland -> San Francisco (550)
    Fix the distance to San Francisco at 550
    Process the arcs out of San Francisco (Dallas, Denver, Portland)
      Ignore Portland because its distance is known
      Enqueue the path: Portland -> San Francisco -> Dallas (2018)
      Enqueue the path: Portland -> San Francisco -> Denver (1504)
    Dequeue the shortest path: Portland -> San Francisco -> Denver (1504)
    Fix the distance to Denver at 1504
    Process the arcs out of Denver (Chicago, Dallas, San Francisco)
      Ignore San Francisco because its distance is known
      Enqueue the path: Portland -> San Francisco -> Denver -> Chicago (2411)
      Enqueue the path: Portland -> San Francisco -> Denver -> Dallas (2154)
    Dequeue the shortest path: Portland -> San Francisco -> Dallas (2018)
    Fix the distance to Dallas at 2018
    Process the arcs out of Dallas (Atlanta, Denver, Los Angeles, San Francisco)
      Ignore Denver because its distance is known
      Ignore San Francisco because its distance is known
      Enqueue the path: Portland -> San Francisco -> Dallas -> Atlanta (2743)
      Enqueue the path: Portland -> San Francisco -> Dallas -> Los Angeles (3258)
    Dequeue the shortest path: Portland -> San Francisco -> Denver -> Dallas (2154)
      Ignore Dallas because its distance is known
    Dequeue the shortest path: Portland -> San Francisco -> Denver -> Chicago (2411)
    Fix the distance to Chicago at 2411
    Process the arcs out of Chicago (Atlanta, Denver)
      Ignore Denver because its distance is known
      Enqueue the path: Portland -> San Francisco -> Denver -> Chicago -> Atlanta (2999)
    Dequeue the shortest path: Portland -> Seattle -> Boston (2619)
    Fix the distance to Boston at 2619
    Process the arcs out of Boston (New York, Seattle)
      Ignore Seattle because its distance is known
      Enqueue the path: Portland -> Seattle -> Boston -> New York (2810)
    Dequeue the shortest path: Portland -> San Francisco -> Dallas -> Atlanta (2743)
    Fix the distance to Atlanta at 2743
    ```

    The shortest path is Portland → San Francisco → Dallas → Atlanta, 2743 miles. (The
    mileages are those of Figure 16-5, with one exception: the figure prints 599 for
    Atlanta–Chicago, but the trace of Figure 16-10 goes from Chicago at 1861 to Atlanta at
    2449, which is 588 miles. This trace uses 588, to agree with Figure 16-10; with 599 the
    only difference would be the path through Chicago, enqueued at 3010 instead of 2999.
    The result is the same.)

30. **Inserting 1521.** The new node becomes the left child of 1861 (next free position on
    the bottom level). 1521 < 1861, so they are exchanged; 1521 < 1604, so it is exchanged
    again and reaches the root:

    ```
                 1521
               /      \
           2193        1604
          /    \       /
       3169    2708  1861
    ```

    As a heap: 1521, 2193, 1604, 3169, 2708, 1861.

31. **Heaps and partially ordered trees.** A heap is an array-based representation of a
    partially ordered tree: the nodes are stored level by level, left to right, in the
    first *N* elements of an array, so that the node at index *n* has its parent at
    (*n* − 1) / 2 and its children at 2*n* + 1 and 2*n* + 2. The tree is the concept; the
    heap is the usual way to implement it without pointers.
