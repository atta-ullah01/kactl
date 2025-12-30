
//smallest prime factor && spf[i] == i -> then the number is prime
int spf[(int)1e7 + 1];
void sieve()
{

    iota(spf, spf + (int)1e7 + 1, 0);
    for (int i = 2; i * i <= 1e7; i++)
    {

        if (spf[i] == i)
        {

            for (int j = i * i; j <= 1e7; j += i)
            {
                if (spf[j] == j)
                    spf[j] = i;
            }
        }
    }
}
