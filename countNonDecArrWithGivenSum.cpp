#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

class Solution {
public:
    int countValidArrays(vector<int>& digitSum) {
        int n = digitSum.size();
        int maxV = 5000;
        long long MOD=1e9+7;
        vector<int> sum(maxV+1,0);
        for(int i=0;i<=maxV;++i){
            int t=i,s=0;
            while(t>0){
                s+=t%10;
                t/=10;
            }
            sum[i] = s;
        }
        vector<long long> dp(maxV + 1, 0);
        for(int v=0;v<=maxV;++v){
            if(sum[v]==digitSum[0]){
                dp[v] = 1;
            }
        }
        for(int i=1;i<n;++i){
            vector<long long> nDp(maxV+1,0);
            vector<long long> pre(maxV+1,0);
            pre[0]=dp[0];
            for(int v=1;v<=maxV;++v){
                pre[v]=(pre[v-1]+dp[v])%MOD;
            }
            bool valid = false;
            for(int v=0;v<=maxV;++v){
                if(sum[v]==digitSum[i]){
                    nDp[v]=pre[v];
                    if(nDp[v]>0)valid=true;
                }
            }
            if(!valid) return 0;
            dp=move(nDp);
        }
        long long ans=0;
        for(int v=0;v<=maxV;++v){
            ans=(ans+dp[v])%MOD;
        }
        return (int)ans;
    }
};

// Example usage:
int main() {
    Solution sol;
    vector<int> digitSum1 = {25, 1};
    cout << "Example 1: " << sol.countValidArrays(digitSum1) << endl; // Output: 6

    vector<int> digitSum2 = {1};
    cout << "Example 2: " << sol.countValidArrays(digitSum2) << endl; // Output: 4

    vector<int> digitSum3 = {2, 49, 23};
    cout << "Example 3: " << sol.countValidArrays(digitSum3) << endl; // Output: 0

    return 0;
}