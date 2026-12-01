# OI Wiki in English: Competitive Programming Reference with Tested C++ Templates and Practice Problems

An English competitive programming reference for olympiad (OI), ICPC and online contest programmers. Each topic gives the core idea, the complexity, the traps that cost people accepted verdicts, a link to a tested C++17 template in this repo, and a ladder of practice problems from the CSES Problem Set and AtCoder. It is for students preparing for USACO, IOI, ICPC or Codeforces and AtCoder rounds, and for interview candidates who want contest-level depth.

This is an independent, original reference written in English. It is not a translation of any other wiki.

Last reviewed: December 2026

## Table of Contents

- [Quick start](#quick-start)
- [Reading the constraints](#reading-the-constraints)
- [The templates in this repo](#the-templates-in-this-repo)
- [1. Foundations](#1-foundations)
- [2. Sorting, searching and greedy](#2-sorting-searching-and-greedy)
- [3. Range queries](#3-range-queries)
- [4. Graphs](#4-graphs)
- [5. Trees](#5-trees)
- [6. Dynamic programming](#6-dynamic-programming)
- [7. Number theory and combinatorics](#7-number-theory-and-combinatorics)
- [8. Strings](#8-strings)
- [9. Geometry](#9-geometry)
- [10. Advanced techniques](#10-advanced-techniques)
- [Contest strategy](#contest-strategy)
- [Debugging a wrong answer](#debugging-a-wrong-answer)
- [Where to compete: judges compared](#where-to-compete-judges-compared)
- [A training roadmap](#a-training-roadmap)
- [FAQ](#faq)
- [Where to go next](#where-to-go-next)
- [Contributing](#contributing)
- [More free resources](#more-free-resources)

## Quick start

1. Copy [`templates/main_template.cpp`](templates/main_template.cpp) as your contest starting file.
2. Compile with warnings and sanitizers while testing, and with `-O2` for timing:

```bash
# Linux or a GCC install on macOS (needed for <bits/stdc++.h>):
g++ -std=c++17 -O2 -Wall -Wextra -o main main.cpp

# While debugging: catch out-of-bounds and undefined behaviour
g++ -std=c++17 -g -Wall -Wextra -fsanitize=address,undefined -D_GLIBCXX_DEBUG -o main main.cpp

./main < input.txt
```

On macOS, `g++` is usually Apple Clang, which does not ship `<bits/stdc++.h>`. Either install GCC with Homebrew (`brew install gcc`, then use `g++-<version>`) or replace that line with the specific headers you need (the templates in this repo include only standard headers, so they compile with both GCC and Clang).

3. Paste the template you need from [`templates/`](templates/) above `solve()`.
4. Run the template tests once to see that everything compiles on your machine:

```bash
clang++ -std=c++17 -O2 -Wall -Wextra -o cp_tests tests/test_all.cpp && ./cp_tests
```

## Reading the constraints

Judges allow roughly 10^8 simple operations per second in C++ (a rule of thumb; real speed depends on memory access and the judge). The input size tells you the intended complexity:

| n up to | Intended complexity | Typical techniques |
|---------|--------------------|--------------------|
| 10 | O(n!) or O(n^6) | Permutations, brute force |
| 20 | O(2^n · n) | Bitmask DP, subsets |
| 40 | O(2^(n/2)) | Meet in the middle |
| 500 | O(n^3) | Floyd-Warshall, interval DP |
| 5,000 | O(n^2) | 2-D DP, all pairs |
| 2·10^5 - 10^6 | O(n log n) or O(n) | Sorting, segment trees, BFS/DFS, two pointers |
| 10^9 - 10^18 | O(log n) or O(sqrt n) | Binary search, math, matrix exponentiation |

Other numbers that matter:

| Fact | Value |
|------|-------|
| `int` range | about ±2.1·10^9 |
| `long long` range | about ±9.2·10^18 |
| Product of two values up to 10^9 | Needs `long long` |
| Product of two values up to 10^18 | Needs `__int128` or modular tricks |
| `log2(10^6)` | about 20 |
| Memory for 10^7 `int`s | about 40 MB |
| Default stack on many local machines | 8 MB (deep recursion can crash locally but pass on the judge) |

## The templates in this repo

Every template is header-only C++17, uses only standard headers, and is checked against brute force on random inputs in [`tests/test_all.cpp`](tests/test_all.cpp).

| File | Contents | Complexity |
|------|----------|------------|
| [`dsu.hpp`](templates/dsu.hpp) | Disjoint set union (path halving, union by size) | ~O(α(n)) per op |
| [`fenwick.hpp`](templates/fenwick.hpp) | Fenwick tree: point add, prefix/range sum, lower_bound on prefix sums | O(log n) |
| [`segment_tree_lazy.hpp`](templates/segment_tree_lazy.hpp) | Lazy segment tree: range add, range sum, range min | O(log n) |
| [`sparse_table.hpp`](templates/sparse_table.hpp) | Static range min/max/gcd | O(n log n) build, O(1) query |
| [`graphs.hpp`](templates/graphs.hpp) | Dijkstra, 0-1 BFS, topological sort, Tarjan SCC, bridges, LCA (binary lifting), Dinic max flow | See each section |
| [`modint.hpp`](templates/modint.hpp) | Fast power, modular inverse, factorial-based nCr, extended Euclid | O(log mod) |
| [`sieve.hpp`](templates/sieve.hpp) | Linear sieve with smallest prime factor, factorisation | O(n) |
| [`matrix.hpp`](templates/matrix.hpp) | Matrix multiply and power modulo m | O(k^3 log e) |
| [`strings.hpp`](templates/strings.hpp) | Prefix function, KMP search, Z-function, Manacher, rolling hash mod 2^61-1 | O(n) |
| [`geometry.hpp`](templates/geometry.hpp) | Cross product, orientation, polygon area, convex hull, segment intersection | O(n log n) hull |
| [`main_template.cpp`](templates/main_template.cpp) | Fast I/O starter with multi-test loop | |

---

## 1. Foundations

### Fast input and output

```cpp
ios::sync_with_stdio(false);
cin.tie(nullptr);
```

- Use `'\n'` instead of `endl`; `endl` flushes the buffer every time.
- Do not mix `scanf`/`printf` with `cin`/`cout` after turning off synchronisation.
- For interactive problems, *do* flush after each query (`cout << ... << endl;` or `cout.flush()`).

### Overflow

The most common wrong answer in contests. Rules:

- If any intermediate value can exceed about 2·10^9, use `long long` for it, including loop accumulators and the result of multiplying two `int`s: write `1LL * a * b`.
- `accumulate(v.begin(), v.end(), 0)` sums in `int` because the initial value is `int`; use `0LL`.
- `(a - b) % m` can be negative in C++. Use `((a - b) % m + m) % m`.

### Prefix sums and difference arrays

```cpp
// prefix[i] = a[0] + ... + a[i-1]; sum of a[l..r) = prefix[r] - prefix[l]
vector<long long> prefix(n + 1, 0);
for (int i = 0; i < n; ++i) prefix[i + 1] = prefix[i] + a[i];

// Difference array: add v to a[l..r) for many updates, then rebuild once in O(n)
vector<long long> diff(n + 1, 0);
diff[l] += v; diff[r] -= v;
for (int i = 1; i < n; ++i) diff[i] += diff[i - 1];   // diff[i] is now the total added to a[i]
```

2-D prefix sums use inclusion-exclusion: `S[r2][c2] - S[r1][c2] - S[r2][c1] + S[r1][c1]`.

### Bit tricks

| Expression | Meaning |
|------------|---------|
| `x & -x` | Lowest set bit |
| `x & (x - 1)` | Clear the lowest set bit |
| `__builtin_popcount(x)` / `__builtin_popcountll(x)` | Number of set bits (GCC/Clang) |
| `__builtin_ctz(x)` | Trailing zeros (x != 0) |
| `31 - __builtin_clz(x)` | floor(log2 x) for x > 0 |
| `for (int s = m; s; s = (s - 1) & m)` | Iterate over all non-empty submasks of `m` |

### Practice

[Weird Algorithm](https://cses.fi/problemset/task/1068), [Missing Number](https://cses.fi/problemset/task/1083), [Repetitions](https://cses.fi/problemset/task/1069), [Increasing Array](https://cses.fi/problemset/task/1094), [Bit Strings](https://cses.fi/problemset/task/1617), [Trailing Zeros](https://cses.fi/problemset/task/1618), [Apple Division](https://cses.fi/problemset/task/1623), [Static Range Sum Queries](https://cses.fi/problemset/task/1646), [Forest Queries](https://cses.fi/problemset/task/1652)

---

## 2. Sorting, searching and greedy

### Binary search on the answer

If "can we do it with value x?" is monotonic (false, false, ..., true, true), binary search the smallest x that works:

```cpp
long long lo = 0, hi = 2e18;              // hi must be a value that surely works
while (lo < hi) {
    long long mid = lo + (hi - lo) / 2;
    if (feasible(mid)) hi = mid; else lo = mid + 1;
}
// lo is the smallest feasible value
```

Typical feasibility checks are greedy: "how many machines-seconds", "how many groups if each sum is at most x".

### Two pointers and sliding windows

When the condition is monotonic in the window (adding elements only makes it "more" true), move the right pointer forward and advance the left pointer while the window is invalid. Each pointer moves at most n times: O(n).

For the maximum or minimum of every window of size k, keep a deque of indices with monotonic values:

```cpp
deque<int> dq;  // indices, values increasing from front to back (for minimum)
for (int i = 0; i < n; ++i) {
    while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
    dq.push_back(i);
    if (dq.front() <= i - k) dq.pop_front();
    if (i >= k - 1) answer.push_back(a[dq.front()]);
}
```

### Greedy: how to convince yourself

Greedy algorithms are fast to write and easy to get wrong. Before submitting:

1. Try an **exchange argument**: take an optimal solution that differs from yours at the first choice and show swapping in your choice does not make it worse.
2. **Brute-force small cases** (n ≤ 8) and compare with your greedy on thousands of random inputs. This catches most wrong greedy ideas in minutes.

Classic greedy rules: sort intervals by **end** to choose the most non-overlapping ones; sort tasks by **duration** to minimise total waiting time; to merge piles cheaply, always merge the two smallest (Huffman).

### Ordered sets with order statistics (GCC only)

```cpp
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
// s.find_by_order(k): iterator to the k-th smallest (0-based); s.order_of_key(x): count of elements < x
```

Use `pair<value, unique_id>` to store duplicates. Documentation: [GNU policy-based data structures](https://gcc.gnu.org/onlinedocs/libstdc++/manual/policy_data_structures.html).

### Hash maps and anti-hash tests

`unordered_map<long long, ...>` with the default hash can be attacked with crafted inputs on judges that allow hacks, making it O(n) per operation. Use a randomised hash:

```cpp
struct SplitMix64Hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t seed = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + seed);
    }
};
unordered_map<long long, int, SplitMix64Hash> counts;
```

Or simply use `map` (O(log n), never attacked), or sort and compress coordinates.

### Practice

[Distinct Numbers](https://cses.fi/problemset/task/1621), [Ferris Wheel](https://cses.fi/problemset/task/1090), [Movie Festival](https://cses.fi/problemset/task/1629), [Sum of Two Values](https://cses.fi/problemset/task/1640), [Maximum Subarray Sum](https://cses.fi/problemset/task/1643), [Stick Lengths](https://cses.fi/problemset/task/1074), [Factory Machines](https://cses.fi/problemset/task/1620), [Array Division](https://cses.fi/problemset/task/1085), [Subarray Sums I](https://cses.fi/problemset/task/1660), [Subarray Sums II](https://cses.fi/problemset/task/1661), [Subarray Divisibility](https://cses.fi/problemset/task/1662), [Nearest Smaller Values](https://cses.fi/problemset/task/1645), [Sum of Three Values](https://cses.fi/problemset/task/1641), [Room Allocation](https://cses.fi/problemset/task/1164), [Sliding Window Minimum](https://cses.fi/problemset/task/3221), [Sliding Window Median](https://cses.fi/problemset/task/1076)

---

## 3. Range queries

### Which structure?

| Need | Use | Build | Query | Update |
|------|-----|-------|-------|--------|
| Static sums | Prefix sums | O(n) | O(1) | none |
| Static min/max/gcd | Sparse table | O(n log n) | O(1) | none |
| Point update, prefix/range sum | Fenwick tree | O(n log n) | O(log n) | O(log n) |
| Any associative operation, point update | Segment tree | O(n) | O(log n) | O(log n) |
| Range update + range query | Lazy segment tree | O(n) | O(log n) | O(log n) |
| Range add + point query only | Fenwick on a difference array | O(n log n) | O(log n) | O(log n) |
| Offline distinct-count queries | Sort queries + Fenwick, or Mo's algorithm | | O((n + q) log n) / O((n + q) sqrt n) | |

### Fenwick tree in one picture

Index `i` (1-based) is responsible for the range `(i - lowbit(i), i]`. Adding walks up with `i += i & -i`; prefix sums walk down with `i -= i & -i`. Both visit O(log n) nodes. The template also has `lower_bound(target)`, which finds the first prefix reaching `target` in O(log n), useful for "k-th remaining element" problems.

### Segment tree with lazy propagation

A lazy tag on a node means "this whole segment still owes an update to its children". Before visiting children, **push** the tag down; after updating children, **pull** the combined value up. Most lazy-tree bugs are a missing push in either the update or the query path, or a tag applied with the wrong segment length. The template supports range add with both range sum and range min; for range *assignment*, store an "assigned value or none" tag and make assignment override pending additions.

### Coordinate compression

When values are huge (up to 10^9) but few (up to 2·10^5), map them to 0..k-1:

```cpp
vector<int> xs = values;
sort(xs.begin(), xs.end());
xs.erase(unique(xs.begin(), xs.end()), xs.end());
auto id = [&](int v) { return int(lower_bound(xs.begin(), xs.end(), v) - xs.begin()); };
```

### Practice

[Static Range Sum Queries](https://cses.fi/problemset/task/1646), [Static Range Minimum Queries](https://cses.fi/problemset/task/1647), [Dynamic Range Sum Queries](https://cses.fi/problemset/task/1648), [Dynamic Range Minimum Queries](https://cses.fi/problemset/task/1649), [Range Xor Queries](https://cses.fi/problemset/task/1650), [Range Update Queries](https://cses.fi/problemset/task/1651), [Hotel Queries](https://cses.fi/problemset/task/1143), [List Removals](https://cses.fi/problemset/task/1749), [Salary Queries](https://cses.fi/problemset/task/1144), [Range Updates and Sums](https://cses.fi/problemset/task/1735), [Subarray Sum Queries](https://cses.fi/problemset/task/1190), [Distinct Values Queries](https://cses.fi/problemset/task/1734)

---

## 4. Graphs

### Choosing a shortest-path algorithm

| Graph | Algorithm | Complexity | Template |
|-------|-----------|------------|----------|
| Unweighted | BFS | O(V + E) | (few lines; see below) |
| Weights 0 or 1 | 0-1 BFS with a deque | O(V + E) | `zero_one_bfs` |
| Non-negative weights | Dijkstra with a binary heap | O((V + E) log V) | `dijkstra` |
| Negative weights, single source | Bellman-Ford (detects negative cycles) | O(V · E) | |
| All pairs, V ≤ ~500 | Floyd-Warshall | O(V^3) | |
| DAG | Relax edges in topological order | O(V + E) | `topo_sort` |

BFS template for grids:

```cpp
const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
vector<vector<int>> dist(R, vector<int>(C, -1));
queue<pair<int, int>> q;
dist[sr][sc] = 0; q.push({sr, sc});
while (!q.empty()) {
    auto [r, c] = q.front(); q.pop();
    for (int d = 0; d < 4; ++d) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= R || nc < 0 || nc >= C || grid[nr][nc] == '#' || dist[nr][nc] != -1) continue;
        dist[nr][nc] = dist[r][c] + 1;
        q.push({nr, nc});
    }
}
```

Dijkstra traps: use `long long` distances; skip stale heap entries (`if (d != dist[u]) continue;`); never use it with negative edges.

### Connectivity toolkit

| Question | Tool |
|----------|------|
| Are u and v connected, with edges only added? | DSU |
| Count components | DSU or one BFS/DFS per unvisited node |
| Edges whose removal disconnects the graph | Bridges (`find_bridges`, low-link) |
| Vertices whose removal disconnects the graph | Articulation points (same low-link idea, condition `low[v] >= tin[u]`) |
| Groups where everyone reaches everyone (directed) | SCC (`SCC`, Tarjan) |
| Boolean constraints "a or b" | 2-SAT = SCC on the implication graph |
| Order respecting dependencies | Topological sort (`topo_sort`) |
| Walk using every edge once | Euler path/circuit (Hierholzer) |
| Cheapest set of edges connecting everything | MST: Kruskal (sort + DSU) or Prim |

### Flows and matchings

Max flow equals min cut. Dinic's algorithm (in `graphs.hpp`) is fast enough for most contest graphs up to a few thousand vertices. Common modelling tricks:

- **Bipartite matching**: source → left side (capacity 1), left → right for allowed pairs (1), right → sink (1).
- **Vertex capacities**: split each vertex into `in` and `out` with an edge of that capacity.
- **Edge-disjoint paths**: unit capacities; the flow value is the number of paths.
- **Min cut edges**: after max flow, the cut is between vertices reachable from the source in the residual graph and the rest.

### Practice

Traversal and BFS: [Counting Rooms](https://cses.fi/problemset/task/1192), [Labyrinth](https://cses.fi/problemset/task/1193), [Building Roads](https://cses.fi/problemset/task/1666), [Message Route](https://cses.fi/problemset/task/1667), [Building Teams](https://cses.fi/problemset/task/1668), [Round Trip](https://cses.fi/problemset/task/1669), [Monsters](https://cses.fi/problemset/task/1194)

Shortest paths: [Shortest Routes I](https://cses.fi/problemset/task/1671), [Shortest Routes II](https://cses.fi/problemset/task/1672), [High Score](https://cses.fi/problemset/task/1673), [Flight Discount](https://cses.fi/problemset/task/1195), [Cycle Finding](https://cses.fi/problemset/task/1197), [Flight Routes](https://cses.fi/problemset/task/1196)

DAGs and SCC: [Course Schedule](https://cses.fi/problemset/task/1679), [Longest Flight Route](https://cses.fi/problemset/task/1680), [Game Routes](https://cses.fi/problemset/task/1681), [Flight Routes Check](https://cses.fi/problemset/task/1682), [Planets and Kingdoms](https://cses.fi/problemset/task/1683), [Giant Pizza](https://cses.fi/problemset/task/1684), [Coin Collector](https://cses.fi/problemset/task/1686)

Trees of edges, flows and paths: [Road Reparation](https://cses.fi/problemset/task/1675), [Road Construction](https://cses.fi/problemset/task/1676), [Necessary Roads](https://cses.fi/problemset/task/2076), [Necessary Cities](https://cses.fi/problemset/task/2077), [Mail Delivery](https://cses.fi/problemset/task/1691), [Download Speed](https://cses.fi/problemset/task/1694), [Police Chase](https://cses.fi/problemset/task/1695), [School Dance](https://cses.fi/problemset/task/1696), [Distinct Routes](https://cses.fi/problemset/task/1711)

---

## 5. Trees

A tree with n vertices has n - 1 edges and exactly one path between any two vertices. That makes many problems solvable with one DFS.

| Technique | Use it for |
|-----------|------------|
| DFS with parent | Subtree sizes, depths, subtree sums |
| Tree DP | Maximum matching, independent set, "choose nodes with constraints" |
| Two BFS/DFS passes | Diameter: farthest node from any node, then farthest from that |
| Rerooting | Answer for every possible root in O(n) total (e.g. sum of distances to all nodes) |
| Binary lifting (`LCA`) | LCA, k-th ancestor, distance between nodes in O(log n) |
| Euler tour (entry/exit times) | Subtree = contiguous range, so subtree queries become range queries |
| Heavy-light decomposition | Path queries with updates in O(log^2 n) |
| Centroid decomposition | Counting paths with a property, e.g. fixed length |
| Small-to-large merging | Merging sets up the tree in O(n log^2 n) or O(n log n) |

Euler tour in a few lines:

```cpp
int timer = 0;
vector<int> tin(n), tout(n);
void dfs(int u, int p) {             // recursive; for depth up to ~10^5-10^6 check stack limits
    tin[u] = timer++;
    for (int v : adj[u]) if (v != p) dfs(v, u);
    tout[u] = timer;                  // subtree of u is [tin[u], tout[u])
}
```

### Practice

[Subordinates](https://cses.fi/problemset/task/1674), [Tree Matching](https://cses.fi/problemset/task/1130), [Tree Diameter](https://cses.fi/problemset/task/1131), [Tree Distances I](https://cses.fi/problemset/task/1132), [Tree Distances II](https://cses.fi/problemset/task/1133), [Company Queries I](https://cses.fi/problemset/task/1687), [Company Queries II](https://cses.fi/problemset/task/1688), [Distance Queries](https://cses.fi/problemset/task/1135), [Counting Paths](https://cses.fi/problemset/task/1136), [Subtree Queries](https://cses.fi/problemset/task/1137), [Path Queries](https://cses.fi/problemset/task/1138), [Distinct Colors](https://cses.fi/problemset/task/1139), [Finding a Centroid](https://cses.fi/problemset/task/2079)

---

## 6. Dynamic programming

### The recipe

1. **State**: the minimum information that determines the rest of the answer. Write it as one sentence.
2. **Transition**: how a state is computed from smaller states.
3. **Base cases** and the **answer** location.
4. **Order**: loop so that dependencies are computed first, or memoise recursion.
5. **Complexity** = number of states × cost per transition. If it is too large, look for a smaller state or a faster transition.

### Families

| Family | State example | Classic problem |
|--------|---------------|-----------------|
| Linear | `dp[i]` = best for prefix i | Frog jumps, coin change |
| Knapsack | `dp[w]` = best value with weight w | 0/1 knapsack (loop w downwards), unbounded (upwards) |
| Two sequences | `dp[i][j]` over prefixes | LCS, edit distance |
| Interval | `dp[l][r]` over a segment | Removal game, merging stones |
| Bitmask | `dp[mask][last]` | Hamiltonian paths, assignment, TSP for n ≤ 20 |
| Digit | `dp[pos][tight][state]` | Count numbers ≤ N with a digit property |
| Tree | `dp[v][taken]` | Matching, independent set on trees |
| Profile / broken profile | `dp[col][mask]` | Tilings of a grid |
| Probability / expectation | `dp[state]` = expected value | Dice, random walks |

Knapsack direction in one line each:

```cpp
for (auto [w, v] : items) for (int c = W; c >= w; --c) dp[c] = max(dp[c], dp[c - w] + v);  // each item once
for (auto [w, v] : items) for (int c = w; c <= W; ++c) dp[c] = max(dp[c], dp[c - w] + v);  // unlimited copies
```

Bitmask DP for counting Hamiltonian paths from 0 to n-1:

```cpp
// dp[mask][v] = number of paths starting at 0, visiting exactly 'mask', ending at v
dp[1][0] = 1;
for (int mask = 1; mask < (1 << n); ++mask)
    for (int v = 0; v < n; ++v) if (dp[mask][v] && (mask >> v & 1))
        for (int u : adj[v]) if (!(mask >> u & 1))
            dp[mask | 1 << u][u] = (dp[mask | 1 << u][u] + dp[mask][v]) % MOD;
```

### Speed-ups worth knowing by name

| Optimisation | When it applies | Result |
|--------------|-----------------|--------|
| Prefix sums over the transition | `dp[i] = sum of dp[j]` over a range | Removes a factor of n |
| Monotonic deque | `dp[i] = min over a sliding window of dp[j] + cost` | O(n) |
| Convex hull trick / Li Chao tree | Transition is a min of linear functions | O(n log n) |
| Divide and conquer optimisation | Optimal split point is monotonic | O(k n log n) |
| Knuth's optimisation | Interval DP with quadrangle inequality | O(n^2) instead of O(n^3) |
| Bitset | Boolean subset-sum style transitions | Divides work by 64 |

### Practice

CSES: [Dice Combinations](https://cses.fi/problemset/task/1633), [Minimizing Coins](https://cses.fi/problemset/task/1634), [Coin Combinations I](https://cses.fi/problemset/task/1635), [Coin Combinations II](https://cses.fi/problemset/task/1636), [Removing Digits](https://cses.fi/problemset/task/1637), [Grid Paths I](https://cses.fi/problemset/task/1638), [Book Shop](https://cses.fi/problemset/task/1158), [Array Description](https://cses.fi/problemset/task/1746), [Edit Distance](https://cses.fi/problemset/task/1639), [Rectangle Cutting](https://cses.fi/problemset/task/1744), [Money Sums](https://cses.fi/problemset/task/1745), [Removal Game](https://cses.fi/problemset/task/1097), [Two Sets II](https://cses.fi/problemset/task/1093), [Increasing Subsequence](https://cses.fi/problemset/task/1145), [Projects](https://cses.fi/problemset/task/1140), [Elevator Rides](https://cses.fi/problemset/task/1653), [Counting Tilings](https://cses.fi/problemset/task/2181), [Counting Numbers](https://cses.fi/problemset/task/2220), [Hamiltonian Flights](https://cses.fi/problemset/task/1690)

AtCoder's [Educational DP Contest](https://atcoder.jp/contests/dp) has 26 problems, one per classic DP family. Start with [A - Frog 1](https://atcoder.jp/contests/dp/tasks/dp_a), [D - Knapsack 1](https://atcoder.jp/contests/dp/tasks/dp_d), [E - Knapsack 2](https://atcoder.jp/contests/dp/tasks/dp_e) (swap the roles of weight and value), [F - LCS](https://atcoder.jp/contests/dp/tasks/dp_f), [G - Longest Path](https://atcoder.jp/contests/dp/tasks/dp_g), [L - Deque](https://atcoder.jp/contests/dp/tasks/dp_l), [O - Matching](https://atcoder.jp/contests/dp/tasks/dp_o), [S - Digit Sum](https://atcoder.jp/contests/dp/tasks/dp_s) and [Y - Grid 2](https://atcoder.jp/contests/dp/tasks/dp_y).

---

## 7. Number theory and combinatorics

### Modular arithmetic cheat sheet (prime modulus p)

| Operation | How |
|-----------|-----|
| Add / subtract | `(a + b) % p`, `((a - b) % p + p) % p` |
| Multiply | `a * b % p` with `long long` (a, b < p ≈ 10^9) |
| Divide by b | Multiply by `inverse(b) = b^(p-2) mod p` (Fermat) |
| nCk | `fact[n] * inv_fact[k] * inv_fact[n-k]`, precomputed in O(n) (`Combinatorics`) |
| Inverse when p is not prime | Extended Euclid, exists only if gcd(b, p) = 1 |
| Huge exponents | Fermat: `a^e mod p = a^(e mod (p-1)) mod p` when p does not divide a |

Common moduli: 1,000,000,007 and 998,244,353 (the latter is NTT-friendly: 998244353 = 119 · 2^23 + 1).

### Primes and divisors

| Task | Method | Complexity |
|------|--------|------------|
| Is n prime? (n ≤ 10^12) | Trial division up to sqrt n | O(sqrt n) |
| All primes ≤ 10^7 | Sieve of Eratosthenes / linear sieve | O(n log log n) / O(n) |
| Factorise many numbers ≤ 10^7 | Smallest prime factor table (`Sieve::factorize`) | O(log x) each |
| Number of divisors from n = ∏ p^e | ∏ (e + 1) | |
| Sum of divisors | ∏ (p^(e+1) - 1) / (p - 1) | |
| Euler's phi | n ∏ (1 - 1/p) | |
| Is n ≤ 10^18 prime? | Deterministic Miller-Rabin with fixed bases | O(log^3 n) |

### Combinatorics you will use

- Stars and bars: ways to put n identical items into k boxes = C(n + k - 1, k - 1).
- Catalan numbers C(2n, n) / (n + 1): balanced bracket sequences, binary trees, monotone lattice paths that stay below the diagonal.
- Inclusion-exclusion: count "none of the bad properties" by alternating sums over subsets of properties.
- Burnside's lemma: count objects up to rotation (necklaces) by averaging fixed points.
- Linear recurrences (Fibonacci-like) for huge n: matrix exponentiation (`mat_pow`), O(k^3 log n).

### Game theory

- A position is losing if every move leads to a winning position.
- **Nim**: the first player wins iff the XOR of pile sizes is non-zero.
- **Sprague-Grundy**: each impartial game has a Grundy number = mex of the Grundy numbers of its moves; a sum of games is the XOR of their Grundy numbers.

### Practice

[Exponentiation](https://cses.fi/problemset/task/1095), [Exponentiation II](https://cses.fi/problemset/task/1712), [Counting Divisors](https://cses.fi/problemset/task/1713), [Common Divisors](https://cses.fi/problemset/task/1081), [Sum of Divisors](https://cses.fi/problemset/task/1082), [Binomial Coefficients](https://cses.fi/problemset/task/1079), [Creating Strings II](https://cses.fi/problemset/task/1715), [Distributing Apples](https://cses.fi/problemset/task/1716), [Bracket Sequences I](https://cses.fi/problemset/task/2064), [Fibonacci Numbers](https://cses.fi/problemset/task/1722), [Throwing Dice](https://cses.fi/problemset/task/1096), [Nim Game I](https://cses.fi/problemset/task/1730), [Nim Game II](https://cses.fi/problemset/task/1098)

---

## 8. Strings

| Problem | Tool | Complexity | Template |
|---------|------|------------|----------|
| Find all occurrences of a pattern | KMP (prefix function) or Z-function | O(n + m) | `find_all`, `z_function` |
| Borders and periods of a string | Prefix function | O(n) | `prefix_function` |
| Compare substrings in O(1) | Polynomial hashing | O(n) build | `StringHash` |
| Longest palindromic substring, count palindromes | Manacher | O(n) | `manacher` |
| Many patterns at once | Aho-Corasick automaton | O(total length + matches) | |
| Distinct substrings, k-th substring | Suffix array + LCP, or suffix automaton | O(n log n) / O(n) | |
| Prefix queries over a word set | Trie | O(length) | |

Hashing notes:

- A single 64-bit hash with the Mersenne modulus 2^61 - 1 and a random base makes collisions extremely unlikely; avoid the weak `unsigned long long` overflow hash (modulus 2^64), which has known anti-hash strings.
- Pick the base at random at runtime on judges that allow hacks.

Prefix function facts: the borders of s are `pi[n-1]`, `pi[pi[n-1]-1]`, and so on; the smallest period is `n - pi[n-1]`, and s is a repetition of it exactly when that period divides n.

### Practice

[String Matching](https://cses.fi/problemset/task/1753), [Finding Borders](https://cses.fi/problemset/task/1732), [Finding Periods](https://cses.fi/problemset/task/1733), [Minimal Rotation](https://cses.fi/problemset/task/1110), [Longest Palindrome](https://cses.fi/problemset/task/1111), [All Palindromes](https://cses.fi/problemset/task/3138), [Required Substring](https://cses.fi/problemset/task/1112), [Finding Patterns](https://cses.fi/problemset/task/2102), [Counting Patterns](https://cses.fi/problemset/task/2103), [Pattern Positions](https://cses.fi/problemset/task/2104), [Distinct Substrings](https://cses.fi/problemset/task/2105), [Word Combinations](https://cses.fi/problemset/task/1731)

---

## 9. Geometry

Use integers whenever the input is integral; cross products of coordinates up to 10^9 fit in `long long`.

| Tool | Formula / idea |
|------|----------------|
| Cross product | `a.x * b.y - a.y * b.x`; sign gives turn direction |
| Orientation of (a, b, c) | `cross(b - a, c - a)`: > 0 left turn, < 0 right turn, 0 collinear |
| Polygon area | Shoelace: half the absolute sum of `cross(p[i], p[i+1])` |
| Lattice points (Pick's theorem) | Area = I + B/2 - 1, with B = sum of gcd(|dx|, |dy|) over edges |
| Point in polygon | Ray casting with careful boundary checks, or winding number |
| Convex hull | Andrew's monotone chain (`convex_hull`), O(n log n) |
| Closest pair of points | Divide and conquer or sweep with a set, O(n log n) |

When you must use floating point, compare with a tolerance (`fabs(a - b) < 1e-9`) and prefer `long double`.

### Practice

[Point Location Test](https://cses.fi/problemset/task/2189), [Line Segment Intersection](https://cses.fi/problemset/task/2190), [Polygon Area](https://cses.fi/problemset/task/2191), [Point in Polygon](https://cses.fi/problemset/task/2192), [Polygon Lattice Points](https://cses.fi/problemset/task/2193), [Minimum Euclidean Distance](https://cses.fi/problemset/task/2194), [Convex Hull](https://cses.fi/problemset/task/2195)

---

## 10. Advanced techniques

| Technique | Idea | Typical use |
|-----------|------|-------------|
| Meet in the middle | Split into halves, enumerate each (2^(n/2)), combine with sorting or hashing | Subset sums with n ≈ 40 |
| Sqrt decomposition | Blocks of size sqrt n with precomputed block answers | Range queries with awkward updates |
| Mo's algorithm | Sort offline queries so the window moves O((n + q) sqrt n) in total | Distinct values in ranges |
| Offline processing | Sort queries and events, answer in a sweep | Many range or connectivity queries |
| DSU with rollback | Undo unions in LIFO order | Offline dynamic connectivity |
| Parallel binary search | Binary search many queries simultaneously | "When does this become true" queries |
| Randomisation | Random pivots, random hashing, random restarts | Avoid adversarial worst cases |
| Bitset | 64 operations per machine word | Subset sums, transitive closure |

### Practice

[Meet in the Middle](https://cses.fi/problemset/task/1628), [Hamming Distance](https://cses.fi/problemset/task/2136), [Corner Subgrid Count](https://cses.fi/problemset/task/2137), [Reachable Nodes](https://cses.fi/problemset/task/2138), [Reachability Queries](https://cses.fi/problemset/task/2143), [Dynamic Connectivity](https://cses.fi/problemset/task/2133)

---

## Contest strategy

1. **Read every problem in the first 10 minutes** (or at least the first several). Solve the easiest one first; problem order does not always match difficulty.
2. **Write the solution idea in a comment** before coding: state, complexity, edge cases.
3. **Check the constraints against your complexity** using the table above.
4. **Test on the samples and on edge cases** you write yourself: n = 1, all equal values, maximum values (overflow), empty answers.
5. **When stuck for 20+ minutes**, move to another problem and return later.
6. **After the contest, upsolve**: solve the first one or two problems you could not finish, reading the editorial if needed. Upsolving is where most improvement comes from.

## Debugging a wrong answer

A systematic checklist:

| Check | Why |
|-------|-----|
| Overflow (`int` where `long long` is needed) | The most common cause of WA |
| Multi-test resets | Global arrays or counters not cleared between test cases |
| Off-by-one in ranges | Half-open `[l, r)` vs closed `[l, r]` mixed up |
| Uninitialised variables | Locals in C++ have garbage values |
| Wrong output format | Missing newline, spaces, "YES" vs "Yes" |
| Reading input incorrectly | 1-based vs 0-based indices in the statement |
| Special cases | n = 1, disconnected graphs, equal elements, negative numbers |

The most reliable method is a **stress test**: write a slow brute force, a random small-input generator, and a script that runs both until the outputs differ:

```bash
for i in $(seq 1 1000); do
  ./gen $i > in.txt
  ./main < in.txt > out1.txt
  ./brute < in.txt > out2.txt
  if ! cmp -s out1.txt out2.txt; then echo "Mismatch on seed $i"; cat in.txt; break; fi
done
```

For runtime errors, compile with `-fsanitize=address,undefined -D_GLIBCXX_DEBUG`, which reports the exact line of an out-of-bounds access.

## Where to compete: judges compared

| Platform | Contests | Problem style | Best for |
|----------|----------|---------------|----------|
| [Codeforces](https://codeforces.com/) | Several rated rounds per week across divisions | Short ad-hoc and algorithmic problems, hacks in some rounds | Regular rated practice, huge archive with editorials |
| [AtCoder](https://atcoder.jp/) | Beginner (ABC), Regular (ARC) and Grand (AGC) contests | Clean statements, strong test data, math-flavoured | Steady progression; ABC is ideal for beginners |
| [CSES Problem Set](https://cses.fi/problemset/) | No contests; a fixed set of 400 problems | Classic techniques, one per problem | Learning standard algorithms systematically |
| [USACO](https://usaco.org/) | Several online contests per season, Bronze to Platinum | Olympiad style, full solutions with test data | Pre-university students, path to IOI for US students |
| [Kattis](https://open.kattis.com/) | Hosts many ICPC regional problem sets | ICPC-style, long statements | ICPC team practice |
| [CodeChef](https://www.codechef.com/) | Weekly Starters contests | Mixed difficulty | Additional rated practice |
| [Library Checker](https://judge.yosupo.jp/) | No contests | Pure data structure and algorithm tasks with strict tests | Verifying your own templates |

Our picks: **CSES** to learn techniques, **AtCoder ABC** for weekly contests while learning, **Codeforces** for volume and rating, **Library Checker** to prove your templates correct.

## A training roadmap

| Stage | Goal | Topics | Practice |
|-------|------|--------|----------|
| 1. Beginner | Solve easy problems reliably | Sections 1-2, brute force, simulation | CSES Introductory, AtCoder ABC A-C |
| 2. Intermediate | Standard algorithms without hints | Sections 3-6 basics: prefix sums, BFS/DFS, Dijkstra, DSU, simple DP | CSES Sorting, Graphs, DP; ABC D-E |
| 3. Advanced | Combine techniques | Segment trees, tree DP, SCC, number theory, strings | CSES Range Queries, Trees, Math, Strings; Educational DP Contest |
| 4. Expert | Hard problems under time pressure | Flows, DP optimisations, advanced techniques | Codeforces Div. 1/2 harder problems, ARC, past olympiad sets |

At every stage: about 70% of your time on problems slightly above your level, 30% on contests and upsolving.

## FAQ

**Which language should I use?**
C++ is the standard: fast, with a rich standard library (`set`, `map`, `priority_queue`, `lower_bound`). Java and Python are accepted on most judges, but Python can be too slow for tight limits; some platforms offer PyPy, which helps.

**How much math do I need?**
For the first two stages, almost none beyond arithmetic and logarithms. Modular arithmetic, combinatorics and basic number theory become important at the intermediate level.

**How long does it take to get good?**
It varies widely. Steady practice of several problems a day plus weekly contests usually shows clear rating progress within months, not weeks. Consistency matters more than marathon sessions.

**Should I memorise templates?**
Understand them well enough to rewrite them, then keep a tested library for contests that allow it (online judges and most ICPC contests allow prepared material in some form; check each contest's rules). IOI-style olympiads usually do not allow pasting prepared code, so practise writing core structures from scratch.

**Is competitive programming useful for job interviews?**
It builds speed and algorithmic intuition that transfer well to coding interviews. Interviews also test communication and code quality, which contests do not.

**What do I do after reading an editorial?**
Close it and implement the solution yourself without looking. Then write one sentence about the key idea in a personal notes file.

## Where to go next

- **Algorithms in depth:** [CP-Algorithms](https://cp-algorithms.com/) has detailed English articles and proofs; good companions to this page are its [segment tree](https://cp-algorithms.com/data_structures/segment_tree.html), [Fenwick tree](https://cp-algorithms.com/data_structures/fenwick.html), [Dinic](https://cp-algorithms.com/graph/dinic.html), [SCC](https://cp-algorithms.com/graph/strongly-connected-components.html), [bridges](https://cp-algorithms.com/graph/bridge-searching.html), [2-SAT](https://cp-algorithms.com/graph/2SAT.html), [Z-function](https://cp-algorithms.com/string/z-function.html), [Manacher](https://cp-algorithms.com/string/manacher.html), [string hashing](https://cp-algorithms.com/string/string-hashing.html) and [convex hull](https://cp-algorithms.com/geometry/convex-hull.html) pages.
- **A structured curriculum:** the [USACO Guide](https://usaco.guide/) organises topics by division with curated problems.
- **A free book:** the *Competitive Programmer's Handbook* by Antti Laaksonen ([PDF](https://cses.fi/book/book.pdf)) pairs with the CSES Problem Set.
- **Interactive courses:** [Codeforces EDU](https://codeforces.com/edu/courses) has lessons with practice problems on segment trees, binary search, two pointers and more.
- **Reference libraries to compare with:** [AtCoder Library (ACL)](https://github.com/atcoder/ac-library) ([documentation](https://atcoder.github.io/ac-library/production/document_en/)) and [KACTL](https://github.com/kth-competitive-programming/kactl), a team reference document used at ICPC.
- **C++ reference:** [cppreference.com](https://en.cppreference.com/w/) for the standard library.
- **Competitions:** [IOI](https://ioinformatics.org/) for secondary-school students and [ICPC](https://icpc.global/) for university teams.

## Contributing

PRs are welcome. Keep entries accurate:

- New templates must be standard C++17 (GCC and Clang), header-only, and come with a brute-force check in `tests/test_all.cpp`.
- Practice links must point to real problems; for CSES use the `{{cses:ID}}` token in `README.template.md`, which `python3 tools/build_readme.py` expands using the official problem titles.
- Run the tests before opening a PR: `clang++ -std=c++17 -O2 -Wall -Wextra -o cp_tests tests/test_all.cpp && ./cp_tests`.

If this helped you, a star helps others find it.

## More free resources
Part of the [Ralpberry Labs](https://github.com/Ralpberry-Labs) open-source collection. See also [Top 100 Open Source](https://github.com/Ralpberry-Labs/top-100-oss).
