
#include <bits/stdc++.h>
using namespace std;

vector<int> prefix_function(const string& s) {
    int n = (int)s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}

vector<int> z_function(const string& s) {
    int n = (int)s.size();
    vector<int> z(n, 0);
    int l = 0, r = 0;
    for (int i = 1; i < n; ++i) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
    }
    return z;
}

pair<vector<int>, vector<int>> manacher(const string& s) {
    int n = (int)s.size();
    vector<int> d1(n, 1), d2(n, 0);
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = 1;
        if (i <= r) k = min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k]) ++k;
        d1[i] = k;
        if (i + k - 1 > r) l = i - k + 1, r = i + k - 1;
    }
    for (int i = 0, l = 0, r = -1; i < n; ++i) {
        int k = 0;
        if (i <= r) k = min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k]) ++k;
        d2[i] = k;
        if (i + k - 1 > r) l = i - k, r = i + k - 1;
    }
    return {d1, d2};
}

struct RollingHash {
    static constexpr int mod1 = 1'000'000'007;
    static constexpr int mod2 = 1'000'000'009;
    int base1, base2;
    vector<int> p1, p2, h1, h2;

    explicit RollingHash(const string& s, int base = 911382323) {
        base1 = base % mod1;
        if (base1 < 256) base1 += 256;
        base2 = base % mod2;
        if (base2 < 256) base2 += 256;
        int n = (int)s.size();
        p1.assign(n + 1, 1);
        p2.assign(n + 1, 1);
        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            p1[i + 1] = (int)((long long)p1[i] * base1 % mod1);
            p2[i + 1] = (int)((long long)p2[i] * base2 % mod2);
            h1[i + 1] = (int)(((long long)h1[i] * base1 + s[i]) % mod1);
            h2[i + 1] = (int)(((long long)h2[i] * base2 + s[i]) % mod2);
        }
    }

    pair<int, int> get(int l, int r) const {
        int len = r - l;
        int x1 = (int)((h1[r] - (long long)h1[l] * p1[len]) % mod1);
        if (x1 < 0) x1 += mod1;
        int x2 = (int)((h2[r] - (long long)h2[l] * p2[len]) % mod2);
        if (x2 < 0) x2 += mod2;
        return {x1, x2};
    }
};
