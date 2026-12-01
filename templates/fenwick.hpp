#pragma once
#include <vector>

// Fenwick tree (binary indexed tree): point add, prefix sum, both O(log n). 0-indexed API.
template <class T>
struct Fenwick {
    int n;
    std::vector<T> bit;
    explicit Fenwick(int n) : n(n), bit(n + 1, T{}) {}
    void add(int i, T delta) {
        for (++i; i <= n; i += i & -i) bit[i] += delta;
    }
    T prefix(int i) const {  // sum of [0, i)
        T s{};
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    }
    T range(int l, int r) const { return prefix(r) - prefix(l); }  // sum of [l, r)
    // Smallest i such that prefix(i + 1) >= target (all values must be non-negative). Returns n if none.
    int lower_bound(T target) const {
        int pos = 0;
        int step = 1;
        while (step * 2 <= n) step *= 2;
        for (; step; step /= 2) {
            if (pos + step <= n && bit[pos + step] < target) {
                pos += step;
                target -= bit[pos];
            }
        }
        return pos;
    }
};
