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

struct Line {
    long long m, b;
    long long val(long long x) const { return m * x + b; }
};

struct Node {
    Line ln;
    Node *l = 0, *r = 0;
    Node(Line v) : ln(v) {}
};

struct LiChao {
    const long long L, R; // valid x-range (inclusive)
    Node* root = 0;
    LiChao(long long l, long long r) : L(l), R(r) {}

    void add_line(Line nw) { insert(nw, L, R, root); }

    long long query(long long x) const { return get(x, L, R, root); }

    void insert(Line nw, long long l, long long r, Node* &nd) {
        if (!nd) { nd = new Node(nw); return; }
        long long mid = (l + r) >> 1;
        bool left  = nw.val(l)  < nd->ln.val(l);
        bool mbetter = nw.val(mid) < nd->ln.val(mid);

        if (mbetter) swap(nw, nd->ln);

        if (r == l) return;
        if (left != mbetter)
            insert(nw, l, mid, nd->l);
        else
            insert(nw, mid + 1, r, nd->r);
    }

    long long get(long long x, long long l, long long r, Node* nd) const {
        if (!nd) return LLONG_MAX;
        long long res = nd->ln.val(x);
        if (l == r) return res;
        long long mid = (l + r) >> 1;
        if (x <= mid) return min(res, get(x, l, mid, nd->l));
        return min(res, get(x, mid + 1, r, nd->r));
    }
};

// use
LiChao lc(-1e9, 1e9);          // choose domain for x
lc.add_line({m, b});           // add y = m*x + b
long long ans = lc.query(x);   // min over inserted lines at x


