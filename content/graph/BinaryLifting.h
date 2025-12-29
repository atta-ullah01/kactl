/**
 * Author: Johan Sannemo
 * Date: 2015-02-06
 * License: CC0
 * Source: Folklore
 * Description: Calculate power of two jumps in a tree,
 * to support fast upward jumps and LCAs.
 * Assumes the root node points to itself.
 * Time: construction $O(N \log N)$, queries $O(\log N)$
 * Status: Tested at Petrozavodsk, also stress-tested via LCA.cpp
 */
#pragma once

const int N = 200000;
const int LOG = 20;
vector<int> g[N];
int up[N][LOG];
int depth[N];

void dfs(int v, int p) {
    up[v][0] = p;
    for (int j = 1; j < LOG; j++)
        up[v][j] = (up[v][j-1] == -1) ? -1 : up[ up[v][j-1] ][j-1];

    for (int to : g[v]) if (to != p) {
        depth[to] = depth[v] + 1;
        dfs(to, v);
    }
}

int kth_ancestor(int v, int k) {
    for (int j = 0; j < LOG; j++)
        if (k & (1<<j)) {
            v = up[v][j];
            if (v == -1) break;
        }
    return v;
}

int lca(int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);
    int d = depth[a] - depth[b];
    a = kth_ancestor(a, d);

    if (a == b) return a;

    for (int j = LOG-1; j >= 0; j--)
        if (up[a][j] != up[b][j]) {
            a = up[a][j];
            b = up[b][j];
        }
    return up[a][0];
}
