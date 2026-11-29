# Disjoint Set Union (DSU)

A small C++ repository for learning **Disjoint Set Union**, also called a
**Union-Find** structure. DSU maintains groups of elements and answers:

- Are two elements in the same group?
- Merge two groups?
- How many components remain?

It is useful for dynamic connectivity problems, especially with undirected
graphs.

## Repository files

| File | Purpose |
|---|---|
| [`00_dsu.cpp`](00_dsu.cpp) | Basic DSU implementation |
| [`01_rank_union_and_path_compression.cpp`](01_rank_union_and_path_compression.cpp) | Optimized DSU with rank and path compression |

## How DSU works

Each element has a parent. The parent of an element is another element in the
same set. The element whose parent is itself is the representative, or root,
of that set.

```mermaid
flowchart TD
    0["0 (root)"]
    1["1"]
    2["2"]
    3["3"]
    4["4"]

    1 --> 0
    2 --> 1
    3 --> 2
    4 --> 3
```

The structure above represents one set containing `0, 1, 2, 3, 4`.

## Core operations

### `find(x)`

Returns the root of the set containing `x`.

```text
find(4) -> find(3) -> find(2) -> find(1) -> 0
```

With path compression, every element visited during `find(4)` is attached
directly to root `0`, making later searches faster.

### `union(x, y)` / `unite(x, y)`

1. Find the roots of `x` and `y`.
2. If the roots are different, connect the two sets.
3. If they are already the same, no merge is needed.

With union by rank, attach the shorter tree under the taller tree. This keeps
the structure shallow.

### `connected(x, y)`

Returns `true` when `find(x) == find(y)`.

## Example

Starting with seven separate elements:

```text
{0} {1} {2} {3} {4} {5} {6}
```

Performing:

```cpp
unionByRank(0, 1);
unionByRank(2, 3);
unionByRank(4, 5);
unionByRank(0, 2);
unionByRank(0, 4);
```

creates:

```text
{0, 1, 2, 3, 4, 5} {6}
```

Therefore:

```cpp
connected(1, 5); // true
connected(1, 6); // false
```

The second example program prints:

```text
1
0
```

## Two implementations

### Basic DSU

[`00_dsu.cpp`](00_dsu.cpp) initializes each element as its own parent and
merges sets without balancing:

```cpp
int find(int x)
{
    if (x == parent[x])
        return x;
    return find(parent[x]);
}

void unite(int x, int y)
{
    int xParent = find(x);
    int yParent = find(y);

    if (xParent != yParent)
        parent[yParent] = xParent;
}
```

This is easy to understand but can produce a long chain. In the worst case,
`find` is `O(n)`.

### Optimized DSU

[`01_rank_union_and_path_compression.cpp`](01_rank_union_and_path_compression.cpp)
uses:

- **Union by rank:** joins a smaller/rank-lower root below a larger/rank-higher
  root.
- **Path compression:** changes visited nodes to point directly to the root.

```cpp
int find(int x)
{
    if (x == parent[x])
        return x;
    return parent[x] = find(parent[x]);
}
```

```cpp
if (rank[xPar] > rank[yPar])
    parent[yPar] = xPar;
else if (rank[yPar] > rank[xPar])
    parent[xPar] = yPar;
else
{
    parent[yPar] = xPar;
    rank[xPar]++;
}
```

With both optimizations, each operation is effectively
**O(alpha(n)) amortized**, where `alpha(n)` is the inverse Ackermann function.
For practical limits, it behaves almost like constant time.

## Rank or size?

Two common union strategies are possible:

- **Union by rank:** attach by estimated tree height.
- **Union by size:** attach the smaller set below the larger set.

Union by size is often simpler and is just as effective. For DSU, either
strategy can be used with path compression.

## Common applications

### 1. Detect a cycle in an undirected graph

Process each edge `(u, v)`:

```cpp
if (dsu.connected(u, v))
    // edge creates a cycle
else
    dsu.union(u, v);
```

If the endpoints already belong to the same component, the edge forms a cycle.

### 2. Count connected components

Initialize `components = n`. For every successful union of two different sets,
decrement `components` by one.

### 3. Dynamic connectivity

Answer whether two nodes are connected after a series of edges are added.
DSU does not support removing edges.

### 4. Kruskal's minimum spanning tree

Sort edges by weight. Add an edge when its endpoints are in different sets.
Stop after adding `n - 1` edges.

## Limitations

- Supports **union** and **find**, not arbitrary set splitting.
- Works naturally with **undirected** graph connectivity.
- Edge deletion is not supported efficiently.
- Elements need valid indices for array/vector-based implementations.

## Build and run

Compile the basic example:

```bash
g++-16 --std=c++23 -O2 00_dsu.cpp -o 00_dsu
./00_dsu
```

Compile the optimized example:

```bash
g++-16 --std=c++23 01_rank_union_and_path_compression.cpp -o 01_union_by_rank
./01_union_by_rank
```

## Practice problems

Start with cycle detection and component counting, then move to spanning trees
and harder offline queries.

| Problem | DSU concept |
|---|---|
| [Redundant Connection - LeetCode 684](https://leetcode.com/problems/redundant-connection/) | Cycle detection |
| [Number of Provinces - LeetCode 547](https://leetcode.com/problems/number-of-provinces/) | Connected components |
| [Accounts Merge - LeetCode 721](https://leetcode.com/problems/accounts-merge/) | Grouping related elements |
| [Surrounded Regions - LeetCode 130](https://leetcode.com/problems/surrounded-regions/) | DSU or connectivity traversal |
| [Min Cost to Connect All Points - LeetCode 1584](https://leetcode.com/problems/min-cost-to-connect-all-points/) | Kruskal-style MST |
| [Graph Valid Tree - LeetCode 261](https://leetcode.com/problems/graph-valid-tree/) | Cycle + component check |
| [Disjoint Set: Union and Find - GeeksforGeeks](https://www.geeksforgeeks.org/disjoint-set-data-structures/) | Implementation reference |
| [Road Reparation - CSES](https://cses.fi/problemset/task/1675) | Minimum spanning tree |
