
#include <bits/stdc++.h>
using namespace std;

template <class T>
struct Fenwick {
    int n;
    vector<T> bit;

    explicit Fenwick(int n = 0) { init(n); }

    void init(int n_) {
        n = n_;
        bit.assign(n + 1, T{});
    }

    void add(int idx, T delta) {
        for (int i = idx + 1; i <= n; i += i & -i) bit[i] += delta;
    }

    T sum_prefix(int idx) const {
        T res{};
        for (int i = idx + 1; i > 0; i -= i & -i) res += bit[i];
        return res;
    }

    T range_sum(int l, int r) const {
        if (r < l) return T{};
        return sum_prefix(r) - (l ? sum_prefix(l - 1) : T{});
    }

    int kth(T k) const {
        int idx = 0;
        int mask = 1;
        while (mask <= n) mask <<= 1;
        for (int step = mask; step > 0; step >>= 1) {
            int nxt = idx + step;
            if (nxt <= n && bit[nxt] < k) {
                idx = nxt;
                k -= bit[nxt];
            }
        }
        return idx;
    }
};
