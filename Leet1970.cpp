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


bool bfs(int n, int m, vector<vector<int>> &cells, int startR, int startC, vector<vector<int>> &grid) {

    if(grid[startR][startC] == 1) return false;

    vector<vector<bool>> vis(n, vector<bool>(m,false));
    queue<pair<int,int>> q;
    q.push({startR,startC});
    int rowD[4] = {-1, 0, 1, 0};
    int colD[4] = { 0, 1, 0,-1};
    while(!q.empty()) {
        auto [row, col] = q.front();
        q.pop();
        if(row == n - 1) return true;
        if(vis[row][col]) continue; 
        vis[row][col] = true;

        for(int d=0;d<4;d++){
            int nR = row + rowD[d];
            int nC = col + colD[d];
            if(nR >= 0 && nR < n && nC >= 0 && nC < m && !vis[nR][nC] && grid[nR][nC] == 0){
                q.push({nR, nC});
            }
        }
    }
    return false;
    
}

bool canCross(int day, int row, int col, vector<vector<int>> &cells) {
    vector<vector<int>> grid(row, vector<int>(col, 0));
    for(int i=0;i<=day;i++){
        int r = cells[i][0] - 1;
        int c = cells[i][1] - 1;
        grid[r][c] = 1;
    }
    for(int j=0;j<col;j++){
        if(grid[0][j] == 0){
            if(bfs(row, col, cells, 0, j, grid)) return true;
        }
    }
    return false;
}

int lastDayToCross(int row, int col, vector<vector<int>> &cells) {
    
    int left = 0, right = row *  col - 1;
    while(left <= right) {
        int mid = left + (right - left) / 2;
        if(canCross(mid, row, col, cells)){
            left = mid + 1;
        }else{
            right = mid - 1;
        }
    }
    return right + 1;
}



// int lastDayToCross(int row, int col, vector<vector<int>> &cells) {

// }


void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n,row,col;cin>>n>>row>>col;
        vector<vector<int>> cells(n,vector<int>(2));
        for(int i=0;i<n;i++){
            cin>>cells[i][0];
            cin>>cells[i][1];
        }
        int ans = lastDayToCross(row ,col, cells);
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}