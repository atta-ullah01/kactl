/**
 * Author: Benjamin Qi, Oleksandr Kulkov, chilli
 * Date: 2020-01-12
 * License: CC0
 * Source: https://codeforces.com/blog/entry/53170, https://github.com/bqi343/USACO/blob/master/Implementations/content/graphs%20(12)/Trees%20(10)/HLD%20(10.3).h
 * Description: Decomposes a tree into vertex disjoint heavy paths and light
 * edges such that the path from any leaf to the root contains at most log(n)
 * light edges. Code does additive modifications and max queries, but can
 * support commutative segtree modifications/queries on paths and subtrees.
 * Takes as input the full adjacency list. VALS\_EDGES being true means that
 * values are stored in the edges, as opposed to the nodes. All values
 * initialized to the segtree default. Root must be 0.
 * Time: O((\log N)^2)
 * Status: stress-tested against old HLD
 */
#pragma once

const int N = 2e5 + 5;
int n;
int T[2 * N];
vector<int> g[N];
int dep[N], par[N], pos[N], head[N];

void upd(int p, int v) {
    for (T[p += n] = v; p > 1; p >>= 1)
        T[p >> 1] = max(T[p], T[p ^ 1]);
}

int qr(int l, int r) {
    int res = INT_MIN; r++;
    for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
        if (l & 1) res = max(res, T[l++]);
        if (r & 1) res = max(res, T[--r]);
    }
    return res;
}

int dfs(int u, int p = -1, int d = 0) {
    dep[u] = d; par[u] = p;
    int sz = 1, mx = 0, q = -1;
    for (int i = 0; i < (int)g[u].size(); ++i) {
        int v = g[u][i];
        if (v == p) continue;
        int s = dfs(v, u, d + 1);
        if (s > mx) mx = s, q = i;
        sz += s;
    }
    if (q >= 0) swap(g[u][0], g[u][q]);
    return sz;
}

void decomp(int u, int p = -1, int h = 1) {
    static int t = 0;
    pos[u] = t++; head[u] = h;
    for (int i = 0; i < (int)g[u].size(); ++i) {
        int v = g[u][i];
        if (v == p) continue;
        if (i == 0) decomp(v, u, h);
        else decomp(v, u, v);
    }
}

int query_path(int u, int v) {
    int res = INT_MIN;
    while (head[u] != head[v]) {
        if (dep[head[u]] < dep[head[v]]) swap(u, v);
        res = max(res, qr(pos[head[u]], pos[u]));
        u = par[head[u]];
    }
    if (dep[u] < dep[v]) swap(u, v);
    return max(res, qr(pos[v], pos[u]));
}
