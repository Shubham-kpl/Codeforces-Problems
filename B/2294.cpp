/**
 * coded on: 07/12/2026 22:39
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
    int x, k;
    cin >> x >> k;

    if ((x >= ((k / 2) + (k % 2)) + (2 * (k / 2))) && (x <= (((k / 2) + (k % 2)) * 3) + (2 * (k / 2))))
    {
        cout << "YES" << endl;
    }
    else
        cout << "NO" << endl;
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