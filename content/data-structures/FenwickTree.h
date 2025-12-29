/**
 * Author: Lukas Polacek
 * Date: 2009-10-30
 * License: CC0
 * Source: folklore/TopCoder
 * Description: Computes partial sums a[0] + a[1] + ... + a[pos - 1], and updates single elements a[i],
 * taking the difference between the old and new value.
 * Time: Both operations are $O(\log N)$.
 * Status: Stress-tested
 */
#pragma once

struct Fenwick {
    int n;
    vector<long long> t;
    Fenwick(int n): n(n), t(n + 1, 0) {}
    void add(int i, long long v) {          // a[i] += v   (1-based)
        for (; i <= n; i += i & -i)
            t[i] += v;
    }
    long long sum(int i) {                  // sum of [1..i]
        long long r = 0;
        for (; i > 0; i -= i & -i)
            r += t[i];
        return r;
    }
    long long range(int l, int r) {         // sum of [l..r]
        return sum(r) - sum(l - 1);
    }
    int lower_bound(long long s) {          // min i s.t. sum(i) >= s
        if (s <= 0) return 1;
        int i = 0, pw = 1 << 20;            // choose >= highest power >= n
        while (pw) {
            if (i + pw <= n && t[i + pw] < s)
                s -= t[i += pw];
            pw >>= 1;
        }
        return i + 1 > n ? n + 1 : i + 1;   // n+1 means not found
    }
};
