/**
 * Author: Simon Lindholm
 * Date: 2020-05-30
 * License: CC0
 * Source: https://en.wikipedia.org/wiki/Barrett_reduction
 * Description: Compute $a \% b$ about 5 times faster than usual, where $b$ is constant but not known at compile time.
 * Returns a value congruent to $a \pmod b$ in the range $[0, 2b)$.
 * Status: proven correct, stress-tested
 * Measured as having 4 times lower latency, and 8 times higher throughput, see stress-test.
 * Details:
 * More precisely, it can be proven that the result equals 0 only if $a = 0$,
 * and otherwise lies in $[1, (1 + a/2^64) * b)$.
 */

// n = number of bits, f size = 1<<n
using ll = long long;

void subset_zeta(vector<ll>& g, int n) {
    for (int b = 0; b < n; b++)
        for (int m = 0; m < (1<<n); m++)
            if (m & (1<<b)) g[m] += g[m ^ (1<<b)]; // use - instead + for mobius
}

void superset_zeta(vector<ll>& g, int n) {
    for (int b = 0; b < n; b++)
        for (int m = 0; m < (1<<n); m++)
            if (!(m & (1<<b))) g[m] += g[m | (1<<b)];
}
