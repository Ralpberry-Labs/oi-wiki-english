#pragma once
#include <vector>

// Linear sieve: primes up to n and the smallest prime factor of every number, O(n).
struct Sieve {
    std::vector<int> spf, primes;
    explicit Sieve(int n) : spf(n + 1, 0) {
        for (int i = 2; i <= n; ++i) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
            }
            for (int p : primes) {
                if (p > spf[i] || 1LL * i * p > n) break;
                spf[i * p] = p;
            }
        }
    }
    // Prime factorisation in O(log x) using spf; returns factors with multiplicity, ascending.
    std::vector<int> factorize(int x) const {
        std::vector<int> f;
        while (x > 1) {
            f.push_back(spf[x]);
            x /= spf[x];
        }
        return f;
    }
};
