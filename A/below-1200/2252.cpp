/**
 * coded on: 22/08/2026 16:05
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
    map<int, int> fq;
    int mx = 0;
    int sum = 0, val = a[0];
    f(i, 0, n - 1)
    {
        cin >> a[i], fq[a[i]]++, sum += a[i];
        if (fq[a[i]] > mx)
        {
            mx = fq[a[i]];
            val = a[i];
        }
    }
    int rem = n - mx;

    if (rem + 2 < mx)
        cout << sum - mx * val + (rem + 2) * val << endl;
    else
        cout << sum << endl;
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