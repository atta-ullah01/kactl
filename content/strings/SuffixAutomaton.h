/**
 * Author: Unknown
 * Date: 2017-05-15
 * Source: https://e-maxx.ru/algo/ukkonen
 * Description: Ukkonen's algorithm for online suffix tree construction.
 *  Each node contains indices [l, r) into the string, and a list of child nodes.
 *  Suffixes are given by traversals of this tree, joining [l, r) substrings.
 *  The root is 0 (has l = -1, r = 0), non-existent children are -1.
 *  To get a complete tree, append a dummy symbol -- otherwise it may contain
 *  an incomplete path (still useful for substring matching, though).
 * Time: $O(26N)$
 * Status: stress-tested a bit
 */

#pragma once
struct SAM {
    struct Node {
        int next[26];
        int link, len;
        long long ways;          // optional: DP cache for counting substrings
        Node() : link(-1), len(0), ways(-1) { fill(next, next+26, -1); }
    };
    vector<Node> st;
    int last;
    SAM(int n = 0) {             // reserve optionally
        st.reserve(2*(n+1));
        st.push_back(Node());
        last = 0;
    }
    void extend(char c) {
        int x = c - 'a';
        int cur = st.size();
        st.push_back(Node());
        st[cur].len = st[last].len + 1;

        int p = last;
        while (p != -1 && st[p].next[x] == -1) {
            st[p].next[x] = cur;
            p = st[p].link;
        }
        if (p == -1) st[cur].link = 0;
        else {
            int q = st[p].next[x];
            if (st[p].len + 1 == st[q].len) st[cur].link = q;
            else {
                int clone = st.size();
                st.push_back(st[q]);              // copy q
                st[clone].len = st[p].len + 1;

                while (p != -1 && st[p].next[x] == q) {
                    st[p].next[x] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }
    void build(const string& s) {
        for (char c : s) extend(c);
    }
    bool contains(const string& t) {       // check substring existence
        int v = 0;
        for (char c : t) {
            v = st[v].next[c - 'a'];
            if (v == -1) return false;
        }
        return true;
    }
    long long distinct_substrings() {      // (len[v] - len[link[v]])
        long long ans = 0;
        for (int v = 1; v < (int)st.size(); v++)
            ans += st[v].len - st[st[v].link].len;
        return ans;
    }
};
