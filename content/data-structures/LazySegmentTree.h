/**
 * Author: Simon Lindholm
 * Date: 2016-10-08
 * License: CC0
 * Source: me
 * Description: Segment tree with ability to add or set values of large intervals, and compute max of intervals.
 * Can be changed to other things.
 * Use with a bump allocator for better performance, and SmallPtr or implicit indices to save memory.
 * Time: O(\log N).
 * Usage: Node* tr = new Node(v, 0, sz(v));
 * Status: stress-tested a bit
 */
#pragma once

#include <bits/stdc++.h>
struct DynamicSegTree {
    struct Node {
        long long sum = 0, lzset = -1, lzinc = 0;
        Node *L = nullptr, *R = nullptr;
    };
    Node* root = nullptr;
    int Lbound, Rbound; 
    DynamicSegTree(int L, int R) : Lbound(L), Rbound(R) {}
    Node* ensure(Node* &p) { if (!p) p = new Node(); return p; }
    void apply(Node* p, int len, long long setv, long long incv) {
        if (setv != -1) {
            p->lzset = setv;
            p->lzinc = 0;
            p->sum   = setv * 1LL * len;
        }
        if (incv) {
            p->lzinc += incv;
            p->sum   += incv * 1LL * len;
        }
    }
    void push(Node* p, int l, int r) {
        if (!p || (p->lzset == -1 && p->lzinc == 0)) return;
        int m = (l + r) >> 1;
        apply(ensure(p->L), m - l + 1, p->lzset, p->lzinc);
        apply(ensure(p->R), r - m,     p->lzset, p->lzinc);
        p->lzset = -1;
        p->lzinc = 0;
    }
    void upset(Node* &p, int ul, int ur, int val, int l, int r) {
        if (ur < l || r < ul) return;
        ensure(p);
        if (ul <= l && r <= ur) return apply(p, r-l+1, val, 0);
        push(p,l,r);
        int m = (l+r)>>1;
        upset(p->L, ul, ur, val, l, m);
        upset(p->R, ul, ur, val, m+1, r);
        p->sum = (p->L?p->L->sum:0) + (p->R?p->R->sum:0);
    }
    void upinc(Node* &p, int ul, int ur, int val, int l, int r) {
        if (ur < l || r < ul) return;
        ensure(p);
        if (ul <= l && r <= ur) return apply(p, r-l+1, -1, val);
        push(p,l,r);
        int m = (l+r)>>1;
        upinc(p->L, ul, ur, val, l, m);
        upinc(p->R, ul, ur, val, m+1, r);
        p->sum = (p->L?p->L->sum:0) + (p->R?p->R->sum:0);
    }
    long long query(Node* p, int ql, int qr, int l, int r) {
        if (!p || qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return p->sum;
        push(p,l,r);
        int m = (l+r)>>1;
        return query(p->L, ql, qr, l, m)
             + query(p->R, ql, qr, m+1, r);
    }

    // public API (0-indexed, inclusive)
    void range_set(int l, int r, int x) { upset(root, l, r, x, Lbound, Rbound); }
    void range_add(int l, int r, int x) { upinc(root, l, r, x, Lbound, Rbound); }
    long long range_sum(int l, int r)   { return query(root, l, r, Lbound, Rbound); }
};

