
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

ll gcd_ll(ll a, ll b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return a < 0 ? -a : a;
}

ll lcm_ll(ll a, ll b) {
    if (a == 0 || b == 0) return 0;
    return (__int128)abs(a) / gcd_ll(a, b) * abs(b);
}

ll mod_pow(ll a, ll e, ll mod) {
    a %= mod;
    ll res = 1 % mod;
    while (e > 0) {
        if (e & 1) res = (__int128)res * a % mod;
        a = (__int128)a * a % mod;
        e >>= 1;
    }
    return res;
}

ll mod_inv(ll a, ll mod) {
    ll b = mod, u = 1, v = 0;
    while (b) {
        ll t = a / b;
        a -= t * b;
        swap(a, b);
        u -= t * v;
        swap(u, v);
    }
    if (a != 1 && a != -1) return -1;
    if (u < 0) u += mod;
    return u;
}

struct Comb {
    int n, mod;
    vector<int> fact, inv_fact;

    Comb(int n, int mod) : n(n), mod(mod), fact(n + 1), inv_fact(n + 1) {
        fact[0] = 1;
        for (int i = 1; i <= n; ++i) fact[i] = (int)((ll)fact[i - 1] * i % mod);
        inv_fact[n] = (int)mod_pow(fact[n], mod - 2, mod);
        for (int i = n; i > 0; --i) inv_fact[i - 1] = (int)((ll)inv_fact[i] * i % mod);
    }

    int C(int nn, int k) const {
        if (k < 0 || k > nn || nn > n) return 0;
        return (int)((ll)fact[nn] * inv_fact[k] % mod * inv_fact[nn - k] % mod);
    }
};

vector<int> sieve(int n) {
    vector<int> primes;
    vector<char> is_composite(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        if (!is_composite[i]) primes.push_back(i);
        for (int p : primes) {
            if (i * p > n) break;
            is_composite[i * p] = 1;
            if (i % p == 0) break;
        }
    }
    return primes;
}
