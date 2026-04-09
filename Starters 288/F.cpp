#include <iostream>
#include <vector>

using namespace std;


long long mod = 998244353;

void solve() {
    int n, k;
    if (!(cin >> n >> k)) return;

    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<long long> c(k + 1, 0);

    for (int i = 0; i < n; i++) {
        long long val = a[i];
        vector<long long> next_c(k + 1, 0);

        for (int j = 0; j <= k; j++) {
            next_c[j] = (next_c[j] + c[j] * val) % mod;
            if (j > 0) {
                next_c[j] = (next_c[j] + c[j - 1] * j) % mod;
            }
            if (j < k) {
                long long mult = (val - j - 1) % mod;
                if (mult < 0) mult += mod;
                next_c[j] = (next_c[j] + c[j + 1] * mult) % mod;
            }
        }

        c = next_c;
        long long ans = 0;
        for (int j = 0; j <= k; j++) {
            ans = (ans + c[j]) % mod;
        }
        cout << ans << "\n";
    }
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