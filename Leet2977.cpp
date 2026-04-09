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

void floydWardshall(vector<vector<ll>> &dist){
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

long long minimumCost(string source, string target, vector<string>& original, vector<string>& changed, vector<int>& cost) {
    unordered_set<string> st;
    for(auto &str: original) st.insert(str);
    for(auto &str: changed) st.insert(str);

    vector<string> patterns(st.begin(), st.end());
    int n = st.size();

    unordered_map<string, int> id;
    for(int i=0;i<n;i++){
        id[patterns[i]] = i;
    }
    const ll INF = 1e18;
    vector<vector<ll>> dist(n, vector<ll>(n, INF));

    for(int i=0;i<n;i++) dist[i][i] = 0;
    for(int i=0;i<original.size();i++){
        int u = id[original[i]];
        int v = id[changed[i]]; 
        dist[u][v] = min(dist[u][v], (ll) cost[i]);
    }

    floydWardshall(dist);
    unordered_map<int, vector<string>> byLen;
    for(auto &str: patterns){
        byLen[str.size()].push_back(str);
    }
    int m = source.size();
    vector<ll>dp(m + 1, INF);
    dp[0] = 0;
    
    for(int i=0;i<m;i++){
        if(dp[i] == INF) continue;
        if(source[i] == target[i]){
            dp[i+1] = min(dp[i+1], dp[i]);
        }

        for(auto &entry: byLen){
            int len = entry.first;
            if(i + len > m) continue;

            string sSub = source.substr(i, len);
            string tSub = target.substr(i, len);
            if(!(id.count(sSub)) || !(id.count(tSub))) continue;

            int u = id[sSub];
            int v = id[tSub];
            ll c = dist[u][v];
            if(c != INF){
                dp[i+len] = min(dp[i+len], dp[i] + c);
            }
        }
    }
    return (dp[m] == INF ? -1 : dp[m]);
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;
        string source,target;cin>>source>>target;
        vector<string> original(n), changed(n);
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