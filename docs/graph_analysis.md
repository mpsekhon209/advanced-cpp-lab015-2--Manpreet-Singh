# Graph Theory Laboratory

## Objective
This lab introduces a simple graph representation and explores core graph operations and algorithms.

## Required operations
Students must implement:

- addVertex
- addEdge
- removeVertex
- removeEdge
- containsVertex
- containsEdge
- neighbors
- weight
- BFS
- DFS
- hasPath
- shortestPath

## Analysis expectations
Students should explain:

- the adjacency list representation and its benefits;
- the time complexity of graph traversal operations;
- the difference between BFS and DFS;
- why shortest path is more complex than connectivity testing;
- how edge weights affect shortest path calculations;
- how graph algorithms scale for large networks.

## Big-O focus
Students should discuss:

- vertex insertion and lookup cost;
- adjacency list traversal cost;
- BFS and DFS complexity;
- path detection and shortest-path complexity;
- space complexity for a sparse graph representation.

## Short writing prompt
Explain why adjacency lists are often preferred over adjacency matrices for sparse graphs, and describe a scenario where a weighted graph is more realistic than an unweighted one.

## Implementation and complexity
This graph is directed: an edge from `A` to `B` does not imply an edge from
`B` to `A`. Each vertex maps to a list of its outgoing neighbors, while a
separate hash map stores each edge's weight. This uses O(V + E) space and is
well suited to sparse graphs; an adjacency matrix uses O(V^2) space, even when
most possible edges are absent.

Vertex insertion and membership lookup take average O(1) time with the hash
table. Adding an edge is average O(1) apart from checking the source's
neighbors, which takes O(degree(source)); removing a vertex scans the graph
and takes O(V + E). Edge membership and removal take O(degree(source)), and
retrieving a vertex's neighbors takes O(degree(vertex)) to copy the list.

BFS explores neighbors level by level and DFS follows one branch before
backtracking. Both take O(V + E) time and O(V) additional space over the
reachable subgraph. Path detection uses BFS, so it has the same complexity.

Shortest path is more involved than connectivity because edge weights affect
which route is cheapest; the fewest-edge route is not necessarily the
lowest-cost route. This implementation uses Bellman-Ford, which supports
negative edge weights and takes O(VE) time and O(V) auxiliary space. If a
negative-weight cycle can affect the requested destination, no finite
shortest path exists and the operation reports that condition. For networks
with nonnegative weights, Dijkstra's algorithm is generally more efficient.

For example, a road network can model intersections as vertices and roads as
weighted directed edges whose weights represent travel time. A route with more
roads may still be faster if its individual roads have lower travel times.
