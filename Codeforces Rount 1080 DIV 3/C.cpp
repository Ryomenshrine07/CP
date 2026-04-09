#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*
    Given a sequence of dice faces (1-6), make it a valid dice roll
    sequence where adjacent elements are on adjacent sides of a die.
    Opposite sides: (1,6), (2,5), (3,4).
    Find minimum operations (changes) needed.
*/

// Small Observations
/*
    Two sides are adjacent if they're not the same and not opposite.
    For each position, we can use DP: dp[i][face] = min operations
    to make a[0..i] valid with a[i] = face.
*/

// Thoughts
/*
    DP approach: for each position and each possible face value,
    track minimum cost. Transition only to adjacent faces.
*/

bool isAdjacent(int a, int b) {
    if (a == b) return false;
    if ((a == 1 && b == 6) || (a == 6 && b == 1)) return false;
    if ((a == 2 && b == 5) || (a == 5 && b == 2)) return false;
    if ((a == 3 && b == 4) || (a == 4 && b == 3)) return false;
    return true;
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        
        if (n == 1) {
            cout << 0 << endl;
            continue;
        }
        
        const int INF = 1e9;
        vector<vector<int>> dp(n, vector<int>(7, INF));
        
        // Initialize first position
        for (int face = 1; face <= 6; face++) {
            dp[0][face] = (a[0] == face) ? 0 : 1;
        }
        
        // DP transitions
        for (int i = 1; i < n; i++) {
            for (int curr = 1; curr <= 6; curr++) {
                int cost = (a[i] == curr) ? 0 : 1;
                for (int prev = 1; prev <= 6; prev++) {
                    if (isAdjacent(prev, curr)) {
                        dp[i][curr] = min(dp[i][curr], dp[i-1][prev] + cost);
                    }
                }
            }
        }
        
        int ans = INF;
        for (int face = 1; face <= 6; face++) {
            ans = min(ans, dp[n-1][face]);
        }
        
        cout << ans << endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
