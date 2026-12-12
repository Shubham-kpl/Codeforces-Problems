/**
 * coded on: 08/05/2026 23:33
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
    vi a(n);
    f(i, 0, n - 1) cin >> a[i];

    int mx = INT_MIN;
    f(i, 0, n - 2)
    {
        f(j, i + 1, n - 1)
        {
            mx = max(mx, a[i] ^ a[j]);
        }
    }
    cout << mx << endl;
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