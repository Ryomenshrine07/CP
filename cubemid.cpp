#include <bits/stdc++.h>
using namespace std;

int size = 0;
int endL=0,endR=0,endC=0;

int dfs(vector<vector<vector<char>>> &grid,int i, int j,int k,int move,
        vector<vector<vector<bool>>>&vis){
    if(i < 0 || i >= ::size || j < 0 || j >= ::size || k < 0 || k >= ::size 
       || grid[i][j][k] == 'E' || vis[i][j][k]){
        return INT_MAX;
    }
    vis[i][j][k] = true;
    if(i == endL && j == endR && k == endC){
        vis[i][j][k] = false;   
        return move;
    }
    int d=INT_MAX,r=INT_MAX,l=INT_MAX,f=INT_MAX,b=INT_MAX;
    if(grid[i][j][k] == 'D'){
        d = min({
		    dfs(grid, i-1, j,   k, move+1, vis),  
		    dfs(grid, i+1, j,   k, move+1, vis),  
		    dfs(grid, i,   j-1, k, move+1, vis),  
		    dfs(grid, i,   j+1, k, move+1, vis)  
		});

    }
    else if(grid[i][j][k] == 'R'){
        r = dfs(grid, i - 1, j + 1, k, move + 1, vis);
    }
    else if(grid[i][j][k] == 'L'){
        l = dfs(grid, i - 1, j - 1, k, move + 1, vis);
    }
    else if(grid[i][j][k] == 'F'){ 
        f = dfs(grid, i, j, k + 1, move + 1, vis);
    }
    else if(grid[i][j][k] == 'B'){
        b = dfs(grid, i , j, k - 1, move + 1, vis);
    }
    vis[i][j][k] = false;
    return min({d, r, l, f, b});
}

int main() {
	int t;cin>>t;
	while(t--){
		int n;cin>>n;
		::size = n;
		vector<vector<vector<char>>>grid(n,vector<vector<char>>(n,vector<char>(n)));
		vector<vector<vector<bool>>>vis(n,vector<vector<bool>>(n,vector<bool>(n,false)));
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++){
				for(int k=0;k<n;k++){
					cin>>grid[i][j][k];
				}
			}
		}
		int sLayer,sRow,sCol;cin>>sLayer>>sRow>>sCol;
		int eLayer,eRow,eCol;cin>>eLayer>>eRow>>eCol;
		endL = eLayer;endR = eRow;endC = eCol;

		int ans = dfs(grid, sRow,sCol,sLayer,0,vis);
		cout<<ans<<endl;
	}
}