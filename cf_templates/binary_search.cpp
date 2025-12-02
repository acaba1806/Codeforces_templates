
#include <bits/stdc++.h>
using namespace std;

template <class Predicate>
int first_true(int lo, int hi, Predicate pred) {
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (pred(mid)) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return lo;
}

template <class Predicate>
int last_true(int lo, int hi, Predicate pred) {
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (pred(mid)) {
            lo = mid;
        } else {
            hi = mid - 1;
        }
    }
    return lo;
}
