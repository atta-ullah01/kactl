struct Congruence
{
    long long a, m;
};

long long gcd_extended(long long a, long long b, long long &x, long long &y)
{
    if (a == 0)
    {
        x = 0;
        y = 1;
        return b;
    }
    long long x1, y1;
    long long gcd = gcd_extended(b % a, a, x1, y1);
    x = y1 - (b / a) * x1;
    y = x1;
    return gcd;
}

long long mod_inv(long long a, long long m)
{
    long long x, y;
    long long g = gcd_extended(a, m, x, y);
    if (g != 1)
    {
        return -1; // Modular inverse does not exist
    }
    else
    {
        return (x % m + m) % m;
    }
}

long long chinese_remainder_theorem(vector<Congruence> const &congruences)
{
    long long M = 1;
    for (auto const &congruence : congruences)
    {
        M *= congruence.m;
    }

    long long solution = 0;
    for (auto const &congruence : congruences)
    {
        long long a_i = congruence.a;
        long long M_i = M / congruence.m;
        long long N_i = mod_inv(M_i, congruence.m);
        if (N_i == -1)
        {
            throw runtime_error("Modular inverse does not exist");
        }
        solution = (solution + a_i * M_i % M * N_i) % M;
    }
    return solution;
}
