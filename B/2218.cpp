/**
 * Coded on: 01/05/2026
 * Coded by: Shubham Kandpal
 */

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int t;
    cin >> t;

    while (t--)
    {

        vector<int> a(7);
        int mx = -68;
        int idx = 0;
        for (int i = 0; i < 7; i++)
        {
            cin >> a[i];
            if (a[i] > mx)
            {
                idx = i;
                mx = max(mx, a[i]);
            }
        }

        int ans = mx;
        for (int i = 0; i < 7; i++)
        {
            if (i == idx)
                continue;
            ans += (-a[i]);
        }

        cout << ans << endl;
    }
}