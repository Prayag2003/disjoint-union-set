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
flowchart LR
    subgraph Before["Before find(4)"]
        B4["4"] --> B3["3"]
        B3 --> B2["2"]
        B2 --> B1["1"]
        B1 --> B0["0 (root)"]
    end

    subgraph After["After find(4)"]
        A4["4"] --> A0["0 (root)"]
        A3["3"] --> A0
        A2["2"] --> A0
        A1["1"] --> A0
    end

    Before -.-> After
```

The structure represents one set containing `0, 1, 2, 3, 4`. Path
compression makes later searches faster by shortening the path to the root.

```mermaid
flowchart TD
    subgraph Sets["Two sets"]
        direction LR
        subgraph S1["Set A"]
            A1["1"] --> A0["0 (root)"]
            A2["2"] --> A0
        end
        subgraph S2["Set B"]
            B4["4"] --> B3["3 (root)"]
            B5["5"] --> B3
        end
    end

    M["union(2, 5)"] --> R["One set: root 0"]
    Sets --> M
```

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

## Time and space complexity

Let `n` be the number of elements and `m` be the number of operations.

| Implementation | Initialization | `find` | `union` / `unite` | `connected` | Space |
|---|---:|---:|---:|---:|---:|
| Basic DSU | `O(n)` | `O(n)` worst case | `O(n)` worst case | `O(n)` | `O(n)` |
| DSU with union by rank | `O(n)` | `O(log n)` worst case | `O(log n)` worst case | `O(log n)` | `O(n)` |
| Union by rank + path compression | `O(n)` | `O(alpha(n))` amortized | `O(alpha(n))` amortized | `O(alpha(n))` amortized | `O(n)` |

Without path compression, union by rank keeps the tree height at
`O(log n)`, while path compression reduces the cost of repeated searches.
Together, an order of `m` operations is processed in
`O(m * alpha(n))` amortized time.

`alpha(n)` is the inverse Ackermann function. It grows extremely slowly and
is effectively constant for all realistic input sizes.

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
