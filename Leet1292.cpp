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


int maxSideLength(vector<vector<int>> &mat, int thres){

    int m = mat.size(), n = mat[0].size();
    vector<vector<int>> row(m, vector<int>(n + 1));
    vector<vector<int>> col(m + 1, vector<int>(n));
    vector<vector<int>> diag1(m + 1, vector<int>(n + 1));
    vector<vector<int>> diag2(m + 1, vector<int>(n + 1));

    int ans = 0;
    for(int i=0;i<m;i++){
        for(int j=0;j<n;j++){
            row[i][j+1] = row[i][j] + mat[i][j];
            col[i+1][j] = col[i][j] + mat[i][j];
            diag1[i+1][j+1] = diag1[i][j] + mat[i][j];
            diag2[i+1][j] = diag2[i][j+1] + mat[i][j];
        }
    }
    for(int k=1;k<=min(n, m);k++){
        for(int i=0;i+k<=m;i++){
            for(int j=0;j+k<=n;j++){

                int rSum = row[i][j+k] - row[i][j];
                int cSum = col[i+k][j] - col[i][j];

                int d1 = diag1[i+k][j+k] - diag1[i][j];
                int d2 = diag2[i+k][j] - diag2[i][j+k];
                
                if(rSum + cSum + d1 + d2 <= thres) ans = max(ans, k);

            }
        }
    }
    return ans + 1;
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int m,n,thres;cin>>m>>n>>thres;
        vector<vector<int>> mat(m,vector<int>(n));
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                cin>>mat[i][j];
            }
        }
        int ans = maxSideLength(mat, thres);
        cout<<ans<<endl;
    }
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}