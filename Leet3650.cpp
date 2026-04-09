#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define endl '\n'
const ll INF = 1e18;

// Problem Statement
/*



*/

// Small Observations
/*



*/

// Thoughts
/*



*/

int minCost(int n, vector<vector<int>> &edges){

    //first make a adjacency list
    vector<vector<pair<int,int>>>graph(n);
    for(auto& edge:edges){
        graph[edge[0]].push_back({edge[1],edge[2]});
        graph[edge[1]].push_back({edge[0],2*edge[2]}); //reverse will make the cost double as given in question
    }
    // create visited array
    vector<int>vis(n,0);
    
    //creat pq of {min wt, u}
    priority_queue<
    pair<int,int>,
    vector<pair<int,int>>,
    greater<pair<int,int>>
    > pq;  

    pq.push({0,0}); 
    while(!pq.empty()){
        auto [wt, u] = pq.top();
        pq.pop();
        //check if we got to last node
        if(u == n-1) return wt;
        //now just check if vis continue
        if(vis[u] == 1) continue;
        vis[u]=1;
        for(auto &[v, nWt] :graph[u]){
            if(vis[v]==1) continue;
            pq.push({wt+nWt,v});
        }
    }
    return -1;  
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;cin>>n;
        vector<vector<int>> edges(n, vector<int>(3));
        for(int i=0;i<n;i++){
            cin>>edges[i][0];
            cin>>edges[i][1];
            cin>>edges[i][2];
        }
        int ans = minCost(n, edges);
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}