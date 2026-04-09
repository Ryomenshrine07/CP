#include <iostream>
#include <vector>

using namespace std;

class Solution {
    long long MOD=1e9+7;
    long long power(long long base, long long exp){
        long long res=1;
        base%=MOD;
        while(exp>0){
            if(exp%2==1)res=(res*base)%MOD;
            base=(base*base)%MOD;
            exp/=2;
        }
        return res;
    }
    long long modI(long long n){
        return power(n,MOD-2);
    }

public:
    int countDirectionAssignments(int n, int pos, int k) {
        if(k>n-1) return 0;
        vector<long long> fact(n+1);
        fact[0]=1;
        for(int i=1;i<=n;i++){
            fact[i] = (fact[i - 1] * i) % MOD;
        }
        long long num=fact[n-1];
        long long den=(fact[k]*fact[n-1-k])%MOD;
        long long nCr=(num*modI(den))%MOD;
        long long result=(nCr*2)%MOD;
        return (int)result;
    }
};

int main() {
    Solution sol;
    cout << sol.countDirectionAssignments(3, 1, 0) << endl; 
    cout << sol.countDirectionAssignments(3, 2, 1) << endl; 
    
    return 0;
}