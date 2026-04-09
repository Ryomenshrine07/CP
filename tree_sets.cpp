// Problem Statement
// Given tree with N nodes
// Set S is good if exists node x on path between every pair in S
// Count number of good sets mod 998244353

// Small Observations
// - A set is good iff it forms a connected subtree
// - Need to count all connected subsets of the tree
// - For each node, count subsets where it's included

// Thoughts
// - Root at node 1
// - For each node v: count connected subsets containing v
// - Need to consider subsets extending to parent and to children
// - Use rerooting DP or compute for each node independently

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

const int MOD = 998244353;

vector<vector<int>> adj;
vector<int> subtree_dp; // dp[v] = # connected subsets in subtree rooted at v, containing v
int ans;

void dfs(int v, int parent) {
    subtree_dp[v] = 1; // just v itself
    
    for(int child : adj[v]) {
        if(child == parent) continue;
        
        dfs(child, v);
        
        // Can include or not include connected subsets from child's subtree
        subtree_dp[v] = (subtree_dp[v] * (1 + subtree_dp[child])) % MOD;
    }
}

void reroot(int v, int parent, int parent_contribution) {
    // parent_contribution = # of ways to extend upward from v
    
    vector<int> children;
    for(int child : adj[v]) {
        if(child != parent) {
            children.push_back(child);
        }
    }
    
    // Compute contribution from all directions (parent + all children)
    int total = parent_contribution;
    for(int child : children) {
        total = (total * (1 + subtree_dp[child])) % MOD;
    }
    
    ans = (ans + total) % MOD;
    
    // Reroot to each child
    int k = children.size();
    vector<int> prefix(k + 1, 1), suffix(k + 1, 1);
    
    // Prefix product: contribution from parent and children[0..i-1]
    prefix[0] = parent_contribution;
    for(int i = 0; i < k; i++) {
        prefix[i + 1] = (prefix[i] * (1 + subtree_dp[children[i]])) % MOD;
    }
    
    // Suffix product: contribution from children[i+1..k-1]
    for(int i = k - 1; i >= 0; i--) {
        suffix[i] = (suffix[i + 1] * (1 + subtree_dp[children[i]])) % MOD;
    }
    
    // Reroot to each child
    for(int i = 0; i < k; i++) {
        int new_parent_contribution = (prefix[i] * suffix[i + 1]) % MOD;
        reroot(children[i], v, new_parent_contribution);
    }
}

void solve() {
    int t;
    cin >> t;
    
    while(t--) {
        int n;
        cin >> n;
        
        adj.assign(n + 1, vector<int>());
        subtree_dp.assign(n + 1, 0);
        ans = 0;
        
        for(int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        
        // Root at node 1 and compute subtree dp
        dfs(1, -1);
        
        // Reroot and count
        reroot(1, -1, 1);
        
        cout << ans << endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    solve();
    
    return 0;
}
