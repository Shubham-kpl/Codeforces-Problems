/**
 * coded on: 05/09/2026 20:34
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

    int e0 = 0, e2 = 0, odd = 0;

    f(i, 0, n - 1)
    {
        if (a[i] % 2 != 0)
            odd++;
        else if ((a[i] / 2) % 2 == 0)
            e0++;
        else
            e2++;
    }

    cout << max(max(e0, e2), odd) << endl;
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