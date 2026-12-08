/**
 * coded on: 07/12/2026 22:23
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
    string s;
    cin >> s;
    int ans = 1;
    f(i, 0, n - 2)
    {
        if (s[i] == s[i + 1])
        {
            ans += 1;
        }
        else
            break;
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