#pragma once
#include <string>
#include <vector>

// Prefix function: pi[i] = longest proper prefix of s[0..i] that is also a suffix. O(n).
inline std::vector<int> prefix_function(const std::string &s) {
    int n = (int)s.size();
    std::vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int k = pi[i - 1];
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];
        if (s[i] == s[k]) ++k;
        pi[i] = k;
    }
    return pi;
}

// All occurrences of pattern in text using the prefix function of pattern + '\0' + text.
inline std::vector<int> find_all(const std::string &text, const std::string &pattern) {
    std::vector<int> out;
    if (pattern.empty()) return out;
    std::string s = pattern + '\0' + text;
    auto pi = prefix_function(s);
    int m = (int)pattern.size();
    for (int i = m + 1; i < (int)s.size(); ++i)
        if (pi[i] == m) out.push_back(i - 2 * m);
    return out;
}

// Z-function: z[i] = length of the longest common prefix of s and s[i..]. z[0] = 0 by convention. O(n).
inline std::vector<int> z_function(const std::string &s) {
    int n = (int)s.size();
    std::vector<int> z(n, 0);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}

// Manacher: d1[i] = number of odd palindromes centred at i (radius incl. centre),
// d2[i] = number of even palindromes centred between i-1 and i. O(n).
inline std::pair<std::vector<int>, std::vector<int>> manacher(const std::string &s) {
    int n = (int)s.size();
    std::vector<int> d1(n), d2(n);
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 1 : std::min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) ++k;
        d1[i] = k--;
        if (i + k > r) l = i - k, r = i + k;
    }
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = (i > r) ? 0 : std::min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) ++k;
        d2[i] = k--;
        if (i + k > r) l = i - k - 1, r = i + k;
    }
    return {d1, d2};
}

// Polynomial rolling hash modulo 2^61 - 1 (a large Mersenne prime keeps collisions very unlikely).
struct StringHash {
    using u64 = unsigned long long;
    static constexpr u64 MOD = (1ULL << 61) - 1;
    static u64 mul(u64 a, u64 b) {
        __uint128_t c = (__uint128_t)a * b;
        u64 res = (u64)(c & MOD) + (u64)(c >> 61);
        return res >= MOD ? res - MOD : res;
    }
    std::vector<u64> h, pw;
    StringHash(const std::string &s, u64 base = 911382323ULL) : h(s.size() + 1, 0), pw(s.size() + 1, 1) {
        for (size_t i = 0; i < s.size(); ++i) {
            h[i + 1] = (mul(h[i], base) + (unsigned char)s[i] + 1) % MOD;
            pw[i + 1] = mul(pw[i], base);
        }
    }
    u64 get(int l, int r) const {  // hash of s[l, r)
        u64 v = h[r] + MOD - mul(h[l], pw[r - l]);
        return v >= MOD ? v - MOD : v;
    }
};
