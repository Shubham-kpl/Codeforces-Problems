/**
 * coded on: 26/12/2026 20:14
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
    string s;
    cin >> n >> s;

    int ans = n;
    for (int i = 0; i < n; i++)
    {
        if (s[i] == 'R')
        {
            ans--;
            if (i < n - 1 && s[i + 1] == 'R')
                i++;
        }
    }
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