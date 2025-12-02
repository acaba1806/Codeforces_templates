
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

vector<ll> build_prefix(const vector<int>& a) {
    int n = (int)a.size();
    vector<ll> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + a[i];
    return pref;
}

ll range_sum(const vector<ll>& pref, int l, int r) {
    l = max(l, 0);
    r = min(r, (int)pref.size() - 1);
    if (l >= r) return 0;
    return pref[r] - pref[l];
}

vector<vector<ll>> build_prefix2d(const vector<vector<int>>& a) {
    int n = (int)a.size();
    int m = n ? (int)a[0].size() : 0;
    vector<vector<ll>> pref(n + 1, vector<ll>(m + 1, 0));
    for (int i = 0; i < n; ++i) {
        ll row = 0;
        for (int j = 0; j < m; ++j) {
            row += a[i][j];
            pref[i + 1][j + 1] = pref[i][j + 1] + row;
        }
    }
    return pref;
}

ll rect_sum(const vector<vector<ll>>& pref, int x1, int y1, int x2, int y2) {
    x1 = max(x1, 0);
    y1 = max(y1, 0);
    x2 = min(x2, (int)pref.size() - 1);
    y2 = min(y2, (int)pref[0].size() - 1);
    if (x1 >= x2 || y1 >= y2) return 0;
    return pref[x2][y2] - pref[x1][y2] - pref[x2][y1] + pref[x1][y1];
}
