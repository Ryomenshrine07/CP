#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> f(n + 1);
        for (int i = 1; i <= n; i++) cin >> f[i];
        
        vector<int> a(n + 1);
        
        // Use the fact that f(i+1) - f(i) = sum(j<=i) a[j] - sum(j>i) a[j]
        // Let S[i] = sum(j=1 to i) a[j]
        // Then f(i+1) - f(i) = 2*S[i] - S[n]
        
        vector<int> d(n);
        for (int i = 1; i < n; i++) {
            d[i] = f[i + 1] - f[i];
        }
        
        // d[i] = 2*S[i] - S[n]
        // d[i+1] - d[i] = 2*S[i+1] - 2*S[i] = 2*a[i+1]
        // So: a[i+1] = (d[i+1] - d[i]) / 2 for i = 1 to n-2
        
        for (int i = 2; i < n; i++) {
            a[i] = (d[i] - d[i - 1]) / 2;
        }
        
        // Now we have a[2], ..., a[n-1]
        // From d[1] = 2*a[1] - S[n]:
        // S[n] = 2*a[1] - d[1]
        // Also S[n] = a[1] + a[2] + ... + a[n]
        // So: a[1] + a[2] + ... + a[n] = 2*a[1] - d[1]
        // a[2] + ... + a[n] = a[1] - d[1]
        // a[n] = a[1] - d[1] - (a[2] + ... + a[n-1])
        
        int sum_mid = 0;
        for (int i = 2; i < n; i++) sum_mid += a[i];
        
        // From d[n-1] = 2*S[n-1] - S[n]:
        // d[n-1] = 2*(a[1] + ... + a[n-1]) - (a[1] + ... + a[n])
        // d[n-1] = a[1] + ... + a[n-1] - a[n]
        // a[n] = (a[1] + ... + a[n-1]) - d[n-1]
        // a[n] = a[1] + sum_mid - d[n-1]
        
        // Combining:
        // a[1] - d[1] - sum_mid = a[1] + sum_mid - d[n-1]
        // -d[1] - sum_mid = sum_mid - d[n-1]
        // d[n-1] - d[1] = 2*sum_mid
        // This is just a consistency check, doesn't give us a[1]
        
        // Use f(1) directly:
        // f(1) = sum(i=2 to n) a[i] * (i-1)
        // f(1) = a[2] + 2*a[3] + ... + (n-1)*a[n]
        // We know a[2], ..., a[n-1], so:
        // f(1) = (a[2] + 2*a[3] + ... + (n-2)*a[n-1]) + (n-1)*a[n]
        
        int known = 0;
        for (int i = 2; i < n; i++) {
            known += (i - 1) * a[i];
        }
        // f(1) = known + (n-1)*a[n]
        // a[n] = (f(1) - known) / (n-1)
        a[n] = (f[1] - known) / (n - 1);
        
        // Now get a[1]:
        a[1] = a[n] + d[1] + sum_mid;
        
        for (int i = 1; i <= n; i++) {
            cout << a[i];
            if (i < n) cout << " ";
        }
        cout << endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
