#include <bits/stdc++.h>
using namespace std;

#define int long long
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



// int dfs(vector<vector<int>>&grid,int row, int col,int sum ,int k){
//     if(row < 0 || row >= grid.size() || col < 0 || col >= grid[0].size()){
//         return 0;
//     }
//     if(row == grid.size() - 1 && col == grid[0].size() - 1){
//         return sum % k == 0 ? 1 : 0;
//     }
//     int right = 0, down = 0;
//     down += dfs(grid,row + 1, col, (sum + grid[row][col]) % MOD, k);
//     right += dfs(grid,row , col + 1, (sum + grid[row][col]) % MOD, k);
//     return down + right; 
// }


int numberOfPaths(vector<vector<int>>& grid, int k) {
    const int MOD = 1e9 + 7, m = grid.size(), n = grid[0].size();
    vector<vector<vector<int>>> dp(m ,vector<vector<int>>(n, vector<int>(k, 0)));
    dp[0][0][grid[0][0] % k] = 1;

    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            int val = grid[i][j];

            if(i == 0 && j == 0) continue;
            if(i > 0) {
                for(int mod=0;mod<k;mod++){
                    int nMod = (mod + val) % k;
                    dp[i][j][nMod] = (dp[i][j][nMod] + dp[i-1][j][mod]) % MOD;
                }
            }
            if(j > 0) {
                for(int mod=0;mod<k;mod++){
                    int nMod = (val + mod) % k;
                    dp[i][j][nMod] = (dp[i][j][nMod] + dp[i][j-1][mod]) % MOD; 
                }
            }
        }
    }
    return dp[m-1][n-1][0];
}   

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int m,n,k;cin>>m>>n>>k;
        vector<vector<int>> grid(m,vector<int>(n));
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                cin>>grid[i][j];
            }
        }
        int ans = numberOfPaths(grid, k);
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}