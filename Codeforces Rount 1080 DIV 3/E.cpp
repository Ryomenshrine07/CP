#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

const int MOD = 1e9 + 7;

vector<int> lc, rc, par;
int n;

// For each starting vertex, simulate the IFS
int simulate(int start) {
    map<int, int> state; // state[v] = 0 (nothing), 1 (L), 2 (R)
    int curr = start;
    int steps = 0;
    
    // Use a set to detect cycles (shouldn't happen if algorithm is correct)
    map<pair<int, map<int, int>>, int> visited;
    
    while (curr != 0) {
        // Create state signature
        auto sig = make_pair(curr, state);
        if (visited.count(sig)) {
            // Cycle detected - this shouldn't happen
            // But if it does, we need a different approach
            break;
        }
        visited[sig] = steps;
        
        if (lc[curr] == 0) {
            // Leaf
            curr = par[curr];
            steps++;
        } else {
            // Internal node
            if (state[curr] == 0) {
                state[curr] = 1;
                curr = lc[curr];
                steps++;
            } else if (state[curr] == 1) {
                state[curr] = 2;
                curr = rc[curr];
                steps++;
            } else {
                state[curr] = 0;
                curr = par[curr];
                steps++;
            }
        }
        
        if (steps > 10000000) break; // Safety
    }
    
    return steps % MOD;
}

void solve_case() {
    int t;
    cin >> t;
    while (t--) {
        cin >> n;
        
        lc.assign(n + 1, 0);
        rc.assign(n + 1, 0);
        par.assign(n + 1, 0);
        
        par[1] = 0;
        for (int i = 1; i <= n; i++) {
            cin >> lc[i] >> rc[i];
            if (lc[i]) par[lc[i]] = i;
            if (rc[i]) par[rc[i]] = i;
        }
        
        for (int i = 1; i <= n; i++) {
            cout << simulate(i);
            if (i < n) cout << " ";
        }
        cout << endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve_case();
    return 0;
}
