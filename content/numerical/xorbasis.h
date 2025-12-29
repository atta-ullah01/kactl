/**
 * Author: Lucian Bicsi
 * Date: 2017-10-31
 * License: CC0
 * Source: Wikipedia
 * Description: Recovers any $n$-order linear recurrence relation from the first
 * $2n$ terms of the recurrence.
 * Useful for guessing linear recurrences after brute-forcing the first terms.
 * Should work on any field, but numerical stability for floats is not guaranteed.
 * Output will have size $\le n$.
 * Usage: berlekampMassey({0, 1, 1, 3, 5, 11}) // {1, 2}
 * Time: O(N^2)
 * Status: bruteforce-tested mod 5 for n <= 5 and all s
 */

const int D = 60;

struct LB {
    long long b[D]{};       // b[i] has vector with highest bit i
    bool zero = false;      // subset XOR = 0 possible
    int sz = 0;             // rank

    void insert(long long x) {
        for (int i = D-1; i >= 0; --i) if (x & (1LL<<i)) {
            if (!b[i]) { b[i] = x; sz++; return; }
            x ^= b[i];
        }
        if (x == 0) zero = true;
    }

    bool can(long long x) const {
        for (int i = D-1; i >= 0; --i)
            if (x & (1LL<<i)) x ^= b[i];
        return x == 0;
    }

    long long max_xor(long long cur = 0) const {
        long long ans = cur;
        for (int i = D-1; i >= 0; --i)
            ans = max(ans, ans ^ b[i]);
        return ans;
    }

    long long min_xor() const {           // smallest non-negative XOR
        if (sz == 0) return 0;
        long long x = 0;
        for (int i = 0; i < D; ++i) if (b[i]) return b[i];
        return 0;
    }

    // K-th smallest XOR (1-based). Returns -1 if k is invalid.
    long long kth(long long k) const {
        vector<long long> v;
        v.reserve(sz);
        for (int i = 0; i < D; ++i) if (b[i]) {
            long long x = b[i];
            for (int j = i-1; j >= 0; --j) if (b[j]) x = min(x, x ^ b[j]);
            v.push_back(x);
        }
        sort(v.begin(), v.end());         // fully reduced, ascending

        if (zero) k--;                    // 0 is the first
        if (k == 0) return 0;
        if (k >= (1LL << v.size())) return -1;

        long long ans = 0;
        for (int i = 0; i < (int)v.size(); ++i)
            if (k >> i & 1) ans ^= v[i];
        return ans;
    }
};

