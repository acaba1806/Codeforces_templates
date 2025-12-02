
#include <bits/stdc++.h>
using namespace std;

template <class T, class Merge>
struct SegmentTree {
    int n = 1;
    vector<T> st;
    Merge merge;
    T neutral;

    SegmentTree(int sz, Merge merge, T neutral) : merge(merge), neutral(neutral) { init(sz); }

    SegmentTree(const vector<T>& v, Merge merge, T neutral) : merge(merge), neutral(neutral) {
        init((int)v.size());
        for (size_t i = 0; i < v.size(); ++i) st[n + (int)i] = v[i];
        for (int i = n - 1; i > 0; --i) st[i] = merge(st[i << 1], st[i << 1 | 1]);
    }

    void init(int sz) {
        while (n < sz) n <<= 1;
        st.assign(2 * n, neutral);
    }

    void set_point(int idx, T val) {
        idx += n;
        st[idx] = val;
        for (idx >>= 1; idx; idx >>= 1) st[idx] = merge(st[idx << 1], st[idx << 1 | 1]);
    }

    T query(int l, int r) const {
        T left = neutral, right = neutral;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) left = merge(left, st[l++]);
            if (r & 1) right = merge(st[--r], right);
        }
        return merge(left, right);
    }
};
