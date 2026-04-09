#include <bits/stdc++.h>
using namespace std;

#define int long long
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
    int n;
    long long s, x;
    if (!(std::cin >> n >> s >> x)) return;

    std::vector<int> a(n);
    long long initial_sum = 0;
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
        initial_sum += a[i];
    }

    if (s < initial_sum) {
        std::cout << "NO" << "\n";
        return;
    }

    long long required_increase = s - initial_sum;

    if (required_increase % x == 0) {
        std::cout << "YES" << "\n";
    } else {
        std::cout << "NO" << "\n";
    }
}

int32_t main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    int t;
    if (!(std::cin >> t)) return 0;
    
    while (t--) {
        solve();
    }
    return 0;
}