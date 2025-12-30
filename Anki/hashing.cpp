// Constants for hashing
const int P = 239017;
const int MOD1 = 1e9 + 7;
const int MOD2 = 1e9 + 9;

// Utility functions for modular arithmetic
int add(int a, int b, int mod) { return (a + b) % mod; }
int sub(int a, int b, int mod) { return (a - b + mod) % mod; }
int mul(int a, int b, int mod) { return (1LL * a * b) % mod; }

// Class for handling string hashing
class StringHash {
public:
    StringHash(const string& s)
        : n(s.size()), p1(n + 1), p2(n + 1), h1(n + 1), h2(n + 1) {
        p1[0] = 1;
        p2[0] = 1;
        for (int i = 0; i < n; ++i) {
            h1[i + 1] = add(mul(h1[i], P, MOD1), s[i], MOD1);
            h2[i + 1] = add(mul(h2[i], P, MOD2), s[i], MOD2);
            p1[i + 1] = mul(p1[i], P, MOD1);
            p2[i + 1] = mul(p2[i], P, MOD2);
        }
    }

    pair<int, int> getHash(int l, int r) {
        int hash1 = sub(h1[r + 1], mul(h1[l], p1[r - l + 1], MOD1), MOD1);
        int hash2 = sub(h2[r + 1], mul(h2[l], p2[r - l + 1], MOD2), MOD2);
        return {hash1, hash2};
    }

private:
    int n;
    vector<int> p1, p2, h1, h2;
};

// Custom hash function for unordered_map with pair keys
struct pair_hash {
    template <class T1, class T2>
    std::size_t operator()(const std::pair<T1, T2>& p) const {
        auto h1 = std::hash<T1>{}(p.first);
        auto h2 = std::hash<T2>{}(p.second);
        return h1 ^ h2;
    }
};
