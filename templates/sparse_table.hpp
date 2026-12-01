#pragma once
#include <algorithm>
#include <vector>

// Sparse table for idempotent range queries (min, max, gcd) on a static array.
// O(n log n) build, O(1) query on the half-open range [l, r), r > l.
template <class T, class F = const T &(*)(const T &, const T &)>
struct SparseTable {
    std::vector<std::vector<T>> st;
    F op;
    SparseTable(const std::vector<T> &a, F op = static_cast<const T &(*)(const T &, const T &)>(std::min<T>)) : op(op) {
        int n = (int)a.size();
        int levels = 1;
        while ((1 << levels) <= n) ++levels;
        st.assign(levels, a);
        for (int k = 1; k < levels; ++k)
            for (int i = 0; i + (1 << k) <= n; ++i)
                st[k][i] = op(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
    }
    T query(int l, int r) const {
        int k = 31 - __builtin_clz(r - l);
        return op(st[k][l], st[k][r - (1 << k)]);
    }
};
