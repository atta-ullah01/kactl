
/*
    --> Ankit singh sisodya
*/
#include <bits/stdc++.h>
#define int long long
using namespace std;

#define debug(...) 42
#define fastio()                      \
    ios_base::sync_with_stdio(false); \
    cin.tie(NULL);

#ifndef ONLINE_JUDGE
#include "algo.h";
#endif

std::mt19937_64 rng{std::chrono::steady_clock::now().time_since_epoch().count()};
int test = 0;
void solve()
{
    cout << "Case #" << ++test << ": ";
}

void main_()
{
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int t = 1;
    cin >> t;
    while (t-- > 0)
        solve();
    // implement your solution here
}

static void run_with_stack_size(void (*func)(void), size_t stsize)
{
    char *stack, *send;
    stack = (char *)malloc(stsize);
    send = stack + stsize - 16;
    send = (char *)((uintptr_t)send / 16 * 16);
    asm volatile(
        "mov x20, sp\n"
        "mov sp, %0\n"
        :
        : "r"(send)
        : "x20");
    func();
    asm volatile(
        "mov sp, x20\n"
        :
        :
        : "x20");
    free(stack);
}
signed main()
{
    run_with_stack_size(main_, 1024 * 1024 * 1024); // run with a 1 GiB stack
    return 0;
}