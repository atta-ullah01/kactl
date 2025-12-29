/**
 * Author: Unknown
 * Date: 2002-09-13
 * Source: predates tinyKACTL
 * Description: Topological sorting. Given is an oriented graph.
 * Output is an ordering of vertices, such that there are edges only from left to right.
 * If there are cycles, the returned list will have size smaller than $n$ -- nodes reachable
 * from cycles will not be returned.
 * Time: $O(|V|+|E|)$
 * Status: stress-tested
 */
#pragma once

// Topological sort (returns empty vector if the graph has a cycle)
vector<int> topo_sort(const vector<vector<int>>& g) {
    int n = g.size();
    vector<int> indeg(n), q;
    for (int u = 0; u < n; u++)
        for (int v : g[u]) indeg[v]++;

    for (int i = 0; i < n; i++)
        if (indeg[i] == 0) q.push_back(i);

    for (int i = 0; i < (int)q.size(); i++)
        for (int v : g[q[i]])
            if (--indeg[v] == 0) q.push_back(v);

    if ((int)q.size() != n) return {}; // cycle
    return q;
}
