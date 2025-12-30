
const int MOD = (int)1e9 + 7;

int add(int x, int y)
{
    return (((x) % MOD + (y) % MOD) % MOD + MOD) % MOD;
}

int mul(int x, int y)
{
    return ((x % MOD) * 1ll * (y % MOD)) % MOD;
}

int binpow(int x, int y)
{
    int z = 1;
    while (y)
    {
        if (y % 2 == 1)
            z = mul(z, x);
        x = mul(x, x);
        y /= 2;
    }
    return z;
}

int inv(int x)
{
    return binpow(x, MOD - 2);
}

int divide(int x, int y)
{
    return mul(x, inv(y));
}