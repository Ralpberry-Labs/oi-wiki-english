#pragma once
#include <vector>

// Square matrix multiplication and exponentiation modulo mod. O(k^3 log e).
using Matrix = std::vector<std::vector<long long>>;

inline Matrix mat_mul(const Matrix &a, const Matrix &b, long long mod) {
    int n = (int)a.size(), m = (int)b[0].size(), k = (int)b.size();
    Matrix c(n, std::vector<long long>(m, 0));
    for (int i = 0; i < n; ++i)
        for (int t = 0; t < k; ++t) {
            if (!a[i][t]) continue;
            for (int j = 0; j < m; ++j) c[i][j] = (c[i][j] + a[i][t] * b[t][j]) % mod;
        }
    return c;
}

inline Matrix mat_pow(Matrix base, long long e, long long mod) {
    int n = (int)base.size();
    Matrix result(n, std::vector<long long>(n, 0));
    for (int i = 0; i < n; ++i) result[i][i] = 1;
    while (e > 0) {
        if (e & 1) result = mat_mul(result, base, mod);
        base = mat_mul(base, base, mod);
        e >>= 1;
    }
    return result;
}
