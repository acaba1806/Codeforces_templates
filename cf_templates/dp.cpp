
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
constexpr ll NEG_INF = -(ll)4e18;

struct Memo1D {
    vector<ll> dp;
    vector<char> vis;
    ll unset;
    function<ll(int, Memo1D&)> func;

    Memo1D(int n, function<ll(int, Memo1D&)> func, ll unset = NEG_INF)
        : dp(n, unset), vis(n, 0), unset(unset), func(move(func)) {}

    ll get(int i) {
        if (i < 0 || i >= (int)dp.size()) return unset;
        if (vis[i]) return dp[i];
        vis[i] = 1;
        dp[i] = func(i, *this);
        return dp[i];
    }
};

struct Memo2D {
    int n, m;
    vector<vector<ll>> dp;
    vector<vector<char>> vis;
    ll unset;
    function<ll(int, int, Memo2D&)> func;

    Memo2D(int n, int m, function<ll(int, int, Memo2D&)> func, ll unset = NEG_INF)
        : n(n), m(m), dp(n, vector<ll>(m, unset)), vis(n, vector<char>(m, 0)), unset(unset), func(move(func)) {}

    ll get(int i, int j) {
        if (i < 0 || i >= n || j < 0 || j >= m) return unset;
        if (vis[i][j]) return dp[i][j];
        vis[i][j] = 1;
        dp[i][j] = func(i, j, *this);
        return dp[i][j];
    }
};

vector<ll> knap01(const vector<int>& wt, const vector<ll>& val, int cap) {
    vector<ll> dp(cap + 1, NEG_INF);
    dp[0] = 0;
    for (size_t idx = 0; idx < wt.size(); ++idx) {
        int w = wt[idx];
        ll v = val[idx];
        for (int c = cap; c >= w; --c) {
            dp[c] = max(dp[c], dp[c - w] + v);
        }
    }
    return dp;
}
