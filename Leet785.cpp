#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'

// Problem Statement
/*

    We are given a graph and we need to check that every adjacent node belongs to different set

*/

// Small Observations
/*

    1. Vertices are 0 to n - 1 where n is the size of graph
    2. All vertices are unique
    3. There is no self edge

*/

// Thoughts
/*
    => We can use bfs for traversing every edge
    => let's make two sets one which is represented by 0 and another by -1
    => We are going to label all the nodes of the graph and check at that point,
        is the node already in the same set if yes then we will return false

    => If whole traversal is completed without any contridiction then we can return true

*/


vector<vector<int>> buildGraph(vector<vector<int>> & graph){
    vector<vector<int>> adj(graph.size());
    for(int i=0;i<graph.size();i++){
        for(int j=0;j<graph[i].size();j++){
            adj[i].push_back(graph[i][j]);
            adj[graph[i][j]].push_back(i);
        }
    }
    return adj;
}

bool bfs(vector<vector<int>> & graph){
    vector<vector<int>> adj = buildGraph(graph);
    vector<int> set(graph.size(), 1); // all are empty
    queue<pair<int,int>> q;

    vector<bool> vis(graph.size(), false);
    for(int i=0;i<graph.size();i++){
        if(vis[i]) continue;
        q.push({i, 0});

        while(!q.empty()){
            auto [u, prev] = q.front();
            q.pop();
            if(vis[u]) continue;

            vis[u] = true;
            for(auto &v : adj[u]){
                if(set[v] != 1 && set[v] == prev) return false;
                if(prev == 0){
                    set[v] = -1;
                    q.push({v, -1});
                }else{
                    set[v] = 0;
                    q.push({v, 0});
                }

            }
        }    
    }
    
    return true;
}

void solve() {
    vector<vector<int>> graph = {
        {1,3},
        {0,2},
        {1,3},
        {0,2}
    };
    bool ans = bfs(graph);
    cout<<ans<<endl;
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}