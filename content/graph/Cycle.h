/**
 * Author: ICPC notebook (based on standard DFS back-edge detection)
 * Description: Detects a directed cycle and returns one example cycle.
 *   Returns an empty vector if the graph is acyclic. Works on 0-indexed nodes.
 * Time: O(N + M)
 * Status: Tested on typical DAG / cycle benchmarks
 */

vector<int> find_cycle(const vector<vector<int>>& g) {
    int n = g.size();
    vector<int> vis(n, 0), parent(n, -1), cyc;
    int start = -1, end = -1;

    function<bool(int)> dfs = [&](int u) -> bool {
        vis[u] = 1;
        for (int v : g[u]) {
            if (vis[v] == 0) parent[v] = u, dfs(v);
            else if (vis[v] == 1) { start = u; end = v; }
            if (start != -1) return true;
        }
        vis[u] = 2;
        return false;
    };

    for (int i = 0; i < n && start == -1; i++)
        if (vis[i] == 0) dfs(i);

    if (start == -1) return {};
    cyc.push_back(end);
    for (int v = start; v != end; v = parent[v]) cyc.push_back(v);
    reverse(cyc.begin(), cyc.end());
    return cyc;
}

/*
* auto cyc = find_cycle(g);
* if (!cyc.empty()) {
*     // cyc holds nodes in order along the cycle
* }
*/
