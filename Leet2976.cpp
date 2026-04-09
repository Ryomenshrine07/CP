#include <bits/stdc++.h>
using namespace std;

using ll = long long;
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

void floyedWarshall(vector<vector<ll>> &dist){
    int n = dist.size();
    const ll INF = 1e18;
    for(int k=0;k<n;k++){
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(dist[i][k] != INF && dist[k][j] != INF){
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
}

ll  minimumCost(string source, string target, vector<char>&original, vector<char>&changed, vector<int>& cost){
    
    const ll INF = 1e18;
    vector<vector<ll>> dist(26, vector<ll>(26, INF));
    
    for(int i=0;i<26;i++){
        dist[i][i] = 0;
    }

    for(int i=0;i<original.size();i++){
        int u = original[i] - 'a';
        int v = changed[i] - 'a';
        dist[u][v] = min(dist[u][v], (ll)cost[i]);
    }

    floyedWarshall(dist);

    ll ans = 0;
    for(int i=0;i<source.size();i++){
        int u = source[i] - 'a';
        int v = target[i] - 'a';
        if(dist[u][v] == INF) return -1;
        ans += dist[u][v];
    }
    return ans;
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;
        string source,target;cin>>source>>target;
        vector<char> original(n), changed(n);
        vector<int> cost(n);
        for(int i=0;i<n;i++) cin>>original[i];
        for(int i=0;i<n;i++) cin>>changed[i];
        for(int i=0;i<n;i++) cin>>cost[i];
        int ans = minimumCost(source, target, original, changed, cost);
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}