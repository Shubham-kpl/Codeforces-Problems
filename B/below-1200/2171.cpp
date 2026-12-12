/**
 * coded on: 25/07/2026 05:03
 * coded by: shubham.kandpal
 */

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define vi vector<int>
#define vvi vector<vector<int>>
#define sv(vctr) sort(vctr.begin(), vctr.end())
#define f(i, x, y) for (int i = x; i <= y; ++i)
#define fr(i, x, y) for (int i = x; i >= y; --i)

void printArray(int *arr, int n)
{
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void solve()
{
    int n;
    cin >> n;
    vi a(n);
    f(i, 0, n - 1) cin >> a[i];

    if (a[0] == -1 || a[n - 1] == -1)
    {
        cout << 0 << endl;
    }
    else
    {
        cout << (a[n - 1] - a[0] > 0 ? a[n - 1] - a[0] : a[0] - a[n - 1]) << endl;
    }

    f(i, 0, n - 1)
    {
        if ((i == 0 || i == n - 1) && a[i] == -1)
        {
            cout << (a[n - i - 1] == -1 ? 0 : a[n - i - 1]) << " ";
        }
        else
        {
            cout << (a[i] == -1 ? 0 : a[i]) << " ";
        }
    }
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