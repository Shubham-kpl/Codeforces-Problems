/**
 * coded on: 05/09/2026 20:53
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
    f(i, 0, n - 1) { cin >> a[i]; }
    int s = 0, e = n - 1;
    f(i, 0, n - 1)
    {
        if (a[i] == -1 || a[i] == 1)
        {
            s = i, a[i] = 1;
            break;
        }
    }
    fr(i, n - 1, 0)
    {
        if (a[i] == -1 || a[i] == 1)
        {
            e = i, a[i] = 1;
            break;
        }
    }

    int ans = 0, cnt = 0;

    for (int i = s + 1; i <= e; i++)
    {
        if (a[i] == -1)
            a[i] = 0;
    }

    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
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