#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*
    Given a permutation of length n, you can swap a[i] and a[2*i]
    (1-indexed) any number of times. Determine if the array can be
    sorted in increasing order.
*/

// Small Observations
/*
    i and 2i are connected, so chains are: i, 2i, 4i, 8i, ...
    Each chain forms a group of indices that can freely rearrange
    among themselves (via repeated swaps).
    We just need a[i] to belong to the same chain as index i.
*/

// Thoughts
/*
    Use DSU: union i with 2i for all valid i.
    Then check find(i) == find(a[i]) for every i.
*/

int par[200001];

int find(int x) {
    if (par[x] != x) par[x] = find(par[x]);
    return par[x];
}

void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a != b) par[a] = b;
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) {
            par[i] = i;
        }
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; 2 * i <= n; i++) {
            unite(i, 2 * i);
        }
        bool ok = true;
        for (int i = 1; i <= n; i++) {
            if (find(i) != find(a[i])) {
                ok = false;
                break;
            }
        }
        cout << (ok ? "YES" : "NO") << endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
