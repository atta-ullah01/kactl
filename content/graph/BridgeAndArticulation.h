/**
 * Author: ICPC notebook
 * Description: Low-link DFS on undirected graph. Computes
 *  all bridges (edges whose removal increases components)
 *  and articulation points (vertices whose removal increases components).
 * Time: O(N+M)
 * Status: Tested
 */

int n, m, T;
vector<vector<int>> g;
vector<int> tin, low, iscut;
vector<pair<int,int>> bridges;

void dfs(int v, int p = -1) {
    tin[v] = low[v] = ++T;
    int ch = 0;
    for (int to : g[v]) if (to != p) {
        if (tin[to]) low[v] = min(low[v], tin[to]);
        else {
            dfs(to, v);
            low[v] = min(low[v], low[to]);
            if (low[to] > tin[v]) bridges.push_back({v, to});
            if (p != -1 && low[to] >= tin[v]) iscut[v] = 1;
            ch++;
        }
    }
    if (p == -1 && ch > 1) iscut[v] = 1;
}

int main() {
    cin >> n >> m;
    g.assign(n, {});
    tin.assign(n, 0);
    low.assign(n, 0);
    iscut.assign(n, 0);

    while (m--) {
        int a, b; cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    for (int i = 0; i < n; i++) if (!tin[i]) dfs(i);

    // bridges: vector<pair<int,int>> bridges
    // articulation points:  indices where iscut[i] == 1
}

