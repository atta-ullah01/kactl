class BIT
{
public:
    int siz;
    vector<int> bit;
    BIT(int n) : siz(n + 2), bit(n + 2){};

    void update(int x, int val)
    {
        for (; x < siz; x += (x & (-x)))
            bit[x] += val;
    }
    int query(int x)
    {
        int res = 0;
        for (; x > 0; x -= (x & (-x)))
            res += bit[x];
        return res;
    }
};