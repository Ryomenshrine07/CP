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

int largestMagicSquare(vector<vector<int>>& grid) {
    int m = grid.size(), n = grid[0].size();

    int ans = 1;
    vector<vector<int>> row(m, vector<int>(n + 1));
    vector<vector<int>> col(m + 1, vector<int>(n));
    vector<vector<int>> diag1(m + 1, vector<int>(n + 1));
    vector<vector<int>> diag2(m + 1, vector<int>(n + 1));

    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            row[i][j+1] = row[i][j] + grid[i][j];
            col[i+1][j] = col[i][j] + grid[i][j];
            diag1[i+1][j+1] = diag1[i][j] + grid[i][j];
            diag2[i+1][j] = diag2[i][j+1] + grid[i][j]; 
        }
    }

    for(int k=2;k<=min(m, n);k++){
        for(int i=0;i+k<=m;i++){
            for(int j=0;j+k<=n;j++){
                int target = row[i][j+k] - row[i][j];
                bool ok = true;

                for(int r=i;r<i+k&&ok;r++){
                    if(row[r][j+k] - row[r][j] != target){
                        ok = false; break;
                    }
                }

                for(int c=j;c<j+k&&ok;c++){
                    if(col[i+k][c] - col[i][c] != target){
                        ok = false; break;
                    }
                }
                int d1 = diag1[i+k][j+k] - diag1[i][j];
                int d2 = diag2[i+k][j] - diag2[i][j+k];
                if(ok && d1 == target && d2 == target) ans = k;
            }
        }
    }

    return ans;
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int m,n;cin>>m>>n;
        vector<vector<int>> grid(m, vector<int>(n));
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                cin>>grid[i][j];
            }
        }
        int ans = largestMagicSquare(grid);
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}