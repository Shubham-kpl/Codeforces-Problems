/**
 * coded on: 09/05/2026 00:19
 * coded by: shubham.kandpal
 */

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define vi vector<int>
#define sv(vctr) sort(vctr.begin(), vctr.end())
#define f(i, x, y) for (int i = x; i <= y; i++)

int isPrime(int n)
{
    if (n == 1)
        return 0;
    if (n == 2)
        return 1;
    if (n % 2 == 0)
        return 0;
    for (int i = 3; i * i <= n; i++)
        if (n % i == 0)
            return 0;
    return 1;
}

void solve()
{
    int n;
    cin >> n;

    if (isPrime(n))
    {
        cout << n << endl;
        return;
    }

    vi factors;

    for (int k = 2; k * k <= n; k++)
    {
        if (n % k == 0)
        {
            factors.push_back(k);
            if (k != n / k)
                factors.push_back(n / k);
        }
    }

    vi pfactors;
    for (auto i : factors)
    {
        if (isPrime(i))
            pfactors.push_back(i);
    }

    int ans = 1;
    for (auto i : pfactors)
        ans *= i;

    cout << ans << endl;
}

signed main()
{
    int t = 1;
    cin >> t;
    while (t--)
    {
        solve();
    }
}