#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define endl '\n'

// Problem Statement
/*



*/

// Small Observations
/*



*/

// Thoughts
/*



*/

void solve() {
    ll n;
    cin >> n;

    vector<ll> p(n);
    for (ll i = 0; i < n; ++i) {
        cin >> p[i];
    }

    ll l = -1;
    for (ll i = 0; i < n; ++i) {
        if (p[i] != n - i) {
            l = i;
            break;
        }
    }

    if (l == -1) {
        for (ll i = 0; i < n; ++i) {
            cout << p[i] << (i + 1 == n ? '\n' : ' ');
        }
        return;
    }

    ll target_value = n - l;
    ll r = -1;
    for (ll i = l; i < n; ++i) {
        if (p[i] == target_value) {
            r = i;
            break;
        }
    }

    reverse(p.begin() + l, p.begin() + r + 1);

    for (ll i = 0; i < n; ++i) {
        cout << p[i] << (i + 1 == n ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}