/**
 * coded on: 12/12/2026 21:14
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
    f(i, 0, n - 1) { a[i] = i + 1; }

    // squared prefix sum
    vi sqpsum(n + 1);
    f(i, 1, n)
    {
        sqpsum[i] = (a[i - 1] * a[i - 1]) + sqpsum[i - 1];
    }

    int ans = sqpsum[n - 1] - a[n - 1] * a[n - 1];
    fr(i, n - 1, 1)
    {
        // I will go like 1, 2, 3.... till i, then from i+1 onwards, I will go like n, n-1, ..... , n-i

        // This is the squared prefix sum till i
        int sum = sqpsum[i - 1];
        int mx = 0;
        // Now, calculating the sum of later products ((i+1)*(n-1) + (i+2)*(n-2) + .....)
        for (int j = i, k = n; j <= n, k >= i; j++, k--)
        {
            sum += (j * k);
            mx = max(j * k, mx);
        }

        sum -= mx;
        ans = max(sum, ans);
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