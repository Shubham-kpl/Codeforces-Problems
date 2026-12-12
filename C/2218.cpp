/**
 * coded on: 01/05/2026 17:22
 * coded by: shubham.kandpal
 */

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define vi vector<int>
#define sv(vctr) sort(vctr.begin(), vctr.end())
#define f(i, x, y) for (int i = x; i <= y; i++)

void solve()
{
    int n;
    cin >> n;

    f(i, 1, n) { cout << i << " " << 3 * n - 2 * i + 1 << " " << 3 * n - 2 * i + 2 << endl; }
}

signed main()
{
    int t = 1;
    cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}