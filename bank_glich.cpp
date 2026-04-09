// Problem Statement
// Chef has A units of currency 1 and B units of currency 2
// He can trade X units of currency 1 for Y units of currency 2 (X < Y)
// Find maximum total money (sum of both currencies) after optimal trades

// Small Observations
// - Each trade: lose X currency1, gain Y currency2
// - Net change in total: +Y -X = (Y-X) > 0
// - Should make as many trades as possible
// - Number of trades = A / X (integer division)

// Thoughts
// After k trades:
// - Currency 1: A - k*X
// - Currency 2: B + k*Y
// - Total: (A - k*X) + (B + k*Y) = A + B + k*(Y-X)
// Maximize k where k*X <= A, so k = A/X

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

void solve() {
    int t;
    cin >> t;
    
    while(t--) {
        int A, B, X, Y;
        cin >> A >> B >> X >> Y;
        int trades = A / X;
        int currency1 = A - trades * X;
        int currency2 = B + trades * Y;
        
        int total = currency1 + currency2;
        
        cout << total << endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    solve();
    
    return 0;
}
