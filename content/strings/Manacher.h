/**
 * Author: User adamant on CodeForces
 * Source: http://codeforces.com/blog/entry/12143
 * Description: For each position in a string, computes p[0][i] = half length of
 *  longest even palindrome around pos i, p[1][i] = longest odd (half rounded down).
 * Time: O(N)
 * Status: Stress-tested
 */
#pragma once

array<vector<int>, 2> manacher(const string& s) {
    int n = s.size();
    array<vector<int>, 2> p = {vector<int>(n), vector<int>(n)};
    for (int z = 0; z < 2; z++) {          // z = 0 -> even, z = 1 -> odd
        int l = 0, r = -1;
        for (int i = 0; i < n; i++) {
            int k = (i > r ? 0 : min(p[z][l + r - i + z], r - i + 1));
            while (i - k - 1 + z >= 0 && i + k < n && s[i - k - 1 + z] == s[i + k]) k++;
            p[z][i] = k;
            if (i + k - 1 > r) {
                l = i - k + 1 - z;
                r = i + k - 1;
            }
        }
    }
    return p;
}

string longest_pal(const string& s, const array<vector<int>,2>& p) {
    int n = s.size(), best = 0, L = 0;
    for (int i = 0; i < n; i++) {
        int len = 2*p[1][i] - 1;
        if (len > best) best = len, L = i - p[1][i] + 1;
        len = 2*p[0][i];
        if (len > best) best = len, L = i - p[0][i];
    }
    return s.substr(L, best);
}
