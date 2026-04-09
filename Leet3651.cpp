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

// bool valid(vector<vector<int>>&grid, int i, int j,int k, vector<vector<vector<bool>>>& vis){
//     return i >= 0 && i < grid.size() && j >= 0 && j < grid[0].size() && !vis[i][j][k];
// }

// int dfs(vector<vector<int>>&grid, vector<vector<vector<bool>>>&vis, int i, int j, int k){
//     if(i < 0 || i >= grid.size() || j < 0 || j >= grid[0].size() || vis[i][j][k]){
//         return  INT_MAX;
//     }
//     if(i == grid.size() - 1 && j == grid[0].size() - 1){
//         return 0;
//     }
//     vis[i][j][k] = true;
//     int ans = INT_MAX;
//     // down 
//     if(valid(grid, i + 1, j, k, vis)){
//         int next = dfs(grid, vis, i + 1, j, k);
//         ans = min(ans, grid[i+1][j] + next);
//     }
//     //right
//     if(valid(grid, i, j + 1, k, vis)){
//         int next = dfs(grid, vis, i, j + 1, k);
//         ans = min(ans, grid[i][j+1] + next);
//     }
//     //teleport
//     if(k > 0){
//         for(int a=0;a<grid.size();a++){
//             for(int b=0;b<grid[0].size();b++){
//                 if(!vis[a][b][k-1] && grid[a][b] <= grid[i][j]){
//                     ans = min(ans, dfs(grid, vis, a, b, k - 1));
//                 }
//             }
//         }
//     }
//     vis[i][j][k] = false;
//     return ans;
// }




bool valid(vector<vector<int>>&grid, int i, int j,int k){
    return i >= 0 && i < grid.size() && j >= 0 && j < grid[0].size();
}

int dfs(vector<vector<int>>&grid, vector<vector<vector<int>>>&dp, int i, int j, int k){
    if(i < 0 || i >= grid.size() || j < 0 || j >= grid[0].size()){
        return  INT_MAX;
    }
    if(i == grid.size() - 1 && j == grid[0].size() - 1){
        return 0;
    }
    if(dp[i][j][k] != -1) return dp[i][j][k];
    int ans = INT_MAX;
    // down 
    if(valid(grid, i + 1, j, k)){
        int next = dfs(grid, dp, i + 1, j, k);
        if(next != INT_MAX){
            ans = min(ans, grid[i+1][j] + next);
        }
    }
    //right
    if(valid(grid, i, j + 1, k)){
        int next = dfs(grid, dp, i, j + 1, k);
        if(next != INT_MAX){
            ans = min(ans, grid[i][j+1] + next);
        }
        
    }
    //teleport
    if(k > 0){
        for(int a=0;a<grid.size();a++){
            for(int b=0;b<grid[0].size();b++){
                if(grid[a][b] <= grid[i][j]){
                    ans = min(ans, dfs(grid, dp, a, b, k - 1));
                }
            }
        }
    }
    return dp[i][j][k] = ans;
}

int minCost(vector<vector<int>>& grid, int k){
    int m = grid.size(), n = grid[0].size();
    const int INF = 1e9;
    vector<vector<vector<int>>> dist(
        m, vector<vector<int>>(n, vector<int>(k + 1, INF))
    );
    vector<array<int,3>> cells;
    for(int i=0;i<m;i++){
        for(int j=0; j<n;j++){
            cells.push_back({grid[i][j], i, j});
        }
    }
    
    sort(cells.begin(), cells.end());

    priority_queue<array<int,4>, vector<array<int,4>>, greater<>> pq;
    dist[0][0][0] = 0;
    pq.push({0, 0, 0, 0});

    vector<int> teleportPtr(k + 1, 0);

    while(!pq.empty()){
        auto [cost, i, j, used] = pq.top();
        pq.pop();

        if(cost != dist[i][j][used]) continue;

        if(i == m - 1 && j == n - 1) return cost;

        if(i + 1 < m){
            int nc = cost + grid[i + 1][j];
            if(nc < dist[i + 1][j][used]){
                dist[i + 1][j][used] = nc;
                pq.push({nc, i + 1, j, used});
            }
        }
        if(j + 1 < n){
            int nc = cost + grid[i][j + 1];
            if(nc < dist[i][j + 1][used]){
                dist[i][j + 1][used] = nc;
                pq.push({nc, i, j + 1, used});
            }
        }
        if(used < k){
            int &ptr = teleportPtr[used];
            while(ptr < (int)cells.size() && cells[ptr][0] <= grid[i][j]){
                int x = cells[ptr][1];
                int y = cells[ptr][2];
                if(cost < dist[x][y][used + 1]){
                    dist[x][y][used + 1] = cost;
                    pq.push({cost, x, y, used + 1});
                }
                ptr++;
            }
        }
    }
    return -1;
}


// int minCost(vector<vector<int>>& grid, int k){
//     vector<vector<vector<int>>> dp(grid.size(), vector<vector<int>>(grid[0].size(), vector<int>(k+1, -1)));
//     return dfs(grid, dp, 0, 0, k);
// }

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int m,n,k;cin>>m>>n>>k;
        vector<vector<int>> grid(m, vector<int>(n));
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++) cin>>grid[i][j];
        }
        int ans = minCost(grid, k);
        cout<<ans<<endl;
    }   
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}