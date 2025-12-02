#include <bits/stdc++.h>
using namespace std;

int longest_at_most_k_distinct(const vector<int>& a, int k) {
    unordered_map<int, int> freq;
    int distinct = 0;
    int best = 0;
    int l = 0;
    for (int r = 0; r < (int)a.size(); ++r) {
        if (++freq[a[r]] == 1) ++distinct;
        while (distinct > k) {
            if (--freq[a[l]] == 0) {
                freq.erase(a[l]);
                --distinct;
            }
            ++l;
        }
        best = max(best, r - l + 1);
    }
    return best;
}

int min_window_with_sum_at_least(const vector<int>& a, long long target) {
    int n = (int)a.size();
    int best = n + 1;
    int l = 0;
    long long cur = 0;
    for (int r = 0; r < n; ++r) {
        cur += a[r];
        while (l <= r && cur - a[l] >= target) {
            cur -= a[l];
            ++l;
        }
        if (cur >= target) best = min(best, r - l + 1);
    }
    return best == n + 1 ? -1 : best;
}
