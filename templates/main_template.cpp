// Starter file for contests. Compile: g++ -std=c++17 -O2 -Wall -Wextra -o main main_template.cpp
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;
#define all(x) (x).begin(), (x).end()

void solve() {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;
    cout << accumulate(all(a), 0LL) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    // cin >> t;  // uncomment for multi-test input
    while (t--) solve();
    return 0;
}
