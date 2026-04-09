#include <vector>
#include <bitset>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minXorPath(vector<vector<int>>& grid) {
        int m=grid.size();
        int n=grid[0].size();
        vector<vector<bitset<1024>>> dp(m, vector<bitset<1024>>(n));
        for(int i=0;i<m;++i){
            for(int j=0;j<n;++j){
                int val=grid[i][j];
                if(i==0&&j==0){
                    dp[i][j].set(val);
                }else{
                    bitset<1024> prev;
                    if(i>0) prev|=dp[i-1][j];
                    if(j>0) prev|=dp[i][j-1];
                    for(int x=0;x<1024;++x){
                        if(prev.test(x)){
                            dp[i][j].set(x^val);
                        }
                    }
                }
            }
        }
        bitset<1024>& result=dp[m-1][n-1];
        for(int k=0;k<1024;++k){
            if(result.test(k))return k;
        }
        return -1; 
    }
};