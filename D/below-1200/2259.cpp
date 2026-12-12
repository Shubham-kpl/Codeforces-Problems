/**
 * coded on: 05/09/2026 21:40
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
    int cnt = 0; // 0 count
    f(i, 0, n - 1)
    {
        cin >> a[i];
        if (a[i] == 0)
            cnt++;
    }

    if (cnt == 1)
    {
        cout << "NO" << endl;
        return;
    }

    string s = "";
    int flg = 0;
    f(i, 0, n - 1)
    {
        if (a[i] == 0 && flg == 0)
            s += "a", flg = 1;
        else if (a[i] == 0 && flg == 1)
            s += "b";
        else
            s += "c";
    }

    cout << "YES" << endl;
    cout << s << endl;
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