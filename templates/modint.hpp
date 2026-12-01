#pragma once
#include <cstdint>
#include <vector>

// Modular arithmetic helpers for a prime modulus (default 1e9+7).
constexpr long long MOD = 1'000'000'007LL;

inline long long power(long long base, long long exp, long long mod = MOD) {
    long long result = 1;
    base %= mod;
    if (base < 0) base += mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

// Modular inverse by Fermat's little theorem (mod must be prime, a not divisible by mod).
inline long long inverse(long long a, long long mod = MOD) { return power(a, mod - 2, mod); }

// Precomputed factorials for O(1) binomial coefficients.
struct Combinatorics {
    std::vector<long long> fact, inv_fact;
    long long mod;
    explicit Combinatorics(int n, long long mod = MOD) : fact(n + 1), inv_fact(n + 1), mod(mod) {
        fact[0] = 1;
        for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i % mod;
        inv_fact[n] = power(fact[n], mod - 2, mod);
        for (int i = n; i > 0; --i) inv_fact[i - 1] = inv_fact[i] * i % mod;
    }
    long long C(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return fact[n] * inv_fact[k] % mod * inv_fact[n - k] % mod;
    }
};

// Extended Euclid: returns g = gcd(a, b) and sets x, y with a*x + b*y = g.
inline long long ext_gcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) {
        x = 1, y = 0;
        return a;
    }
    long long x1, y1;
    long long g = ext_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
