
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;

constexpr int INF = 0x3f3f3f3f;
constexpr ll INF64 = (ll)4e18;
constexpr int MOD = 1'000'000'007;
constexpr bool MULTI_TEST = true;

template <class T>
bool ckmin(T& a, const T& b) {
    if (b < a) {
        a = b;
        return true;
    }
    return false;
}

template <class T>
bool ckmax(T& a, const T& b) {
    if (b > a) {
        a = b;
        return true;
    }
    return false;
}

int safe_mod(ll x, int mod = MOD) {
    x %= mod;
    if (x < 0) x += mod;
    return int(x);
}

ll add_mod(ll a, ll b, int mod = MOD) {
    return safe_mod(a + b, mod);
}

ll mul_mod(ll a, ll b, int mod = MOD) {
    return safe_mod((__int128)a * (__int128)b % mod, mod);
}

template <class T>
void read_vector(vector<T>& v) {
    for (auto& x : v) cin >> x;
}

void solve() {
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1;
    if constexpr (MULTI_TEST) {
        if (!(cin >> T)) return 0;
    }
    for (int tc = 1; tc <= T; ++tc) {
        solve();
    }
    return 0;
}
