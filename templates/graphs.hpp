#pragma once
#include <algorithm>
#include <deque>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

constexpr long long INF64 = std::numeric_limits<long long>::max() / 4;

// Dijkstra with a binary heap. adj[u] = {(v, w)}, w >= 0. O((V + E) log V).
inline std::vector<long long> dijkstra(const std::vector<std::vector<std::pair<int, long long>>> &adj, int src) {
    std::vector<long long> dist(adj.size(), INF64);
    std::priority_queue<std::pair<long long, int>, std::vector<std::pair<long long, int>>, std::greater<>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d != dist[u]) continue;  // stale entry
        for (auto [v, w] : adj[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

// 0-1 BFS: shortest paths when every weight is 0 or 1. O(V + E).
inline std::vector<long long> zero_one_bfs(const std::vector<std::vector<std::pair<int, int>>> &adj, int src) {
    std::vector<long long> dist(adj.size(), INF64);
    std::deque<int> dq;
    dist[src] = 0;
    dq.push_back(src);
    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v);
                else dq.push_back(v);
            }
        }
    }
    return dist;
}

// Kahn's topological sort. Returns an empty vector if the graph has a cycle.
inline std::vector<int> topo_sort(const std::vector<std::vector<int>> &adj) {
    int n = (int)adj.size();
    std::vector<int> indeg(n, 0), order;
    for (int u = 0; u < n; ++u)
        for (int v : adj[u]) ++indeg[v];
    std::queue<int> q;
    for (int u = 0; u < n; ++u)
        if (!indeg[u]) q.push(u);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--indeg[v] == 0) q.push(v);
    }
    if ((int)order.size() != n) order.clear();
    return order;
}

// Tarjan's strongly connected components. comp[v] is the SCC id; ids come out in
// reverse topological order of the condensation (sinks first). O(V + E), iterative.
struct SCC {
    int n, timer = 0, count = 0;
    std::vector<int> tin, low, comp, stk;
    std::vector<char> on_stack;
    explicit SCC(const std::vector<std::vector<int>> &adj)
        : n((int)adj.size()), tin(n, -1), low(n, 0), comp(n, -1), on_stack(n, 0) {
        std::vector<std::pair<int, int>> call;  // (vertex, next edge index)
        for (int s = 0; s < n; ++s) {
            if (tin[s] != -1) continue;
            call.push_back({s, 0});
            tin[s] = low[s] = timer++;
            stk.push_back(s);
            on_stack[s] = 1;
            while (!call.empty()) {
                auto &[u, i] = call.back();
                if (i < (int)adj[u].size()) {
                    int v = adj[u][i++];
                    if (tin[v] == -1) {
                        tin[v] = low[v] = timer++;
                        stk.push_back(v);
                        on_stack[v] = 1;
                        call.push_back({v, 0});
                    } else if (on_stack[v]) {
                        low[u] = std::min(low[u], tin[v]);
                    }
                } else {
                    int done = u;
                    call.pop_back();
                    if (!call.empty()) low[call.back().first] = std::min(low[call.back().first], low[done]);
                    if (low[done] == tin[done]) {
                        while (true) {
                            int w = stk.back();
                            stk.pop_back();
                            on_stack[w] = 0;
                            comp[w] = count;
                            if (w == done) break;
                        }
                        ++count;
                    }
                }
            }
        }
    }
};

// Bridges in an undirected graph given as an edge list. Returns edge indices. Handles parallel edges.
inline std::vector<int> find_bridges(int n, const std::vector<std::pair<int, int>> &edges) {
    std::vector<std::vector<std::pair<int, int>>> adj(n);  // (neighbour, edge id)
    for (int i = 0; i < (int)edges.size(); ++i) {
        adj[edges[i].first].push_back({edges[i].second, i});
        adj[edges[i].second].push_back({edges[i].first, i});
    }
    std::vector<int> tin(n, -1), low(n, 0), bridges;
    int timer = 0;
    std::function<void(int, int)> dfs = [&](int u, int parent_edge) {
        tin[u] = low[u] = timer++;
        for (auto [v, id] : adj[u]) {
            if (id == parent_edge) continue;
            if (tin[v] != -1) {
                low[u] = std::min(low[u], tin[v]);
            } else {
                dfs(v, id);
                low[u] = std::min(low[u], low[v]);
                if (low[v] > tin[u]) bridges.push_back(id);
            }
        }
    };
    for (int s = 0; s < n; ++s)
        if (tin[s] == -1) dfs(s, -1);
    std::sort(bridges.begin(), bridges.end());
    return bridges;
}

// Lowest common ancestor by binary lifting on a rooted tree. O(n log n) build, O(log n) query.
struct LCA {
    int n, LOG;
    std::vector<std::vector<int>> up;
    std::vector<int> depth;
    LCA(const std::vector<std::vector<int>> &tree, int root) : n((int)tree.size()), LOG(1), depth(n, 0) {
        while ((1 << LOG) < n) ++LOG;
        up.assign(LOG + 1, std::vector<int>(n, root));
        std::vector<int> order{root}, seen(n, 0);
        seen[root] = 1;
        for (int i = 0; i < (int)order.size(); ++i) {  // BFS avoids deep recursion
            int u = order[i];
            for (int v : tree[u])
                if (!seen[v]) {
                    seen[v] = 1;
                    depth[v] = depth[u] + 1;
                    up[0][v] = u;
                    order.push_back(v);
                }
        }
        for (int k = 1; k <= LOG; ++k)
            for (int v = 0; v < n; ++v) up[k][v] = up[k - 1][up[k - 1][v]];
    }
    int kth_ancestor(int v, int k) const {
        for (int b = 0; b <= LOG && v != -1; ++b)
            if (k >> b & 1) v = up[b][v];
        return v;
    }
    int query(int a, int b) const {
        if (depth[a] < depth[b]) std::swap(a, b);
        a = kth_ancestor(a, depth[a] - depth[b]);
        if (a == b) return a;
        for (int k = LOG; k >= 0; --k)
            if (up[k][a] != up[k][b]) a = up[k][a], b = up[k][b];
        return up[0][a];
    }
    int distance(int a, int b) const { return depth[a] + depth[b] - 2 * depth[query(a, b)]; }
};

// Dinic's maximum flow. O(V^2 E) in general, much faster in practice; O(E sqrt V) on unit bipartite graphs.
struct Dinic {
    struct Edge {
        int to;
        long long cap;
    };
    int n;
    std::vector<Edge> edges;
    std::vector<std::vector<int>> g;
    std::vector<int> level, it;
    explicit Dinic(int n) : n(n), g(n), level(n), it(n) {}
    int add_edge(int u, int v, long long cap) {
        g[u].push_back((int)edges.size());
        edges.push_back({v, cap});
        g[v].push_back((int)edges.size());
        edges.push_back({u, 0});
        return (int)edges.size() - 2;
    }
    bool bfs(int s, int t) {
        std::fill(level.begin(), level.end(), -1);
        std::queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int id : g[u])
                if (edges[id].cap > 0 && level[edges[id].to] < 0) {
                    level[edges[id].to] = level[u] + 1;
                    q.push(edges[id].to);
                }
        }
        return level[t] >= 0;
    }
    long long dfs(int u, int t, long long f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); ++i) {
            int id = g[u][i];
            int v = edges[id].to;
            if (edges[id].cap > 0 && level[v] == level[u] + 1) {
                long long pushed = dfs(v, t, std::min(f, edges[id].cap));
                if (pushed > 0) {
                    edges[id].cap -= pushed;
                    edges[id ^ 1].cap += pushed;
                    return pushed;
                }
            }
        }
        return 0;
    }
    long long max_flow(int s, int t) {
        long long flow = 0;
        while (bfs(s, t)) {
            std::fill(it.begin(), it.end(), 0);
            while (long long f = dfs(s, t, INF64)) flow += f;
        }
        return flow;
    }
};
