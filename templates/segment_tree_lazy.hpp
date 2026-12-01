#pragma once
#include <algorithm>
#include <climits>
#include <vector>

// Segment tree with lazy propagation: range add, range sum, range min. O(log n) per operation.
// Half-open ranges [l, r).
struct LazySegTree {
    struct Node {
        long long sum = 0, mn = 0, lazy = 0;
    };
    int n;
    std::vector<Node> t;

    explicit LazySegTree(const std::vector<long long> &a) : n((int)a.size()), t(4 * std::max(1, (int)a.size())) {
        if (n) build(1, 0, n, a);
    }

    void build(int v, int l, int r, const std::vector<long long> &a) {
        if (r - l == 1) {
            t[v].sum = t[v].mn = a[l];
            return;
        }
        int m = (l + r) / 2;
        build(2 * v, l, m, a);
        build(2 * v + 1, m, r, a);
        pull(v);
    }
    void pull(int v) {
        t[v].sum = t[2 * v].sum + t[2 * v + 1].sum;
        t[v].mn = std::min(t[2 * v].mn, t[2 * v + 1].mn);
    }
    void apply(int v, int len, long long add) {
        t[v].sum += add * len;
        t[v].mn += add;
        t[v].lazy += add;
    }
    void push(int v, int l, int r) {
        if (t[v].lazy) {
            int m = (l + r) / 2;
            apply(2 * v, m - l, t[v].lazy);
            apply(2 * v + 1, r - m, t[v].lazy);
            t[v].lazy = 0;
        }
    }
    void update(int v, int l, int r, int ql, int qr, long long add) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) {
            apply(v, r - l, add);
            return;
        }
        push(v, l, r);
        int m = (l + r) / 2;
        update(2 * v, l, m, ql, qr, add);
        update(2 * v + 1, m, r, ql, qr, add);
        pull(v);
    }
    long long query_sum(int v, int l, int r, int ql, int qr) {
        if (qr <= l || r <= ql) return 0;
        if (ql <= l && r <= qr) return t[v].sum;
        push(v, l, r);
        int m = (l + r) / 2;
        return query_sum(2 * v, l, m, ql, qr) + query_sum(2 * v + 1, m, r, ql, qr);
    }
    long long query_min(int v, int l, int r, int ql, int qr) {
        if (qr <= l || r <= ql) return LLONG_MAX;
        if (ql <= l && r <= qr) return t[v].mn;
        push(v, l, r);
        int m = (l + r) / 2;
        return std::min(query_min(2 * v, l, m, ql, qr), query_min(2 * v + 1, m, r, ql, qr));
    }
    void add(int l, int r, long long value) { update(1, 0, n, l, r, value); }
    long long sum(int l, int r) { return query_sum(1, 0, n, l, r); }
    long long min(int l, int r) { return query_min(1, 0, n, l, r); }
};
