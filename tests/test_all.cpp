// Brute-force cross-checks for every template. Build and run:
//   clang++ -std=c++17 -O2 -Wall -Wextra -o /tmp/cp_tests tests/test_all.cpp && /tmp/cp_tests
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>

#include "../templates/dsu.hpp"
#include "../templates/fenwick.hpp"
#include "../templates/geometry.hpp"
#include "../templates/graphs.hpp"
#include "../templates/matrix.hpp"
#include "../templates/modint.hpp"
#include "../templates/segment_tree_lazy.hpp"
#include "../templates/sieve.hpp"
#include "../templates/sparse_table.hpp"
#include "../templates/strings.hpp"

static std::mt19937 rng(12345);
static int rnd(int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); }

static void test_dsu() {
    for (int it = 0; it < 200; ++it) {
        int n = rnd(1, 30);
        DSU d(n);
        std::vector<int> label(n);
        std::iota(label.begin(), label.end(), 0);
        for (int q = 0; q < 50; ++q) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1);
            bool merged = d.unite(a, b);
            assert(merged == (label[a] != label[b]));
            int from = label[b], to = label[a];
            for (int &x : label) if (x == from) x = to;
            int c = rnd(0, n - 1), e = rnd(0, n - 1);
            assert(d.same(c, e) == (label[c] == label[e]));
            assert(d.size(c) == (int)std::count(label.begin(), label.end(), label[c]));
        }
        assert(d.components == (int)std::set<int>(label.begin(), label.end()).size());
    }
}

static void test_fenwick() {
    for (int it = 0; it < 100; ++it) {
        int n = rnd(1, 50);
        Fenwick<long long> f(n);
        std::vector<long long> a(n, 0);
        for (int q = 0; q < 100; ++q) {
            int i = rnd(0, n - 1);
            int v = rnd(0, 9);
            f.add(i, v);
            a[i] += v;
            int l = rnd(0, n), r = rnd(0, n);
            if (l > r) std::swap(l, r);
            assert(f.range(l, r) == std::accumulate(a.begin() + l, a.begin() + r, 0LL));
            long long target = rnd(1, 200);
            long long run = 0;
            int expect = n;
            for (int k = 0; k < n; ++k) {
                run += a[k];
                if (run >= target) { expect = k; break; }
            }
            assert(f.lower_bound(target) == expect);
        }
    }
}

static void test_segment_tree() {
    for (int it = 0; it < 100; ++it) {
        int n = rnd(1, 40);
        std::vector<long long> a(n);
        for (auto &x : a) x = rnd(-50, 50);
        LazySegTree st(a);
        for (int q = 0; q < 100; ++q) {
            int l = rnd(0, n - 1), r = rnd(l + 1, n);
            if (rnd(0, 1)) {
                int v = rnd(-20, 20);
                st.add(l, r, v);
                for (int i = l; i < r; ++i) a[i] += v;
            } else {
                assert(st.sum(l, r) == std::accumulate(a.begin() + l, a.begin() + r, 0LL));
                assert(st.min(l, r) == *std::min_element(a.begin() + l, a.begin() + r));
            }
        }
    }
}

static void test_sparse_table() {
    for (int it = 0; it < 100; ++it) {
        int n = rnd(1, 60);
        std::vector<int> a(n);
        for (auto &x : a) x = rnd(-1000, 1000);
        SparseTable<int> mn(a);
        SparseTable<int> mx(a, static_cast<const int &(*)(const int &, const int &)>(std::max<int>));
        for (int q = 0; q < 50; ++q) {
            int l = rnd(0, n - 1), r = rnd(l + 1, n);
            assert(mn.query(l, r) == *std::min_element(a.begin() + l, a.begin() + r));
            assert(mx.query(l, r) == *std::max_element(a.begin() + l, a.begin() + r));
        }
    }
}

static void test_math() {
    assert(power(2, 10) == 1024);
    assert(power(3, 0) == 1);
    for (long long a = 1; a < 2000; a += 37) assert(a * inverse(a) % MOD == 1);
    Combinatorics comb(1000);
    // Pascal's rule and small exact values.
    assert(comb.C(5, 2) == 10 && comb.C(10, 0) == 1 && comb.C(3, 5) == 0);
    for (int n = 1; n <= 200; ++n)
        for (int k = 1; k < n; ++k) assert(comb.C(n, k) == (comb.C(n - 1, k - 1) + comb.C(n - 1, k)) % MOD);
    for (int it = 0; it < 1000; ++it) {
        long long a = rnd(0, 100000), b = rnd(0, 100000), x, y;
        long long g = ext_gcd(a, b, x, y);
        assert(g == std::gcd(a, b));
        assert(a * x + b * y == g);
    }
    Sieve s(100000);
    for (int i = 2; i <= 2000; ++i) {
        bool prime = true;
        for (int d = 2; d * d <= i; ++d) if (i % d == 0) prime = false;
        assert(prime == (s.spf[i] == i));
        auto f = s.factorize(i);
        assert(std::accumulate(f.begin(), f.end(), 1LL, std::multiplies<long long>()) == i);
        assert(std::is_sorted(f.begin(), f.end()));
    }
    assert(s.primes.size() == 9592);  // pi(10^5)
    // Fibonacci via matrix power: F(90) fits in 64 bits.
    Matrix fib = {{1, 1}, {1, 0}};
    long long fprev = 0, fcur = 1;
    for (int i = 2; i <= 90; ++i) { long long nx = (fprev + fcur) % MOD; fprev = fcur; fcur = nx; }
    assert(mat_pow(fib, 90, MOD)[0][1] == fcur);
}

static void test_shortest_paths() {
    for (int it = 0; it < 100; ++it) {
        int n = rnd(1, 25);
        std::vector<std::vector<std::pair<int, long long>>> adj(n);
        std::vector<std::vector<std::pair<int, int>>> adj01(n);
        std::vector<std::vector<long long>> fw(n, std::vector<long long>(n, INF64)), fw01 = fw;
        for (int i = 0; i < n; ++i) fw[i][i] = fw01[i][i] = 0;
        int m = rnd(0, 60);
        for (int e = 0; e < m; ++e) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1), w = rnd(0, 20), b = rnd(0, 1);
            adj[u].push_back({v, w});
            adj01[u].push_back({v, b});
            fw[u][v] = std::min(fw[u][v], (long long)w);
            fw01[u][v] = std::min(fw01[u][v], (long long)b);
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    if (fw[i][k] < INF64 && fw[k][j] < INF64) fw[i][j] = std::min(fw[i][j], fw[i][k] + fw[k][j]);
                    if (fw01[i][k] < INF64 && fw01[k][j] < INF64) fw01[i][j] = std::min(fw01[i][j], fw01[i][k] + fw01[k][j]);
                }
        assert(dijkstra(adj, 0) == fw[0]);
        assert(zero_one_bfs(adj01, 0) == fw01[0]);
    }
}

static void test_topo_and_scc() {
    for (int it = 0; it < 200; ++it) {
        int n = rnd(1, 15);
        std::vector<std::vector<int>> adj(n);
        std::vector<std::vector<char>> reach(n, std::vector<char>(n, 0));
        for (int i = 0; i < n; ++i) reach[i][i] = 1;
        int m = rnd(0, 30);
        for (int e = 0; e < m; ++e) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            adj[u].push_back(v);
            reach[u][v] = 1;
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (reach[i][k] && reach[k][j]) reach[i][j] = 1;
        bool acyclic = true;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (i != j && reach[i][j] && reach[j][i]) acyclic = false;
        for (int u = 0; u < n; ++u)
            for (int v : adj[u]) if (u == v) acyclic = false;
        auto order = topo_sort(adj);
        assert(acyclic == ((int)order.size() == n));
        if (acyclic) {
            std::vector<int> pos(n);
            for (int i = 0; i < n; ++i) pos[order[i]] = i;
            for (int u = 0; u < n; ++u) for (int v : adj[u]) assert(pos[u] < pos[v]);
        }
        SCC scc(adj);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                assert((scc.comp[i] == scc.comp[j]) == (reach[i][j] && reach[j][i]));
        // Edges between components go from higher id to lower id (reverse topological numbering).
        for (int u = 0; u < n; ++u) for (int v : adj[u]) assert(scc.comp[u] >= scc.comp[v]);
    }
}

static void test_bridges() {
    for (int it = 0; it < 200; ++it) {
        int n = rnd(1, 10);
        std::vector<std::pair<int, int>> edges;
        int m = rnd(0, 14);
        for (int e = 0; e < m; ++e) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1);
            if (u != v) edges.push_back({u, v});
        }
        auto count_components = [&](int skip) {
            DSU d(n);
            for (int i = 0; i < (int)edges.size(); ++i) if (i != skip) d.unite(edges[i].first, edges[i].second);
            return d.components;
        };
        int base = count_components(-1);
        std::vector<int> expect;
        for (int i = 0; i < (int)edges.size(); ++i) if (count_components(i) > base) expect.push_back(i);
        assert(find_bridges(n, edges) == expect);
    }
}

static void test_lca() {
    for (int it = 0; it < 100; ++it) {
        int n = rnd(1, 60);
        std::vector<int> parent(n, -1);
        std::vector<std::vector<int>> tree(n);
        for (int v = 1; v < n; ++v) {
            parent[v] = rnd(0, v - 1);
            tree[v].push_back(parent[v]);
            tree[parent[v]].push_back(v);
        }
        LCA lca(tree, 0);
        for (int q = 0; q < 50; ++q) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1);
            std::set<int> anc;
            for (int x = a; x != -1; x = parent[x]) anc.insert(x);
            int y = b;
            while (!anc.count(y)) y = parent[y];
            assert(lca.query(a, b) == y);
        }
    }
}

static void test_max_flow() {
    // Classic textbook network with max flow 23.
    Dinic d(6);
    d.add_edge(0, 1, 16); d.add_edge(0, 2, 13); d.add_edge(1, 2, 10); d.add_edge(2, 1, 4);
    d.add_edge(1, 3, 12); d.add_edge(3, 2, 9); d.add_edge(2, 4, 14); d.add_edge(4, 3, 7);
    d.add_edge(3, 5, 20); d.add_edge(4, 5, 4);
    assert(d.max_flow(0, 5) == 23);
    // Max flow equals min cut: brute-force all cuts on small random graphs.
    for (int it = 0; it < 100; ++it) {
        int n = rnd(2, 7);
        std::vector<std::tuple<int, int, int>> es;
        Dinic g(n);
        int m = rnd(0, 15);
        for (int e = 0; e < m; ++e) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1), c = rnd(0, 10);
            es.push_back({u, v, c});
            g.add_edge(u, v, c);
        }
        long long best = INF64;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (!(mask & 1) || (mask >> (n - 1) & 1)) continue;  // source in S, sink not in S
            long long cut = 0;
            for (auto [u, v, c] : es) if ((mask >> u & 1) && !(mask >> v & 1)) cut += c;
            best = std::min(best, cut);
        }
        assert(g.max_flow(0, n - 1) == best);
    }
}

static void test_strings() {
    assert((prefix_function("aabaaab") == std::vector<int>{0, 1, 0, 1, 2, 2, 3}));
    assert((z_function("aaabaab") == std::vector<int>{0, 2, 1, 0, 2, 1, 0}));
    for (int it = 0; it < 500; ++it) {
        std::string text, pat;
        for (int i = rnd(0, 30); i > 0; --i) text += char('a' + rnd(0, 1));
        for (int i = rnd(1, 4); i > 0; --i) pat += char('a' + rnd(0, 1));
        std::vector<int> expect;
        for (size_t i = 0; i + pat.size() <= text.size(); ++i) if (text.compare(i, pat.size(), pat) == 0) expect.push_back((int)i);
        assert(find_all(text, pat) == expect);
        // Manacher vs brute force: count palindromic substrings.
        long long brute = 0;
        for (size_t i = 0; i < text.size(); ++i)
            for (size_t j = i; j < text.size(); ++j) {
                std::string sub = text.substr(i, j - i + 1);
                if (std::equal(sub.begin(), sub.end(), sub.rbegin())) ++brute;
            }
        auto [d1, d2] = manacher(text);
        long long total = std::accumulate(d1.begin(), d1.end(), 0LL) + std::accumulate(d2.begin(), d2.end(), 0LL);
        assert(total == brute);
        StringHash h(text);
        for (int q = 0; q < 20 && text.size() >= 2; ++q) {
            int len = rnd(1, (int)text.size() / 2 + 1);
            int a = rnd(0, (int)text.size() - len), b = rnd(0, (int)text.size() - len);
            assert((h.get(a, a + len) == h.get(b, b + len)) == (text.compare(a, len, text, b, len) == 0));
        }
    }
}

static void test_geometry() {
    std::vector<P> pts = {{0, 0}, {2, 0}, {2, 2}, {0, 2}, {1, 1}, {1, 0}, {2, 1}};
    auto hull = convex_hull(pts);
    assert(hull.size() == 4);
    assert(area2(hull) == 8);
    assert(segments_intersect({0, 0}, {2, 2}, {0, 2}, {2, 0}));
    assert(!segments_intersect({0, 0}, {1, 1}, {2, 2}, {3, 3}));
    assert(segments_intersect({0, 0}, {2, 2}, {2, 2}, {3, 0}));
    for (int it = 0; it < 200; ++it) {
        std::vector<P> ps;
        for (int i = rnd(1, 15); i > 0; --i) ps.push_back({rnd(-10, 10), rnd(-10, 10)});
        auto h2 = convex_hull(ps);
        if (h2.size() >= 3) {
            assert(area2(h2) > 0);
            for (auto p : ps)
                for (size_t i = 0; i < h2.size(); ++i) assert(orient(h2[i], h2[(i + 1) % h2.size()], p) >= 0);
        }
    }
}

int main() {
    test_dsu();
    test_fenwick();
    test_segment_tree();
    test_sparse_table();
    test_math();
    test_shortest_paths();
    test_topo_and_scc();
    test_bridges();
    test_lca();
    test_max_flow();
    test_strings();
    test_geometry();
    std::cout << "all template tests passed\n";
    return 0;
}
