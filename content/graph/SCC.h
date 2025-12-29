/**
 * Author: Lukas Polacek
 * Date: 2009-10-28
 * License: CC0
 * Source: Czech graph algorithms book, by Demel. (Tarjan's algorithm)
 * Description: Finds strongly connected components in a
 * directed graph. If vertices $u, v$ belong to the same component,
 * we can reach $u$ from $v$ and vice versa.
 * Usage: scc(graph, [\&](vi\& v) { ... }) visits all components
 * in reverse topological order. comp[i] holds the component
 * index of a node (a component only has edges to components with
 * lower index). ncomps will contain the number of components.
 * Time: O(E + V)
 * Status: Bruteforce-tested for N <= 5
 */
#pragma once

vector<int> d, comp, st;
int tim = 0, sc = 0;

template<class G,class F>
int dfs(int u,const G& g,F& f){
    int low = d[u] = ++tim;
    st.push_back(u);
    for(int v:g[u]) if(comp[v]<0){
        if(!d[v]) low = min(low, dfs(v,g,f));
        else low = min(low, d[v]);
    }
    if(low==d[u]){
        vector<int> c;
        while(true){
            int x = st.back(); st.pop_back();
            comp[x]=sc; c.push_back(x);
            if(x==u) break;
        }
        f(c);
        sc++;
    }
    return low;
}

template<class G,class F>
void scc(const G& g,F f){
    int n=g.size();
    d.assign(n,0); comp.assign(n,-1);
    st.clear(); tim=sc=0;
    for(int i=0;i<n;i++) if(comp[i]<0) dfs(i,g,f);
}

/*
* scc(g,[&](const vector<int>& c){
* callback receives each SCC (as a vector of nodes
* });
*/
