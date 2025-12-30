
vector<int> manacher(string &s)
{
    string t;
    t += '$';
    for (auto &c : s)
        t += '#', t += c;
    t += '#';
    int n = t.size();
    vector<int> p(n + 1, 0);
    int l = 1, r = 1;
    t += '^';
    for (int i = 1; i <= n; ++i)
    {
        p[i] = max(0ll, min(p[l + r - i], r - i));
        while (t[i - p[i]] == t[i + p[i]])
            p[i]++;
        if (p[i] + i > r)
        {
            l = i - p[i];
            r = i + p[i];
        }
    }
    return vector<int>(begin(p) + 2, end(p) - 2);
}
/*
    ind i => 2*i
    even i => 2*i + 1
    for range p[l + r] = > l + r for (l....r) to not be a palindrome
*/