#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*
    Given n positive integers, determine if we can select any subset
    whose product equals 67.
*/

// Small Observations
/*
    67 is prime, so the only way to form it as a product of positive
    integers is: one element equal to 67, times any number of 1s.
    Since all a_i >= 1, we just need 67 to appear in the array.
*/

// Thoughts
/*
    Simply check if 67 exists among the elements.
*/

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (a[i] == 67) found = true;
        }
        cout << (found ? "YES" : "NO") << endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
