vector<vector<int>> scc;
vector<int> comp;

void SCC(vector<vector<int>> &adj)
{
    scc.clear();
    scc.push_back({-1});
    comp.clear();
    int V = adj.size();
    V--;
    comp.resize(V + 1);
    vector<int> tin(V + 1);
    vector<int> low(V + 1);
    vector<bool> vis(V + 1);
    stack<int> st;
    for (int i = 1; i <= V; i++)
    {
        tin[i] = -1;
        low[i] = -1;
        vis[i] = false;
    }
    static int time = 0;
    function<void(int)> find_scc = [&](int u)
    {
        tin[u] = low[u] = ++time;
        st.push(u);
        vis[u] = true;
        for (auto &v : adj[u])
        {
            if (tin[v] == -1)
            {
                find_scc(v);
                low[u] = min(low[u], low[v]);
            }
            else if (vis[v])
                low[u] = min(low[u], tin[v]);
        }
        int w = 0;
        if (low[u] == tin[u])
        {
            vector<int> row;
            int ID = scc.size();
            while (st.top() != u)
            {
                w = (int)st.top();
                row.push_back(w);
                comp[w] = ID;
                vis[w] = false;
                st.pop();
            }
            w = (int)st.top();
            row.push_back(w);
            comp[w] = ID;
            scc.push_back(row);
            vis[w] = false;
            st.pop();
        }
    };
    for (int i = 1; i <= V; i++)
    {
        if (tin[i] == -1)
            find_scc(i);
    }
}

// Call this immediately after SCC to get the compressed graph
// int s_size = scc.size() - 1 (for 1 based indexing)
vector<vector<int>> build_graph(const vector<vector<int>> &adj)
{
    int n = adj.size() - 1;
    vector<vector<int>> scc_graph(scc.size());
    for (int i = 1; i <= n; i++)
    {
        for (int x : adj[i])
        {
            if (comp[i] != comp[x])
            {
                scc_graph[comp[i]].push_back(comp[x]);
            }
        }
    }
    return scc_graph;
}