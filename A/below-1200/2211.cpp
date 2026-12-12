/**
 * coded on: 01/05/2026 22:27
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
    if (n == 1)
    {
        cout << 1 << endl;
        return;
    }
    f(i, 0, n - 1) cout << 2 << " ";
    cout << endl;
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