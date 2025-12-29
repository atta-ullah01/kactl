/**
 * Author: Simon Lindholm
 * Date: 2015-02-18
 * License: CC0
 * Source: marian's (TC) code
 * Description: Aho-Corasick automaton, used for multiple pattern matching.
 * Initialize with AhoCorasick ac(patterns); the automaton start node will be at index 0.
 * find(word) returns for each position the index of the longest word that ends there, or -1 if none.
 * findAll($-$, word) finds all words (up to $N \sqrt N$ many if no duplicate patterns)
 * that start at each position (shortest first).
 * Duplicate patterns are allowed; empty patterns are not.
 * To find the longest words that start at each position, reverse all input.
 * For large alphabets, split each symbol into chunks, with sentinel bits for symbol boundaries.
 * Time: construction takes $O(26N)$, where $N =$ sum of length of patterns.
 * find(x) is $O(N)$, where N = length of x. findAll is $O(NM)$.
 * Status: stress-tested
 */
#pragma once
struct Aho {
    static const int A = 26;
    struct Node {
        int nxt[A];
        int link, out;           // link = suffix link, out = number of patterns ending here
        Node() : link(0), out(0) { fill(nxt, nxt + A, -1); }
    };

    vector<Node> t;
    Aho() { t.emplace_back(); }  // root = 0
    void add(string s) {         // insert pattern
        int v = 0;
        for (char c : s) {
            int x = c - 'a';
            if (t[v].nxt[x] == -1) {
                t[v].nxt[x] = t.size();
                t.emplace_back();
            }
            v = t[v].nxt[x];
        }
        t[v].out++;              // mark terminal
    }
    void build() {               // build suffix links + automaton transitions
        queue<int> q;
        for (int x = 0; x < A; x++) {
            int u = t[0].nxt[x];
            if (u != -1) q.push(u), t[u].link = 0;
            else t[0].nxt[x] = 0;
        }

        while (!q.empty()) {
            int v = q.front(); q.pop();
            int L = t[v].link;

            t[v].out += t[L].out;   // propagate terminal counts via suffix link

            for (int x = 0; x < A; x++) {
                int u = t[v].nxt[x];
                if (u != -1) {
                    t[u].link = t[L].nxt[x];
                    q.push(u);
                } else {
                    t[v].nxt[x] = t[L].nxt[x];
                }
            }
        }
    }
    long long match(const string& s) {   // total pattern matches in text
        int v = 0;
        long long ans = 0;
        for (char c : s) {
            v = t[v].nxt[c - 'a'];
            ans += t[v].out;
        }
        return ans;
    }
};
