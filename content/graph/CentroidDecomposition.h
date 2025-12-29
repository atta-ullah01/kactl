/**
 * Author: Emil Lenngren, Simon Lindholm
 * Date: 2011-11-29
 * License: CC0
 * Source: folklore
 * Description: Calculates a valid assignment to boolean variables a, b, c,... to a 2-SAT problem,
 * so that an expression of the type $(a||b)\&\&(!a||c)\&\&(d||!b)\&\&...$
 * becomes true, or reports that it is unsatisfiable.
 * Negated variables are represented by bit-inversions (\texttt{\tilde{}x}).
 * Usage:
 *  TwoSat ts(number of boolean variables);
 *  ts.either(0, \tilde3); // Var 0 is true or var 3 is false
 *  ts.setValue(2); // Var 2 is true
 *  ts.atMostOne({0,\tilde1,2}); // <= 1 of vars 0, \tilde1 and 2 are true
 *  ts.solve(); // Returns true iff it is solvable
 *  ts.values[0..N-1] holds the assigned values to the vars
 * Time: O(N+E), where N is the number of boolean variables, and E is the number of clauses.
 * Status: stress-tested
 */

const int MAXN = 200005;

vector<int> tree[MAXN];
bool blocked[MAXN];
int subtree_size[MAXN];
int n, k;
long long answer = 0;

int dfs_size(int u, int p) {
    subtree_size[u] = 1;
    for (int v : tree[u])
        if (v != p && !blocked[v])
            subtree_size[u] += dfs_size(v, u);
    return subtree_size[u];
}

int find_centroid(int u, int p, int total_size) {
    for (int v : tree[u])
        if (v != p && !blocked[v] && subtree_size[v] > total_size / 2)
            return find_centroid(v, u, total_size);
    return u;
}

void dfs_depths(int u, int p, int depth, vector<int>& depths) {
    if (depth > k) return;
    depths.push_back(depth);
    for (int v : tree[u])
        if (v != p && !blocked[v])
            dfs_depths(v, u, depth + 1, depths);
}

void count_paths(int u) {
    int total = dfs_size(u, -1);
    int c = find_centroid(u, -1, total);
    blocked[c] = true;

    vector<int> cnt(k + 1, 0);
    cnt[0] = 1;

    for (int v : tree[c]) if (!blocked[v]) {
        vector<int> depths;
        dfs_depths(v, c, 1, depths);

        for (int d : depths)
            if (d <= k)
                answer += cnt[k - d];

        for (int d : depths)
            if (d <= k)
                cnt[d]++;
    }

    for (int v : tree[c]) if (!blocked[v])
        count_paths(v);
}

