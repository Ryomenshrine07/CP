#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'

// Problem Statement
/*
We are given n1 nodes, each with coordinates (p, q) and radius r.
We create a directed edge from i → j if:
    r_i < r_j  AND  (r_j - r_i) >= ManhattanDistance(i, j)

We then find the maximum number of such pairings (like a matching),
and output n1 - (maximum matching count).
*/

// Small Observations
/*
- The graph is directed and depends on radii differences.
- A node with smaller radius can reach a node with larger radius if within range.
- Using DFS-based maximum bipartite matching logic.
*/

// Thoughts
/*
1. Build graph where edge i → j means node i can connect to node j.
2. Run a simple DFS-based matching algorithm.
3. Result = n1 - matched_pairs.
*/

struct Node {
    int p, q, r;
};

void solve() {
    int n1;
    if (!(cin >> n1)) return;
    vector<Node> v1(n1);
    for (int i = 0; i < n1; i++)
        cin >> v1[i].p >> v1[i].q >> v1[i].r;

    auto dist = [&](int a, int b) {
        return abs(v1[a].p - v1[b].p) + abs(v1[a].q - v1[b].q);
    };

    vector<vector<int>> g1(n1);
    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < n1; j++) {
            if (v1[i].r < v1[j].r) {
                int d1 = dist(i, j);
                if (v1[j].r - v1[i].r >= d1)
                    g1[i].push_back(j);
            }
        }
    }

    vector<int> m1(n1, -1);
    function<bool(int, vector<char>&)> dfs = [&](int x, vector<char>& vis) {
        for (int y : g1[x]) {
            if (vis[y]) continue;
            vis[y] = 1;
            if (m1[y] == -1 || dfs(m1[y], vis)) {
                m1[y] = x;
                return true;
            }
        }
        return false;
    };

    int ans = 0;
    for (int i = 0; i < n1; i++) {
        vector<char> vis(n1, 0);
        if (dfs(i, vis)) ans++;
    }

    cout << n1 - ans << endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
