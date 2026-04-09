// Problem Statement
// Array B of size 2M is good if B[2i-1] = B[2i] for all i (consecutive pairs equal)
// Find longest good subsequence of array A (maintaining order)

// Small Observations
// - In a good subsequence, pairs must be consecutive: [a,a,b,b,c,c]
// - At any point, we can have at most ONE unpaired element (the last one)
// - When we see element x:
//   - If x matches unpaired: pair it (add both to result)
//   - Otherwise: can replace unpaired with x, or skip x

// Thoughts
// - DP: dp[i][unpaired_val] = max length using first i elements, with unpaired_val waiting
// - Use -1 to indicate no unpaired element
// - Transitions: skip, take as new unpaired, or pair with existing unpaired

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

void solve() {
    int t;
    cin >> t;
    
    while(t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }
        vector<int> last_best(n + 1, -1e9);
        int max_len = 0;

        for (int x : a) {
            int current_pair_len = last_best[x] + 2;
            last_best[x] = max(last_best[x], max_len);
            max_len = max(max_len, current_pair_len);
        }
        cout << max(0, max_len) << "\n";
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    solve();
    
    return 0;
}
