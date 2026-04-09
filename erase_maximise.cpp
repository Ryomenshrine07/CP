// Problem Statement
// N dice with faces {1,2,3,4,5,6}
// Choose N faces summing to S, replace with 0
// Then choose one face from each die to maximize score

// Small Observations
// - If we erase x from a die, max remaining is 6 if x!=6, else 5
// - Score = 6*(dice without 6 erased) + 5*(dice with 6 erased)
// - Score = 6*n - (number of 6's erased)
// - To maximize: minimize number of 6's erased

// Thoughts
// - Max sum without erasing any 6: 5*N (use values 1-5)
// - If S <= 5*N: can avoid all 6's → score = 6*N
// - If S > 5*N: must erase (S-5*N) sixes → score = 6*N - (S-5*N) = 11*N - S

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

void solve() {
    int t;
    cin >> t;
    
    while(t--) {
        int n, s;
        cin >> n >> s;
        
        int score;
        if(s <= 5 * n) {
            // Can avoid erasing any 6's
            score = 6 * n;
        } else {
            // Must erase (s - 5*n) sixes
            score = 11 * n - s;
        }
        
        cout << score << endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    solve();
    
    return 0;
}
