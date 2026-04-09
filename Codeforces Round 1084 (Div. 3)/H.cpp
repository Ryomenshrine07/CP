#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

// Function to check if a number satisfies the special condition
bool is_special(ll y) {
    if (y <= 0) return false;
    int v2 = 0;
    ll t = y;
    while (t > 0 && (t % 2 == 0)) { v2++; t /= 2; }
    int v3 = 0;
    t = y;
    while (t > 0 && (t % 3 == 0)) { v3++; t /= 3; }
    int v7 = 0;
    t = y;
    while (t > 0 && (t % 7 == 0)) { v7++; t /= 7; }
    return min(v2, v3) > v7;
}

void solve() {
    int n;
    if (!(cin >> n)) return;
    vector<ll> a(n);
    bool possible = true;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        if (i > 0 && (a[i] % 6 != a[0] % 6)) possible = false;
    }

    if (!possible) {
        cout << -1 << "\n";
        return;
    }

    // Group indices by residue mod 7 to quickly find multiples of 7
    vector<int> adj[7];
    for (int i = 0; i < n; ++i) {
        adj[a[i] % 7].push_back(i);
    }

    ll x = (6 - (a[0] % 6)) % 6;
    while (true) {
        // Only elements where (a[i] + x) % 7 == 0 can potentially be non-special
        int r = (7 - (x % 7)) % 7;
        int bad_idx = -1;
        for (int i : adj[r]) {
            if (!is_special(a[i] + x)) {
                bad_idx = i;
                break;
            }
        }
        
        // If no bad element is found in the critical residue class, all are special
        if (bad_idx == -1) {
            cout << x << "\n";
            return;
        }
        
        // Increment x to the next multiple of 6
        x += 6;
    }
}

int main() {
    // Optimize I/O
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        solve();
    }
    return 0;
}