/**
 * Author: Emil Lenngren, Simon Lindholm
 * Date: 2011-11-29
 * License: CC0
 * Source: folklore
 * Description: Calculates a valid assignment to boolean variables a, b, c,... to a 2-SAT problem,
 * so that an expression of the type $(a||b)\&\&(!a||c)\&\&(d||!b)\&\&...$
 * becomes true, or reports that it is unsatisfiable.
 * Time: O(N+E), where N is the number of boolean variables, and E is the number of clauses.
 * Status: stress-tested
 */
#pragma once

struct twoSAT {
    int n;
    vector<vector<int>> g, rg;
    vector<int> order, comp, val, used;

    TwoSAT(int n): n(n), g(2*n), rg(2*n), used(2*n,0), comp(2*n,-1), val(n,0) {}

    int var(int x, bool b) { return x<<1 | b; }

    void add_imp(int a, int b) {
        g[a].push_back(b);
        rg[b].push_back(a);
    }

    // (x = bx) OR (y = by)
    void add_or(int x, bool bx, int y, bool by) {
        add_imp(var(x,!bx), var(y,by));
        add_imp(var(y,!by), var(x,bx));
    }

    void dfs1(int u){
        used[u]=1;
        for(int v:g[u]) if(!used[v]) dfs1(v);
        order.push_back(u);
    }

    void dfs2(int u,int c){
        comp[u]=c;
        for(int v:rg[u]) if(comp[v]==-1) dfs2(v,c);
    }

    bool solve(){
        for(int i=0;i<2*n;i++) if(!used[i]) dfs1(i);
        reverse(order.begin(),order.end());
        int cid=0;
        for(int u:order) if(comp[u]==-1) dfs2(u,cid++);
        for(int i=0;i<n;i++){
            if(comp[2*i]==comp[2*i+1]) return false;
            val[i]=comp[2*i] > comp[2*i+1];
        }
        return true;
    }

    vector<int> assignment(){ return val; }
};

/*
* int n; 
* cin >> n;
* TwoSAT sat(n);
* 
* example constraints:
* sat.add_or(x, true, y, false);   // (x is true) OR (y is false)
* 
* if(!sat.solve()) {
*     cout << "IMPOSSIBLE\n";
* } else {
*     auto res = sat.assignment();
*     // res[i] gives value of variable i
* }
*/
