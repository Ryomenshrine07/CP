// Problem Statement
// Chef needs to buy K tickets from N seats
// Seat i costs A[i] rupees
// S[i] = '1' means seat already bought, '0' means available
// Find minimum cost to buy K available seats, or -1 if impossible

// Small Observations
// - Only consider seats where S[i] = '0'
// - Need at least K available seats
// - To minimize cost, pick K cheapest available seats

// Thoughts
// 1. Collect all available seat costs
// 2. Check if we have enough seats
// 3. Sort and take K cheapest

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

void solve() {
    int t;
    cin >> t;
    
    while(t--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        for(int i = 0; i < n; i++) {
            cin >> a[i];
        }
        string s;
        cin >> s;
        vector<int> available;
        for(int i = 0; i < n; i++) {
            if(s[i] == '0') {
                available.push_back(a[i]);
            }
        }
        if(available.size() < k) {
            cout << -1 << endl;
            continue;
        }
        sort(available.begin(), available.end());
        int cost = 0;
        for(int i = 0; i < k; i++) {
            cost += available[i];
        }
        cout << cost << endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    solve();
    
    return 0;
}
