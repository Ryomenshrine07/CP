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
    int n, q;
    if (!(cin >> n >> q)) return;

    vector<ll> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    vector<ll> b(n);
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
    }
    vector<long long> c(n);
    for (int i = 0; i < n; ++i) {
        c[i] = max(a[i], b[i]);
    }

    vector<long long> s(n);
    s[n - 1] = c[n - 1];
    for (int i = n - 2; i >= 0; --i) {
        s[i] = max(c[i], s[i + 1]);
    }
    vector<long long> p(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        p[i + 1] = p[i] + s[i];
    }
    vector<long long> results;
    for (int k = 0; k < q; ++k) {
        int l, r;
        cin >> l >> r;
        long long max_sum = p[r] - p[l - 1];
        results.push_back(max_sum);
    }

    for (size_t i = 0; i < results.size(); ++i) {
        cout << results[i] << (i == results.size() - 1 ? "" : " ");
    }
    cout << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (!(cin >> t)) return 0;
    
    while (t--) {
        solve();
    }
    
    return 0;
}